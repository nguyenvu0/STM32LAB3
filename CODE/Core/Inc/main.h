/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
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
#define PIN_RED_1_Pin GPIO_PIN_3
#define PIN_RED_1_GPIO_Port GPIOA
#define PIN_GREEN_1_Pin GPIO_PIN_4
#define PIN_GREEN_1_GPIO_Port GPIOA
#define PIN_YELLOW_1_Pin GPIO_PIN_5
#define PIN_YELLOW_1_GPIO_Port GPIOA
#define PIN_RED_2_Pin GPIO_PIN_6
#define PIN_RED_2_GPIO_Port GPIOA
#define PIN_GREEN_2_Pin GPIO_PIN_7
#define PIN_GREEN_2_GPIO_Port GPIOA
#define PIN_INP_SEG1_0_Pin GPIO_PIN_0
#define PIN_INP_SEG1_0_GPIO_Port GPIOB
#define PIN_INP_SEG1_1_Pin GPIO_PIN_1
#define PIN_INP_SEG1_1_GPIO_Port GPIOB
#define PIN_INP_SEG1_2_Pin GPIO_PIN_2
#define PIN_INP_SEG1_2_GPIO_Port GPIOB
#define PIN_INP_SEG3_2_Pin GPIO_PIN_10
#define PIN_INP_SEG3_2_GPIO_Port GPIOB
#define PIN_INP_SEG3_3_Pin GPIO_PIN_11
#define PIN_INP_SEG3_3_GPIO_Port GPIOB
#define PIN_INP_SEG_MODE_0_Pin GPIO_PIN_12
#define PIN_INP_SEG_MODE_0_GPIO_Port GPIOB
#define PIN_INP_SEG_MODE_1_Pin GPIO_PIN_13
#define PIN_INP_SEG_MODE_1_GPIO_Port GPIOB
#define PIN_INP_SEG_MODE_2_Pin GPIO_PIN_14
#define PIN_INP_SEG_MODE_2_GPIO_Port GPIOB
#define PIN_INP_SEG_MODE_3_Pin GPIO_PIN_15
#define PIN_INP_SEG_MODE_3_GPIO_Port GPIOB
#define PIN_YELLOW_2_Pin GPIO_PIN_8
#define PIN_YELLOW_2_GPIO_Port GPIOA
#define BUTTON_PIN_0_Pin GPIO_PIN_9
#define BUTTON_PIN_0_GPIO_Port GPIOA
#define BUTTON_PIN_1_Pin GPIO_PIN_10
#define BUTTON_PIN_1_GPIO_Port GPIOA
#define BUTTON_PIN_2_Pin GPIO_PIN_11
#define BUTTON_PIN_2_GPIO_Port GPIOA
#define PIN_INP_SEG0_0_Pin GPIO_PIN_12
#define PIN_INP_SEG0_0_GPIO_Port GPIOA
#define PIN_INP_SEG0_1_Pin GPIO_PIN_13
#define PIN_INP_SEG0_1_GPIO_Port GPIOA
#define PIN_INP_SEG0_2_Pin GPIO_PIN_14
#define PIN_INP_SEG0_2_GPIO_Port GPIOA
#define PIN_INP_SEG0_3_Pin GPIO_PIN_15
#define PIN_INP_SEG0_3_GPIO_Port GPIOA
#define PIN_INP_SEG1_3_Pin GPIO_PIN_3
#define PIN_INP_SEG1_3_GPIO_Port GPIOB
#define PIN_INP_SEG2_0_Pin GPIO_PIN_4
#define PIN_INP_SEG2_0_GPIO_Port GPIOB
#define PIN_INP_SEG2_1_Pin GPIO_PIN_5
#define PIN_INP_SEG2_1_GPIO_Port GPIOB
#define PIN_INP_SEG2_2_Pin GPIO_PIN_6
#define PIN_INP_SEG2_2_GPIO_Port GPIOB
#define PIN_INP_SEG2_3_Pin GPIO_PIN_7
#define PIN_INP_SEG2_3_GPIO_Port GPIOB
#define PIN_INP_SEG3_0_Pin GPIO_PIN_8
#define PIN_INP_SEG3_0_GPIO_Port GPIOB
#define PIN_INP_SEG3_1_Pin GPIO_PIN_9
#define PIN_INP_SEG3_1_GPIO_Port GPIOB
/* USER CODE BEGIN Private defines */
// Thêm vào cuối file main.h trước #endif
#define PIN_RED_1 PIN_RED_1_Pin
#define PIN_GREEN_1 PIN_GREEN_1_Pin
#define PIN_YELLOW_1 PIN_YELLOW_1_Pin
#define PIN_RED_2 PIN_RED_2_Pin
#define PIN_GREEN_2 PIN_GREEN_2_Pin
#define PIN_YELLOW_2 PIN_YELLOW_2_Pin

#define PORTYPE_A GPIOA
#define PORTYPE_B GPIOB


/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
