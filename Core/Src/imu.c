#include "imu.h"

#define BMI160_GYRO_ADDR  (0x0C | 0x80)
#define BMI160_ACCEL_ADDR (0x12 | 0x80)

#define CPU_FREQ_HZ	96000000.0f
#define TS_TO_SEC	(1.0f / CPU_FREQ_HZ)

#define ACC_1G_RAW 16384.0f

#define SAMPLE_BUF_SIZE 64

static Vector3f gyro_offset = {0, 0, 0};
static Vector3f accel_offset = {0, 0, 0};

struct bmi160_dev bmi160;
static SPI_HandleTypeDef *hspi;

static Angle prevAngle = {};
static volatile Angle currentAngle = {};
static volatile bool imuReady = false;
static volatile bool spiEnded = true;

static uint8_t tx_buf[13];
static uint8_t rx_buf[13];

typedef struct {
	uint32_t prev_ts;
    uint32_t ts; //timestamp
    uint8_t data[12];
} imu_sample_t;

static imu_sample_t sampleBuf[SAMPLE_BUF_SIZE];

static volatile uint16_t rxHead = 0;
static volatile uint16_t rxTail = 0;

static volatile uint32_t prev_ts = 0;

//static uint8_t rx_gyro[7];   // 1 dummy + 6 data
//static uint8_t rx_accel[7];  // 1 dummy + 6 data


typedef enum {
    IMU_IDLE,
    IMU_READING_GYRO,
    IMU_READING_ACCEL
} IMU_State;
static volatile IMU_State imu_state = IMU_IDLE;

uint32_t trigTime = 0;
uint32_t lastTrigTime = 0;
uint32_t timeDelta = 0;
uint32_t IMU_GetTimeDelta(){
	//return (uint32_t)((timeDelta * 1000000.0f) / CPU_FREQ_HZ); // mikro saniye
	return (uint32_t)(timeDelta / 96); // mikro saniye
}

int8_t IMU_Init(SPI_HandleTypeDef *_hspi)
{
	hspi = _hspi;
    int8_t rslt;
    tx_buf[0] = BMI160_GYRO_ADDR;

    /* Interface seçimi */
    bmi160.id = 0; // SPI için anlamsız ama zorunlu
    bmi160.intf = BMI160_SPI_INTF;
    bmi160.read = IMU_Read;
    bmi160.write = IMU_Write;
    bmi160.delay_ms = IMU_Delay;

    rslt = bmi160_init(&bmi160);
    if (rslt != BMI160_OK){
        return rslt;   // chip ID okunamadı vs.
    }

    bmi160.accel_cfg.odr = BMI160_ACCEL_ODR_400HZ;
    bmi160.accel_cfg.range = BMI160_ACCEL_RANGE_2G;
    bmi160.accel_cfg.bw = BMI160_ACCEL_BW_OSR2_AVG2;
    bmi160.accel_cfg.power = BMI160_ACCEL_NORMAL_MODE;

    bmi160.gyro_cfg.odr  = BMI160_GYRO_ODR_400HZ;
    bmi160.gyro_cfg.range = BMI160_GYRO_RANGE_500_DPS;
    bmi160.gyro_cfg.bw = BMI160_GYRO_BW_NORMAL_MODE;
    bmi160.gyro_cfg.power = BMI160_GYRO_NORMAL_MODE;

    bmi160_set_power_mode(&bmi160);
    if (rslt != BMI160_OK){
	   return rslt;
	}

    rslt = bmi160_set_sens_conf(&bmi160);
    if (rslt != BMI160_OK){
	   return rslt;
	}

    rslt = IMU_SetInterrupt();
    return rslt;
}

int8_t IMU_SetInterrupt(void)
{
    int8_t rslt = BMI160_OK;
    struct bmi160_int_settg int_config = {0};  // sıfırla, güvenli başlangıç

    // 1. Interrupt kanalını seç (INT1)
    int_config.int_channel = BMI160_INT_CHANNEL_1;

    // 2. Interrupt tipi: Data Ready
    int_config.int_type = BMI160_ACC_GYRO_DATA_RDY_INT;

    // 3. Pin davranış ayarları (push-pull, aktif yüksek)
    int_config.int_pin_settg.output_en  = BMI160_ENABLE;     // çıkış aktif
    int_config.int_pin_settg.output_mode = BMI160_DISABLE;    // 0 = push-pull (1 = open-drain)
    int_config.int_pin_settg.output_type = BMI160_ENABLE;     // 1 = aktif yüksek (0 = aktif düşük)
    int_config.int_pin_settg.edge_ctrl   = BMI160_DISABLE;    // level triggered (data ready genelde pulse ama level de olur)

    // Latch süresi (isteğe bağlı - data ready için genelde latchsız = 0)
    int_config.int_pin_settg.latch_dur = BMI160_LATCH_DUR_NONE;  // veya 2 ms, 10 ms vs.

    // Input enable genellikle kapalı (data ready için gerek yok)
    int_config.int_pin_settg.input_en = BMI160_DISABLE;

    // 4. Interrupt'ı sensöre uygula
    rslt = bmi160_set_int_config(&int_config, &bmi160);

    return rslt;
}

void IMU_ReadGyroAcc(void){
	if(!imuReady || !spiEnded) return;

	spiEnded = false;
	BMI160_CS_LOW();
	HAL_SPI_TransmitReceive_DMA(hspi, tx_buf, rx_buf, 13);
}

void IMU_SPI_Ended(){
    BMI160_CS_HIGH();
    spiEnded = true;

    uint32_t ts = DWT->CYCCNT;

	if (prev_ts == 0) {
		prev_ts = ts;
		return;
	}

    uint16_t nextHead = (rxHead + 1) % SAMPLE_BUF_SIZE;
    if (nextHead == rxTail){
        rxTail = (rxTail + 1) % SAMPLE_BUF_SIZE; // overwrite oldest
    }

    sampleBuf[rxHead].prev_ts = prev_ts;
    sampleBuf[rxHead].ts = ts;

    memcpy(sampleBuf[rxHead].data, &rx_buf[1], 12);

    prev_ts = ts;
    rxHead = nextHead;
}


void IMU_CalculateAngle(){
	//isr'nin değiştirmesine önlem olarak
	uint16_t head = rxHead;
	uint16_t tail = rxTail;
	if (head == tail) return;

	imu_sample_t* s = &sampleBuf[rxTail];
	rxTail = (rxTail + 1) % SAMPLE_BUF_SIZE;

	float dt = (s->ts - s->prev_ts) * TS_TO_SEC;

	struct bmi160_sensor_data accel;
	struct bmi160_sensor_data gyro;

	gyro.x = (int16_t)((s->data[1] << 8) | s->data[0]);
	gyro.y = (int16_t)((s->data[3] << 8) | s->data[2]);
	gyro.z = (int16_t)((s->data[5] << 8) | s->data[4]);

	accel.x = (int16_t)((s->data[7] << 8) | s->data[6]);
	accel.y = (int16_t)((s->data[9] << 8) | s->data[8]);
	accel.z = (int16_t)((s->data[11] << 8) | s->data[10]);

	float accelx = accel.x - accel_offset.x;
	float accely = accel.y - accel_offset.y;
	float accelz = accel.z - accel_offset.z;

	//accelx_f = accelx_f * 0.9f + accelx * 0.1f;
	//accely_f = accely_f * 0.9f + accely * 0.1f;

	float roll_acc  = atan2f(accely, accel.z) * RAD_TO_DEG;
	float pitch_acc = atan2f(-accelx, sqrtf(accely*accely + accelz*accelz)) * RAD_TO_DEG;

	float gyro_x_dps = (gyro.x - gyro_offset.x) / GYRO_SENS_500DPS;
	float gyro_y_dps = (gyro.y - gyro_offset.y) / GYRO_SENS_500DPS;

	float roll_gyro  = prevAngle.roll  + gyro_x_dps * dt;
	float pitch_gyro = prevAngle.pitch + gyro_y_dps * dt;

	currentAngle.roll  = COMPLEMENTARY_ALPHA * roll_gyro  + (1.0f - COMPLEMENTARY_ALPHA) * roll_acc;
	currentAngle.pitch = COMPLEMENTARY_ALPHA * pitch_gyro + (1.0f - COMPLEMENTARY_ALPHA) * pitch_acc;

	prevAngle = currentAngle;
}

int8_t IMU_Read(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len){
    uint8_t addr = reg_addr | BMI160_SPI_RD_MASK;

    BMI160_CS_LOW();

    if (HAL_SPI_Transmit(hspi, &addr, 1, HAL_MAX_DELAY) != HAL_OK){
        BMI160_CS_HIGH();
        return BMI160_E_COM_FAIL;
    }

    if (HAL_SPI_Receive(hspi, data, len, HAL_MAX_DELAY) != HAL_OK){
        BMI160_CS_HIGH();
        return BMI160_E_COM_FAIL;
    }

    BMI160_CS_HIGH();
    return BMI160_OK;
}

int8_t IMU_Write(uint8_t dev_addr, uint8_t reg_addr,uint8_t *data, uint16_t len){
    uint8_t addr = reg_addr & BMI160_SPI_WR_MASK;

    BMI160_CS_LOW();

    if (HAL_SPI_Transmit(hspi, &addr, 1, HAL_MAX_DELAY) != HAL_OK){
        BMI160_CS_HIGH();
        return BMI160_E_COM_FAIL;
    }

    if (HAL_SPI_Transmit(hspi, data, len, HAL_MAX_DELAY) != HAL_OK){
        BMI160_CS_HIGH();
        return BMI160_E_COM_FAIL;
    }

    BMI160_CS_HIGH();
    return BMI160_OK;
}

int8_t IMU_ReadRaw(struct bmi160_sensor_data *accel, struct bmi160_sensor_data *gyro){
    int8_t rslt;
    rslt = bmi160_get_sensor_data(BMI160_ACCEL_SEL | BMI160_GYRO_SEL, accel, gyro, &bmi160);

    if (rslt != BMI160_OK)
        return rslt;

    return BMI160_OK;
}

void IMU_Delay(uint32_t period){
    HAL_Delay(period);
}

void IMU_SetReady(){
	imuReady = 1;
}

uint8_t IMU_GetChipId(void){
	uint8_t chip_id = 0;
	bmi160_get_regs(BMI160_CHIP_ID_ADDR, &chip_id, 1, &bmi160);
	return chip_id;
}

Angle IMU_GetAngle(){
	return currentAngle;
}

void IMU_Debug(){
	char msg[128];
	sprintf(msg, "Roll: %ld, Pitch: %ld\n", (int32_t)currentAngle.roll, (int32_t)currentAngle.pitch);
	CDC_Transmit_FS((uint8_t *)msg, strlen(msg));
}

void IMU_CalibrateGyro() {
	struct bmi160_sensor_data accel;
	struct bmi160_sensor_data gyro;

    float g_sum_x = 0, g_sum_y = 0, g_sum_z = 0;
    float a_sum_x = 0, a_sum_y = 0, a_sum_z = 0;

    for(int i = 0; i < 500; i++) {
    	if (IMU_ReadRaw(&accel, &gyro) == BMI160_OK){
    		g_sum_x += gyro.x;
    		g_sum_y += gyro.y;
    		g_sum_z += gyro.z;

    		a_sum_x += accel.x;
    		a_sum_y += accel.y;
    		a_sum_z += accel.z;
    	}
    	HAL_Delay(5);
    }

    gyro_offset.x = g_sum_x / 500;
    gyro_offset.y = g_sum_y / 500;
    gyro_offset.z = g_sum_z / 500;

    accel_offset.x = a_sum_x / 500;
    accel_offset.y = a_sum_y / 500;
    accel_offset.z = (a_sum_z / 500.0f) - ACC_1G_RAW;
}

uint8_t IMU_ReadStatus(uint8_t reg){
	uint8_t status;
	bmi160_get_regs(reg, &status, 1, &bmi160);
	return status;
}


