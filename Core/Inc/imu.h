#ifndef IMU_H
#define IMU_H

#include "stm32f4xx_hal.h"
#include "bmi160.h"
#include "led.h"
#include "stdbool.h"

#define BMI160_CS_PORT GPIOA
#define BMI160_CS_PIN  GPIO_PIN_4
#define BMI160_CS_LOW()   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET)
#define BMI160_CS_HIGH()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET)
#define RAD_TO_DEG 57.2957795131f
#define COMPLEMENTARY_ALPHA 0.98f   // 0-1 arası, gyro ağırlığı
#define BMI160_DTS 0.0025f
#define GYRO_SENS_500DPS 65.5f

typedef struct {
    float roll;
    float pitch;
} Angle;

typedef struct {
    float x;
    float y;
    float z;
} Vector3f;

int8_t IMU_Init(SPI_HandleTypeDef *_hspi);
int8_t IMU_Read(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len);
int8_t IMU_Write(uint8_t dev_addr, uint8_t reg_addr,uint8_t *data, uint16_t len);
void IMU_Delay(uint32_t period);

int8_t IMU_ReadRaw(struct bmi160_sensor_data*, struct bmi160_sensor_data*);
uint8_t IMU_GetChipId(void);
void IMU_CalibrateGyro();

void IMU_CalculateAngle();
Angle IMU_GetAngle();

void IMU_ReadGyroAcc();
void IMU_SetReady();
int8_t IMU_SetInterrupt(void);

uint8_t IMU_ReadStatus(uint8_t reg);
void IMU_SPI_Ended();

uint32_t IMU_GetTimeDelta();
void IMU_Debug();

#endif
