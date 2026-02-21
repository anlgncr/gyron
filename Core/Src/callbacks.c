#include "callbacks.h"
#include "led.h"
#include "pid_speed.h"
#include "imu.h"
#include "usbd_cdc_if.h"

#define IMU_EXTI_PORT GPIOB
#define IMU_EXTI_PIN  GPIO_PIN_12

volatile static uint8_t tick = 0;

void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi){
	IMU_SPI_Ended();

    //if (hspi->Instance != SPI1) return;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
    UART_Callback(huart);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
    //if(GPIO_Pin == IMU_EXTI_PIN){}
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	tick++;

    if(htim->Instance == TIM9){
    	if(tick >= 10){ // 25 ms
    		PID_Balance_Update();
			ENCODER_Update();
    		PID_Speed_Update();
    		tick = 0;
    	}
    }
}



void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim) {
	if (htim->Instance == TIM4){
		if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1){
			IMU_ReadGyroAcc();
		}
	}
}

