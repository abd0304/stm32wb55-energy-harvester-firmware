/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */


/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

COM_InitTypeDef BspCOMInit;
ADC_HandleTypeDef hadc1;

RTC_HandleTypeDef hrtc;

SPI_HandleTypeDef hspi1;

TIM_HandleTypeDef htim1;

/* USER CODE BEGIN PV */
ADXL362_HandleTypeDef adxl362;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void PeriphCommonClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM1_Init(void);
static void MX_RTC_Init(void);
/* USER CODE BEGIN PFP */


/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

float	  zData[MAX_SAMPLES];
int16_t   zDataTemp[SAMPLES_PRO_CYCLE];
int	  	  totalSamplesRead = 0;
uint16_t  samples = 0;




volatile uint32_t step_count;
volatile uint32_t target_steps;

float    current_angle =0.0f;

int32_t  current_pos = 0;									// Backup-Register 4


uint32_t first_start = 0;              						// Backup-Register 0
int32_t  pos_0 = 0;                     					// Backup-Register 1
uint32_t tick_cycles = 0;            						// Backup-Register 10
uint32_t tick_adaptations = 0;        						// Backup-Register 11
uint32_t e_c_last = 0;                						// Backup-Register 12
uint32_t e_sum = 0;                   						// Backup-Register 13
uint32_t bandwidth_half = BANDWIDTH_HALF_START;          	// Backup-Register 14
uint32_t tick_last_adaptation = 0;    						// Backup-Register 15
uint32_t e_t = 0;                     						// Backup-Register 16
bool     tuning_true= false;


/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

	/* USER CODE BEGIN 1 */

	float fft_abs[MAX_SAMPLES / 2] = {0};
	float fa = 0, amp = 0;
	float adc_voltage_v =0;
	float adc_voltage_n =0;
	float e_c_vor_tuning = 0;
	float e_c_nach_tuning = 0;
	float temp_angle = 0.0f;
	float temp_freq  =0.0f;

	uint16_t samples = 0;
	//float fa_min, fa_max;
	float z_g[MAX_SAMPLES] ={0};
	uint16_t writeIndex = 0;

	uint8_t tick_test = 0;


	double s_opt = 0;
	double bw_half_work = 0;


	/* USER CODE END 1 */

	/* MCU Configuration--------------------------------------------------------*/

	/* Reset of all peripherals, Initializes the Flash interface and the Systick. */
	HAL_Init();

	/* USER CODE BEGIN Init */


	/* USER CODE END Init */

	/* Configure the system clock */
	SystemClock_Config();

	/* Configure the peripherals common clocks */
	PeriphCommonClock_Config();

	/* USER CODE BEGIN SysInit */

	/* USER CODE END SysInit */

	/* Initialize all configured peripherals */
	MX_GPIO_Init();
	MX_SPI1_Init();
	MX_ADC1_Init();
	MX_TIM1_Init();
	MX_RTC_Init();
	/* USER CODE BEGIN 2 */
	adxl362.hspi = &hspi1;
	adxl362.cs_port = GPIOC;
	adxl362.cs_pin = GPIO_PIN_3;


	/* USER CODE END 2 */

	/* Initialize COM1 port (115200, 8 bits (7-bit data + 1 stop bit), no parity */
	BspCOMInit.BaudRate   = 115200;
	BspCOMInit.WordLength = COM_WORDLENGTH_8B;
	BspCOMInit.StopBits   = COM_STOPBITS_1;
	BspCOMInit.Parity     = COM_PARITY_NONE;
	BspCOMInit.HwFlowCtl  = COM_HWCONTROL_NONE;
	if (BSP_COM_Init(COM1, &BspCOMInit) != BSP_ERROR_NONE)
	{
		Error_Handler();
	}

	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (1)
	{
		/* USER CODE END WHILE */

		/* USER CODE BEGIN 3 */


		Motor_Init(MOTOR_MODE_FULL_STEP);

		/********************************************************************************************************************************************************/
		/**********************************************************BACKUP-WERTE LADEN **************************************************************************/
		/******************************************************************************************************************************************************/
		HAL_PWR_EnableBkUpAccess();
		RestoreFromBackup();
		HAL_Delay(500);

		/********************************************************************************************************************************************************/
		/********************************************************* Spannung des Energiespeichers messen ********************************************************/
		/******************************************************************************************************************************************************/
		adc_voltage_v = Read_ADC_and_Calculate_Voltage(&hadc1);
		e_c_vor_tuning = Berechne_Energie(adc_voltage_v);

		/**************************************************************************************************************************************************** */
		/******************************************* Beschleunigungsmessung	******************************************************************************** */
		/*************************************************************************************************************************************************** */

		if (ADXL362_Init(&adxl362) != ADXL362_OK) {
			printf("ADXL362 Initialisierung fehlgeschlagen.\n");
			Error_Handler();
		} else {
			printf("ADXL362 erfolgreich initialisiert.\n");
		}

		if (ADXL362_StartMeasurement(&adxl362) != ADXL362_OK) {
			printf("Fehler beim Aktivieren des Messmodus.\n");
			Error_Handler();
		}

		uint8_t status;
		ADXL362_ReadRegister(&adxl362, ADXL362_REG_STATUS, &status);
		printf("STATUS: 0x%02X\n", status);

		while (writeIndex < MAX_SAMPLES) {
			if (ADXL362_ReadFIFO(&adxl362, zDataTemp, &samples) == ADXL362_OK) {
				for (uint16_t i = 0; i < samples && writeIndex < MAX_SAMPLES; i++) {
					zData[writeIndex] = zDataTemp[i];
					z_g[writeIndex] = ConvertToG(zData[writeIndex]);
					writeIndex++;
				}
			}
		}
		/* ******************************************************************************************************************** */
		/********************Fourier-Transformation zur Bestimmung der Anregungsfrequenz fa *************************************/
		/* ******************************************************************************************************************** */
		FFT_abs(z_g, MAX_SAMPLES, fft_abs);
		Find_fa(fft_abs, MAX_SAMPLES, &fa, &amp);
		calculate_fa_with_interpolation(&fa,&temp_freq,&temp_angle);
		//calculate_fa_min_max_with_interpolation(fft_abs, MAX_SAMPLES, &fa_min, &fa_max,&temp_freq,&temp_angle);
		/* ********************************************************************************************************************** */
		/* ********************** Berechnung der Motorschritte und Bewegung *********************************************************************/
		/* ********************************************************************************************************************** */

		CalculateAlpha(&current_angle, fa);


		Enable_Switch();
		Enable_Buck_Boost();

		Motor_MoveToAngle(temp_angle);


		uint32_t angle_raw = *((uint32_t*)&temp_angle);


		writeRTCBackupReg_single(2, angle_raw);
		writeRTCBackupReg_single(1, current_pos);

		Disable_Buck_Boost();
		Disable_Switch();

		tuning_true = true;

		/* ******************************************************************************************************************** */
		/* Spannung des Energiespeichers nach der Adaption messen ************************************************************* */
		/* ******************************************************************************************************************** */
		adc_voltage_n = Read_ADC_and_Calculate_Voltage(&hadc1);
		e_c_nach_tuning = Berechne_Energie(adc_voltage_n);

		/* ********************************************************************************************************************** */
		/* 											Werte speichern	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 */
		/* ******************************************************************************************************************** */
		tick_cycles++;
		tick_last_adaptation++;

		if(tuning_true)
		{
			tick_adaptations++;
			double ernte = (e_c_vor_tuning - (double) e_c_last);
			e_sum += (uint32_t) ernte;
			e_t = (uint32_t) (e_c_vor_tuning - e_c_nach_tuning);

			/* ********************************************************************************************************************** */
			/* Adaptionsbreitenskalierung	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 */
			/* ********************************************************************************************************************** */

			if(tick_adaptations ==  ADAPTATIONFIVE)
			{

				s_opt = ((double)e_sum) / ((double)e_t)/2;
				bw_half_work = s_opt * (double) bandwidth_half;
				tick_cycles = 0;

				if ((s_opt > 1) && (bw_half_work > 4200))
				{
					writeRTCBackupReg_single(14,(uint32_t)4200);

				}

				else if(bw_half_work < 1200)
				{
					writeRTCBackupReg_single(14,(uint32_t) 1200);
				}
				else
				{
					writeRTCBackupReg_single(14,(uint32_t) bw_half_work);
				}

				writeRTCBackupReg_single(11,0);	 	 	 	 	 // tick_adaptions = 0
				writeRTCBackupReg_single(13,0);	 	 	 	 	 // e_sum = 0
				writeRTCBackupReg_single(16,0);	 	 	 	 	 // e_t = 0

			}
			else
			{
				writeRTCBackupReg_single(11,tick_adaptations);
				writeRTCBackupReg_single(13,e_sum);
				writeRTCBackupReg_single(16,e_t);
			}

			// Energie nach Tuning als neue Referenz setzen, Zeit seit letzter Adaption löschen
			writeRTCBackupReg_single(12,(uint32_t)e_c_nach_tuning);
			writeRTCBackupReg_single(15,0);
		}
		else {
			if(first_start)
			{
				writeRTCBackupReg_single(15,tick_last_adaptation);
			}
		}

		//writeRTCBackupReg_single(4,(uint32_t)pos_0);
		writeRTCBackupReg_single(10,tick_cycles);


		/* ********************************************************************************************************************** */
		/* Gehe in den standby-Modus	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 */
		/* ********************************************************************************************************************** */

		tick_test += 1;
		writeRTCBackupReg_single( 17,tick_test);



		HAL_SuspendTick();
		HAL_RTCEx_DeactivateWakeUpTimer(&hrtc);
		__HAL_RTC_WAKEUPTIMER_CLEAR_FLAG(&hrtc, RTC_FLAG_WUTF);

		//HAL_RTCEx_SetWakeUpTimer_IT(&hrtc, 119, RTC_WAKEUPCLOCK_RTCCLK_DIV16);
		HAL_RTCEx_SetWakeUpTimer_IT(&hrtc,20,RTC_WAKEUPCLOCK_CK_SPRE_16BITS);

		__HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU);

		LL_C2_PWR_SetPowerMode(LL_PWR_MODE_SHUTDOWN);


		HAL_PWR_EnterSTANDBYMode();

		/* USER CODE END 3 */
	}
}
/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Macro to configure the PLL multiplication factor
  */
  __HAL_RCC_PLL_PLLM_CONFIG(RCC_PLLM_DIV2);

  /** Macro to configure the PLL clock source
  */
  __HAL_RCC_PLL_PLLSOURCE_CONFIG(RCC_PLLSOURCE_MSI);

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSI1
                              |RCC_OSCILLATORTYPE_HSE|RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.MSICalibrationValue = RCC_MSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_10;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the SYSCLKSource, HCLK, PCLK1 and PCLK2 clocks dividers
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK4|RCC_CLOCKTYPE_HCLK2
                              |RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.AHBCLK2Divider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLK4Divider = RCC_SYSCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief Peripherals Common Clock Configuration
  * @retval None
  */
void PeriphCommonClock_Config(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  /** Initializes the peripherals clock
  */
  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_SMPS;
  PeriphClkInitStruct.SmpsClockSelection = RCC_SMPSCLKSOURCE_HSI;
  PeriphClkInitStruct.SmpsDivSelection = RCC_SMPSCLKDIV_RANGE0;

  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN Smps */

  /* USER CODE END Smps */
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  hadc1.Init.OversamplingMode = DISABLE;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_2;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_24CYCLES_5;
  sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief RTC Initialization Function
  * @param None
  * @retval None
  */
static void MX_RTC_Init(void)
{

  /* USER CODE BEGIN RTC_Init 0 */
	//__HAL_RCC_PWR_CLK_ENABLE();
	HAL_PWR_EnableBkUpAccess();

  /* USER CODE END RTC_Init 0 */

  /* USER CODE BEGIN RTC_Init 1 */

  /* USER CODE END RTC_Init 1 */

  /** Initialize RTC Only
  */
  hrtc.Instance = RTC;
  hrtc.Init.HourFormat = RTC_HOURFORMAT_24;
  hrtc.Init.AsynchPrediv = 127;
  hrtc.Init.SynchPrediv = 255;
  hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
  hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
  hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;
  hrtc.Init.OutPutRemap = RTC_OUTPUT_REMAP_NONE;
  if (HAL_RTC_Init(&hrtc) != HAL_OK)
  {
    Error_Handler();
  }

  /** Enable the WakeUp
  */
  if (HAL_RTCEx_SetWakeUpTimer_IT(&hrtc, 0x500b, RTC_WAKEUPCLOCK_RTCCLK_DIV16) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN RTC_Init 2 */

  /* USER CODE END RTC_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_32;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 7;
  hspi1.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi1.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */
	HAL_NVIC_SetPriority(TIM1_CC_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(TIM1_CC_IRQn);
  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 71;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 999;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 500;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.BreakFilter = 0;
  sBreakDeadTimeConfig.BreakAFMode = TIM_BREAK_AFMODE_INPUT;
  sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
  sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
  sBreakDeadTimeConfig.Break2Filter = 0;
  sBreakDeadTimeConfig.Break2AFMode = TIM_BREAK_AFMODE_INPUT;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */


  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&htim1);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */
  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, DIR_Pin|SPI1_SC_Pin|EN_Pin|STBY_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, SWITCH_Pin|LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, MODE2_Pin|BUCK_BOOST_Pin|MODE1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : DIR_Pin SPI1_SC_Pin STBY_Pin */
  GPIO_InitStruct.Pin = DIR_Pin|SPI1_SC_Pin|STBY_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : SWITCH_Pin LED_Pin */
  GPIO_InitStruct.Pin = SWITCH_Pin|LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : MODE2_Pin BUCK_BOOST_Pin MODE1_Pin */
  GPIO_InitStruct.Pin = MODE2_Pin|BUCK_BOOST_Pin|MODE1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : EN_Pin */
  GPIO_InitStruct.Pin = EN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(EN_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : USB_DM_Pin USB_DP_Pin */
  GPIO_InitStruct.Pin = USB_DM_Pin|USB_DP_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF10_USB;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

void RestoreFromBackup(void)
{
	first_start = readRTCBackupReg_single(0);


	if (first_start != RTC_MAGIC_START)  // Kaltstart
	{
		writeRTCBackupReg_single(0, RTC_MAGIC_START);  // Startmarker setzen
		first_start = RTC_MAGIC_START;

		pos_0 = 0;
		current_pos = 0;
		tick_cycles = 0;
		tick_adaptations = 0;
		e_c_last = 0;
		e_sum = 0;
		bandwidth_half = BANDWIDTH_HALF_START;
		tick_last_adaptation = 0;
		e_t = 0;
		current_angle = 0;

	    writeRTCBackupReg_single(1, current_pos);
	    writeRTCBackupReg_single(4, pos_0);
/*	    for (int i = 0;i<3;i++){
	    	HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
	    	HAL_Delay(300);
	    	HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
	    	HAL_Delay(300);
	    }*/

	}
	else  // Wake-Up aus SHUTDOWN
	{

		current_pos = (int32_t)readRTCBackupReg_single(1);
		tick_cycles = readRTCBackupReg_single(10);
		tick_adaptations = readRTCBackupReg_single(11);
		e_c_last = readRTCBackupReg_single(12);
		e_sum = readRTCBackupReg_single(13);
		bandwidth_half = readRTCBackupReg_single(14);
		tick_last_adaptation = readRTCBackupReg_single(15);
		e_t = readRTCBackupReg_single(16);

		uint32_t  angle_raw = readRTCBackupReg_single(2);
		current_angle = *((float*)&angle_raw);


		if(current_angle >180.0f){
			current_angle = 0.0f;
		}
/*	    for (int i = 0;i<5;i++){
	    	HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
	    	HAL_Delay(300);
	    	HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
	    	HAL_Delay(300);
	    }*/
	}
}


uint32_t readRTCBackupReg_single(uint32_t index)
{
	return HAL_RTCEx_BKUPRead(&hrtc, index);
}

void writeRTCBackupReg_single( uint32_t index,uint32_t value)
{
	if (index < MAX_RTC_BKP_REGS)
	{
		HAL_RTCEx_BKUPWrite(&hrtc, index, value);
	}
	else
	{
		printf("⚠️ Ungültiger RTC-Backup-Register-Index: %lu\n", index);
	}

}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
	/* User can add his own implementation to report the HAL error return state */
	__disable_irq();

	while (1)
	{
	}
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
	/* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
