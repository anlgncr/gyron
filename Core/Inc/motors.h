#ifndef MOTORS_H
#define MOTORS_H

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <stdlib.h>

extern TIM_HandleTypeDef htim3;

typedef enum {
    MOTOR_A = 0,
	MOTOR_B = 1
} MotorId;

void MOTOR_Init();
void MOTOR_DriverOn();
void MOTOR_DriverOff();
void MOTOR_SetSpeed(MotorId id, int speed);

#endif
