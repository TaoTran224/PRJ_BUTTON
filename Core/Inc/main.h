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
#include "stm32f1xx_hal.h"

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
#define BTN_9_Pin GPIO_PIN_13
#define BTN_9_GPIO_Port GPIOC
#define BTN_9_EXTI_IRQn EXTI15_10_IRQn
#define BTN_10_Pin GPIO_PIN_14
#define BTN_10_GPIO_Port GPIOC
#define BTN_10_EXTI_IRQn EXTI15_10_IRQn
#define BTN_11_Pin GPIO_PIN_15
#define BTN_11_GPIO_Port GPIOC
#define S1_Pin GPIO_PIN_0
#define S1_GPIO_Port GPIOA
#define RS485_ENB_Pin GPIO_PIN_1
#define RS485_ENB_GPIO_Port GPIOA
#define RE_0_Pin GPIO_PIN_4
#define RE_0_GPIO_Port GPIOA
#define RE_1_Pin GPIO_PIN_5
#define RE_1_GPIO_Port GPIOA
#define SDN_Pin GPIO_PIN_6
#define SDN_GPIO_Port GPIOA
#define nIRQ_Pin GPIO_PIN_7
#define nIRQ_GPIO_Port GPIOA
#define S2_Pin GPIO_PIN_0
#define S2_GPIO_Port GPIOB
#define S3_Pin GPIO_PIN_1
#define S3_GPIO_Port GPIOB
#define LED_RUN_Pin GPIO_PIN_10
#define LED_RUN_GPIO_Port GPIOB
#define LED_STT_Pin GPIO_PIN_11
#define LED_STT_GPIO_Port GPIOB
#define SPI_NSS_Pin GPIO_PIN_12
#define SPI_NSS_GPIO_Port GPIOB
#define BTN_0_Pin GPIO_PIN_8
#define BTN_0_GPIO_Port GPIOA
#define BTN_0_EXTI_IRQn EXTI9_5_IRQn
#define LORA_M0_Pin GPIO_PIN_11
#define LORA_M0_GPIO_Port GPIOA
#define LORA_M1_Pin GPIO_PIN_12
#define LORA_M1_GPIO_Port GPIOA
#define BTN_1_Pin GPIO_PIN_15
#define BTN_1_GPIO_Port GPIOA
#define BTN_1_EXTI_IRQn EXTI15_10_IRQn
#define BTN_2_Pin GPIO_PIN_3
#define BTN_2_GPIO_Port GPIOB
#define BTN_2_EXTI_IRQn EXTI3_IRQn
#define BTN_3_Pin GPIO_PIN_4
#define BTN_3_GPIO_Port GPIOB
#define BTN_3_EXTI_IRQn EXTI4_IRQn
#define BTN_4_Pin GPIO_PIN_5
#define BTN_4_GPIO_Port GPIOB
#define BTN_4_EXTI_IRQn EXTI9_5_IRQn
#define BTN_5_Pin GPIO_PIN_6
#define BTN_5_GPIO_Port GPIOB
#define BTN_5_EXTI_IRQn EXTI9_5_IRQn
#define BTN_6_Pin GPIO_PIN_7
#define BTN_6_GPIO_Port GPIOB
#define BTN_6_EXTI_IRQn EXTI9_5_IRQn
#define BTN_7_Pin GPIO_PIN_8
#define BTN_7_GPIO_Port GPIOB
#define BTN_8_Pin GPIO_PIN_9
#define BTN_8_GPIO_Port GPIOB
#define BTN_8_EXTI_IRQn EXTI9_5_IRQn
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
