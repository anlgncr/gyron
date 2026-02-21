#include "encoder.h"

/* Encoder constants */
#define COUNTS_PER_REV   14
#define UPDATE_DT_MS     25
#define GEAR_RATIO       100
#define SAMPLE_BUF_SIZE	 16

static Encoders_t encoderBuf;

TIM_HandleTypeDef *htimA;
TIM_HandleTypeDef *htimB;

static volatile uint16_t head = 0;
static volatile uint16_t tail = 0;

static volatile uint32_t prevRawA = 0;
static volatile uint32_t prevRawB = 0;

void ENCODER_Init(TIM_HandleTypeDef *_htimA, TIM_HandleTypeDef *_htimB){
	htimA = _htimA;
	htimB = _htimB;

	prevRawA = (int32_t)__HAL_TIM_GET_COUNTER(htimA);
	encoderBuf.A.direction = ENCODER_DIR_STOP;
    HAL_TIM_Encoder_Start(htimA, TIM_CHANNEL_ALL);

    prevRawB = (int32_t)__HAL_TIM_GET_COUNTER(htimB);
	encoderBuf.B.direction = ENCODER_DIR_STOP;
	HAL_TIM_Encoder_Start(htimB, TIM_CHANNEL_ALL);
}

void ENCODER_Update(void) // her 25 ms'de
{
	int32_t curr_raw = (int32_t)__HAL_TIM_GET_COUNTER(htimA);
	int32_t delta = curr_raw - prevRawA;
	prevRawA = curr_raw;
	encoderBuf.A.delta = delta;

	curr_raw = (int32_t)__HAL_TIM_GET_COUNTER(htimB);
	delta = curr_raw - prevRawB;
	prevRawB = curr_raw;
	encoderBuf.B.delta = delta;

	ENCODER_SetRPM(&(encoderBuf.A));
	ENCODER_SetRPM(&(encoderBuf.B));
}

void ENCODER_SetRPM(Encoder_t* enc){
	if(abs(enc->delta) >= 1){
		float rpm_motor = (enc->delta * 60.0f * 1000.0f) / (COUNTS_PER_REV * UPDATE_DT_MS);
		enc->rpm_out = (rpm_motor / GEAR_RATIO);

		if(enc->delta < 0)
			enc->direction = ENCODER_DIR_CCW;
		else
			enc->direction = ENCODER_DIR_CW;
	}
	else{
		enc->rpm_out = 0;
		enc->direction = ENCODER_DIR_STOP;
	}
}


float ENCODER_GetOutputRPM(MotorId id){
	if(id == MOTOR_A)
		return encoderBuf.A.rpm_out;
	else
		return encoderBuf.B.rpm_out;
}

int32_t ENCODER_GetCounter(MotorId id){
	if(id == MOTOR_A)
		return (int32_t)__HAL_TIM_GET_COUNTER(htimA);
	else
		return (int32_t)__HAL_TIM_GET_COUNTER(htimB);
}

EncoderDirection_t ENCODER_GetDirection(MotorId id){
	if(id == MOTOR_A)
		return encoderBuf.A.direction;
	else
		return encoderBuf.B.direction;
}

void ENCODER_Debug(void){
    char msg[64];

    int32_t rpm_i = (int32_t)(encoderBuf.A.rpm_out + 0.5f);

    sprintf(msg, "RPM: %ld \r\n",rpm_i);

    CDC_Transmit_FS((uint8_t*)msg, strlen(msg));
}
