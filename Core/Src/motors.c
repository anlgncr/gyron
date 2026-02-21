#include "motors.h"
#define MAX_SPEED 1000

void MOTOR_Init(){
	//MOTOR_DriverOff();
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
}

void MOTOR_DriverOn(){
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, SET);
}

void MOTOR_DriverOff(){
	//HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, RESET);
}

void MOTOR_SetSpeed(MotorId id, int speed){
	if(speed > MAX_SPEED) speed = MAX_SPEED;
	if(speed < -MAX_SPEED) speed = -MAX_SPEED;

	uint16_t pin1, pin2;

	if(id == MOTOR_A){
		pin1 = GPIO_PIN_8;
		pin2 = GPIO_PIN_9;
	}
	else{
		pin1 = GPIO_PIN_12;
		pin2 = GPIO_PIN_13;
	}

	if(speed < 0){
		HAL_GPIO_WritePin(GPIOB, pin2, SET);
		HAL_GPIO_WritePin(GPIOB, pin1, RESET);
	}
	else if(speed > 0){
		HAL_GPIO_WritePin(GPIOB, pin2, RESET);
		HAL_GPIO_WritePin(GPIOB, pin1, SET);
	}
	else{
		HAL_GPIO_WritePin(GPIOB, pin2, RESET);
		HAL_GPIO_WritePin(GPIOB, pin1, RESET);
	}

	if(id == MOTOR_A){
		__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, abs(speed));
	}
	else{
		__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, abs(speed));
	}
}
