#ifndef ENCODER_H
#define ENCODER_H

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include "usbd_cdc_if.h"
#include <string.h>
#include <stdbool.h>
#include "motors.h"

typedef enum{
    ENCODER_DIR_STOP = 0,
    ENCODER_DIR_CW,
    ENCODER_DIR_CCW
} EncoderDirection_t;

typedef struct{
	float rpm_out;
	int32_t delta;
	EncoderDirection_t direction;
} Encoder_t;

typedef struct{
	Encoder_t A;
	Encoder_t B;
} Encoders_t;

void ENCODER_Init(TIM_HandleTypeDef *, TIM_HandleTypeDef *);
void ENCODER_Update(void);
void ENCODER_CalculateRPM();

float ENCODER_GetMotorRPM(MotorId id);
float ENCODER_GetOutputRPM(MotorId id);
int32_t ENCODER_GetCounter(MotorId id);
EncoderDirection_t ENCODER_GetDirection(MotorId id);
void ENCODER_Debug(void);

void ENCODER_CalculateRPM();
void ENCODER_SetRPM(Encoder_t* enc);

#endif

