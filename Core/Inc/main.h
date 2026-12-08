/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "stm32wbxx_hal.h"

#include "stm32wbxx_nucleo.h"
#include <stdio.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "adxl362.h"
#include "adc_voltage_mes.h"
#include "fft_analysis_with_lut.h"
#include "motor_control.h"
#include "motor_angle.h"


#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include "stm32wbxx_hal.h"

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern ADC_HandleTypeDef hadc1;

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
#define DIR_Pin GPIO_PIN_13
#define DIR_GPIO_Port GPIOC
#define RCC_OSC32_IN_Pin GPIO_PIN_14
#define RCC_OSC32_IN_GPIO_Port GPIOC
#define RCC_OSC32_OUT_Pin GPIO_PIN_15
#define RCC_OSC32_OUT_GPIO_Port GPIOC
#define SWITCH_Pin GPIO_PIN_8
#define SWITCH_GPIO_Port GPIOB
#define LED_Pin GPIO_PIN_9
#define LED_GPIO_Port GPIOB
#define ADC_VOLTAGE_MES_Pin GPIO_PIN_1
#define ADC_VOLTAGE_MES_GPIO_Port GPIOC
#define SPI1_SC_Pin GPIO_PIN_3
#define SPI1_SC_GPIO_Port GPIOC
#define MODE2_Pin GPIO_PIN_4
#define MODE2_GPIO_Port GPIOA
#define EN_Pin GPIO_PIN_6
#define EN_GPIO_Port GPIOC
#define BUCK_BOOST_Pin GPIO_PIN_10
#define BUCK_BOOST_GPIO_Port GPIOA
#define USB_DM_Pin GPIO_PIN_11
#define USB_DM_GPIO_Port GPIOA
#define USB_DP_Pin GPIO_PIN_12
#define USB_DP_GPIO_Port GPIOA
#define JTMS_Pin GPIO_PIN_13
#define JTMS_GPIO_Port GPIOA
#define JTCK_Pin GPIO_PIN_14
#define JTCK_GPIO_Port GPIOA
#define MODE1_Pin GPIO_PIN_15
#define MODE1_GPIO_Port GPIOA
#define STBY_Pin GPIO_PIN_12
#define STBY_GPIO_Port GPIOC
#define JTDO_Pin GPIO_PIN_3
#define JTDO_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
#define MAX_SAMPLES 			1024     // (256,512.1024)
#define SAMPLES_PRO_CYCLE 		85
#define PWM_FREQUENCY		    444  // aus Timer-Berechnung
#define BANDWIDTH_HALF_START 	4200
#define MOVE_5_DEGREE_STEPS 	5
#define MAX_RTC_BKP_REGS		20
#define RTC_MAGIC_START 		0x00000001
#define ADAPTATIONFIVE			5

void EnableDriver(void);
void DisableDriver(void);

/**
 * @brief Reads a single value from an RTC backup register.
 *
 * Uses HAL-provided RTC functions to read a 32-bit value from the specified
 * backup register index.
 *
 * @param index Index of the backup register to read (0 to MAX_RTC_BKP_REGS - 1).
 * @return The 32-bit value stored in the specified RTC backup register.
 */
uint32_t readRTCBackupReg_single(uint32_t index);
/**
 * @brief Writes a 32-bit value to a specified RTC backup register.
 *
 * This function writes persistent data into an RTC backup register, which is
 * retained during low-power modes such as shutdown or standby.
 * If the index exceeds the available range, an error message is printed.
 *
 * @param index Index of the backup register (must be less than MAX_RTC_BKP_REGS).
 * @param value The 32-bit value to be written to the register.
 */
void writeRTCBackupReg_single(uint32_t index, uint32_t value);
/**
 * @brief Restores system state from RTC backup registers after power-up or wake-up.
 *
 * This function checks if the system is starting from a cold boot or waking up from
 * shutdown using a magic marker (`RTC_MAGIC_START`) stored in a backup register.
 *
 * - **Cold Start**: Initializes key variables to default startup values and writes the
 *   magic marker to indicate that initialization has occurred.
 *
 * - **Wake-Up from Shutdown**: Restores previous system state from backup registers,
 *   including motor position, adaptation counters, error values, and current angle.
 *   The angle is adjusted by +45° and wrapped within the 0–180° range, and the motor
 *   position is recalculated accordingly.
 *
 * This mechanism ensures that the system can resume operation without full reinitialization
 * after waking from a low-power state.
 */
void RestoreFromBackup(void);



void EnterStandbyWithRTCWakeup(uint32_t seconds);


/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
