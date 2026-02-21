/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define EncoderA2_Pin GPIO_PIN_0
#define EncoderA2_GPIO_Port GPIOA
#define EncoderA1_Pin GPIO_PIN_1
#define EncoderA1_GPIO_Port GPIOA
#define BAT_ADC_Pin GPIO_PIN_2
#define BAT_ADC_GPIO_Port GPIOA
#define SP1_CS_Pin GPIO_PIN_4
#define SP1_CS_GPIO_Port GPIOA
#define MotorA_PWM_Pin GPIO_PIN_6
#define MotorA_PWM_GPIO_Port GPIOA
#define MotorB_PWM_Pin GPIO_PIN_7
#define MotorB_PWM_GPIO_Port GPIOA
#define LED_YELLOW_Pin GPIO_PIN_1
#define LED_YELLOW_GPIO_Port GPIOB
#define LED_GREEN_Pin GPIO_PIN_2
#define LED_GREEN_GPIO_Port GPIOB
#define Motor_IN1B_Pin GPIO_PIN_12
#define Motor_IN1B_GPIO_Port GPIOB
#define Motor_IN2B_Pin GPIO_PIN_13
#define Motor_IN2B_GPIO_Port GPIOB
#define MT_STANDBY_Pin GPIO_PIN_14
#define MT_STANDBY_GPIO_Port GPIOB
#define USER_BUTTON_Pin GPIO_PIN_15
#define USER_BUTTON_GPIO_Port GPIOB
#define BUZZER_Pin GPIO_PIN_8
#define BUZZER_GPIO_Port GPIOA
#define EncoderB1_Pin GPIO_PIN_15
#define EncoderB1_GPIO_Port GPIOA
#define EncoderB2_Pin GPIO_PIN_3
#define EncoderB2_GPIO_Port GPIOB
#define IMU_INT1_Pin GPIO_PIN_6
#define IMU_INT1_GPIO_Port GPIOB
#define IMU_INT2_Pin GPIO_PIN_7
#define IMU_INT2_GPIO_Port GPIOB
#define Motor_IN1A_Pin GPIO_PIN_8
#define Motor_IN1A_GPIO_Port GPIOB
#define Motor_IN2A_Pin GPIO_PIN_9
#define Motor_IN2A_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
