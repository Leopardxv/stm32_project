/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED_LEFT_Pin GPIO_PIN_13
#define LED_LEFT_GPIO_Port GPIOC
#define LED_RIGHT_Pin GPIO_PIN_14
#define LED_RIGHT_GPIO_Port GPIOC
#define STATE_Pin GPIO_PIN_15
#define STATE_GPIO_Port GPIOC
#define VOL_DETECT_Pin GPIO_PIN_2
#define VOL_DETECT_GPIO_Port GPIOA
#define ECHO_Pin GPIO_PIN_3
#define ECHO_GPIO_Port GPIOA
#define ECHO_EXTI_IRQn EXTI3_IRQn
#define DAT_Pin GPIO_PIN_4
#define DAT_GPIO_Port GPIOA
#define CMD_Pin GPIO_PIN_5
#define CMD_GPIO_Port GPIOA
#define CS_Pin GPIO_PIN_6
#define CS_GPIO_Port GPIOA
#define CLK_Pin GPIO_PIN_7
#define CLK_GPIO_Port GPIOA
#define TRIG_Pin GPIO_PIN_2
#define TRIG_GPIO_Port GPIOB
#define AIN2_Pin GPIO_PIN_12
#define AIN2_GPIO_Port GPIOB
#define AIN1_Pin GPIO_PIN_13
#define AIN1_GPIO_Port GPIOB
#define BIN1_Pin GPIO_PIN_14
#define BIN1_GPIO_Port GPIOB
#define BIN2_Pin GPIO_PIN_15
#define BIN2_GPIO_Port GPIOB
#define INT_Pin GPIO_PIN_15
#define INT_GPIO_Port GPIOA
#define INT_EXTI_IRQn EXTI15_10_IRQn
#define GPIO_BUZZER_Pin GPIO_PIN_5
#define GPIO_BUZZER_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
