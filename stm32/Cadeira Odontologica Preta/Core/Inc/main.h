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
#define watch_dog_Pin GPIO_PIN_13
#define watch_dog_GPIO_Port GPIOC
#define sobe_assento_Pin GPIO_PIN_0
#define sobe_assento_GPIO_Port GPIOA
#define desce_encosto_Pin GPIO_PIN_1
#define desce_encosto_GPIO_Port GPIOA
#define desce_encostoA2_Pin GPIO_PIN_2
#define desce_encostoA2_GPIO_Port GPIOA
#define desce_assento_Pin GPIO_PIN_3
#define desce_assento_GPIO_Port GPIOA
#define bt_refletor_Pin GPIO_PIN_4
#define bt_refletor_GPIO_Port GPIOA
#define vz_Pin GPIO_PIN_5
#define vz_GPIO_Port GPIOA
#define pt_Pin GPIO_PIN_6
#define pt_GPIO_Port GPIOA
#define rele_sobe_assento_Pin GPIO_PIN_0
#define rele_sobe_assento_GPIO_Port GPIOB
#define rele_desce_encosto_Pin GPIO_PIN_1
#define rele_desce_encosto_GPIO_Port GPIOB
#define rele_desce_assento_Pin GPIO_PIN_11
#define rele_desce_assento_GPIO_Port GPIOB
#define cuba_in_Pin GPIO_PIN_12
#define cuba_in_GPIO_Port GPIOB
#define out_cuba_Pin GPIO_PIN_12
#define out_cuba_GPIO_Port GPIOA
#define rele_sobe_encosto_Pin GPIO_PIN_3
#define rele_sobe_encosto_GPIO_Port GPIOB
#define rele_refletor_Pin GPIO_PIN_4
#define rele_refletor_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
