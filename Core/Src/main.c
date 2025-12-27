/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "ssd1306.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define PWM_ARR 1000
#define PWM_CCR 500
#define PWM_INCRENEMT 100

#define MOTOR_SENSE_TIM_HANDLE_PTR &htim1
#define MOTOR_SENSE_TIM_INSTANCE TIM1
#define MOTOR_SENSE_RUNNING_TIM_CHANNEL TIM_CHANNEL_1
#define MOTOR_SENSE_RUNNING_TIM_ACTIVE_CHANNEL HAL_TIM_ACTIVE_CHANNEL_1
#define MOTOR_SENSE_STOPPED_TIM_CHANNEL TIM_CHANNEL_2
#define MOTOR_SENSE_STOPPED_TIM_ACTIVE_CHANNEL HAL_TIM_ACTIVE_CHANNEL_2
#define MOTOR_SENSE_TIMER_TICKS_PER_SECOND 200000
//#define ZERO_SPEED_COUNT 65000 // see tim.c

#define SAMPLE_AVG_WINDOW 8

#define OLED_REFRESH_RATE 200 // ms
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
volatile uint16_t pwm_ccr = PWM_CCR;
volatile uint8_t up_down_dir = 0;

volatile uint32_t motor_sense;
volatile uint32_t motor_sense_avg;
volatile int8_t sample_count = 0;
volatile float motor_speed_avg_rpm;

uint32_t softTimerOLED;
char lcd_line[32];

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void)
{

	/* USER CODE BEGIN 1 */

	/* USER CODE END 1 */

	/* MCU Configuration--------------------------------------------------------*/

	/* Reset of all peripherals, Initializes the Flash interface and the Systick. */
	HAL_Init();

	/* USER CODE BEGIN Init */

	/* USER CODE END Init */

	/* Configure the system clock */
	SystemClock_Config();

	/* USER CODE BEGIN SysInit */

	/* USER CODE END SysInit */

	/* Initialize all configured peripherals */
	MX_GPIO_Init();
	MX_USART2_UART_Init();
	MX_I2C1_Init();
	MX_TIM1_Init();
	MX_TIM2_Init();
	/* USER CODE BEGIN 2 */

	ssd1306_Init();
	ssd1306_Fill(Black);
	ssd1306_SetCursor(20, 2);
	ssd1306_WriteString("ufnalski.edu.pl", Font_6x8, White);
	ssd1306_SetCursor(4, 16);
	ssd1306_WriteString("Tesla Model Y (2022)", Font_6x8, White);
	ssd1306_SetCursor(12, 30);
	ssd1306_WriteString("window lift motor", Font_6x8, White);
	ssd1306_UpdateScreen();

	softTimerOLED = HAL_GetTick();

	HAL_TIM_IC_Start_IT(MOTOR_SENSE_TIM_HANDLE_PTR,
	MOTOR_SENSE_RUNNING_TIM_CHANNEL);
	HAL_TIM_OC_Start_IT(MOTOR_SENSE_TIM_HANDLE_PTR,
	MOTOR_SENSE_STOPPED_TIM_CHANNEL);

	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, PWM_CCR);
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2); // PWM_L
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, PWM_ARR - PWM_CCR);
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4); // PWM_R

	/* USER CODE END 2 */

	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (1)
	{
		if ((HAL_GetTick() - softTimerOLED) > OLED_REFRESH_RATE)
		{
			softTimerOLED = HAL_GetTick();
			HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_Pin);

			ssd1306_SetCursor(20, 50);
			sprintf(lcd_line, "W = %.1f [rpm]  ",
					motor_speed_avg_rpm
							* (__HAL_TIM_GET_COMPARE(&htim2, TIM_CHANNEL_2)
									< PWM_ARR / 2 ? -1 : 1));
			ssd1306_WriteString(lcd_line, Font_6x8, White);
			ssd1306_UpdateScreen();
		}
		/* USER CODE END WHILE */

		/* USER CODE BEGIN 3 */
	}
	/* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void)
{
	RCC_OscInitTypeDef RCC_OscInitStruct =
	{ 0 };
	RCC_ClkInitTypeDef RCC_ClkInitStruct =
	{ 0 };

	/** Configure the main internal regulator output voltage
	 */
	if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
	{
		Error_Handler();
	}

	/** Configure LSE Drive Capability
	 */
	HAL_PWR_EnableBkUpAccess();
	__HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);

	/** Initializes the RCC Oscillators according to the specified parameters
	 * in the RCC_OscInitTypeDef structure.
	 */
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSE
			| RCC_OSCILLATORTYPE_MSI;
	RCC_OscInitStruct.LSEState = RCC_LSE_ON;
	RCC_OscInitStruct.MSIState = RCC_MSI_ON;
	RCC_OscInitStruct.MSICalibrationValue = 0;
	RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;
	RCC_OscInitStruct.PLL.PLLM = 1;
	RCC_OscInitStruct.PLL.PLLN = 40;
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
	RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
	RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
	{
		Error_Handler();
	}

	/** Initializes the CPU, AHB and APB buses clocks
	 */
	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
			| RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
	{
		Error_Handler();
	}

	/** Enable MSI Auto calibration
	 */
	HAL_RCCEx_EnableMSIPLLMode();
}

/* USER CODE BEGIN 4 */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if (GPIO_Pin == WHITE_BUTTON_Pin)
	{
		if (up_down_dir == 0)
		{
			if (pwm_ccr >= PWM_INCRENEMT)
			{
				pwm_ccr -= PWM_INCRENEMT;
			}
			else
			{
				up_down_dir = 1;
			}
		}
		else
		{
			if (PWM_ARR - pwm_ccr >= PWM_INCRENEMT)
			{
				pwm_ccr += PWM_INCRENEMT;
			}
			else
			{
				up_down_dir = 0;
			}
		}
		__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, pwm_ccr);
		__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, PWM_ARR - pwm_ccr);
	}
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if (htim->Instance == MOTOR_SENSE_TIM_INSTANCE)
	{
		if (htim->Channel == MOTOR_SENSE_RUNNING_TIM_ACTIVE_CHANNEL)
		{
			motor_sense = HAL_TIM_ReadCapturedValue(htim,
			MOTOR_SENSE_RUNNING_TIM_CHANNEL);
			motor_sense_avg += motor_sense;
			sample_count++;
			if (sample_count == SAMPLE_AVG_WINDOW)
			{
				sample_count = 0;
				motor_speed_avg_rpm = SAMPLE_AVG_WINDOW
						* MOTOR_SENSE_TIMER_TICKS_PER_SECOND / 5.0f
						/ ((float) motor_sense_avg); // approx./guessed gear ratio
				motor_sense_avg = 0;
			}
		}
	}
}

void HAL_TIM_OC_DelayElapsedCallback(TIM_HandleTypeDef *htim)
{
	if (htim->Instance == MOTOR_SENSE_TIM_INSTANCE)
	{
		if (htim->Channel == MOTOR_SENSE_STOPPED_TIM_ACTIVE_CHANNEL)
		{
			motor_speed_avg_rpm = 0;
		}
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
