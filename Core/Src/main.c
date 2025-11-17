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
#include "cmsis_os.h"
#include "i2c.h"
#include "iwdg.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "oled.h"

#include "tb6612.h"

#include "icm-42688.h"
#include "i2c_driver.h"
#include <stdio.h>
#include <string.h>
#include <cmath>
#include "vofa.h"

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

/* USER CODE BEGIN PV */
float current_angle_pitch = 175.0;
float current_angle_yaw = 0.0;
float dt = 0.005; // 5ms
icm42688_t imu_sensor;
icm42688_data_t sensor_data;
int debug_init_result = -100;
int debug_read_result = -100;

float accel_x, accel_y, accel_z;
float gyro_x, gyro_y, gyro_z;
int16_t temp;
uint8_t who_am_i;
int init_result;
	
char message[20]=" ";

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim) {
	if (htim == &htim4) {
	//	HAL_IWDG_Refresh(&hiwdg);
	//	Vofa_FireWater("%d,%d\r\n" ,debug_init_result,debug_read_result);
		imu_sensor.bus.read = i2c_read_wrapper;
		imu_sensor.bus.write = i2c_write_wrapper;
		/* Initialize sensor */
		 
		if (1//debug_init_result == 0
			) {
			
			debug_read_result = icm42688_read_all(&imu_sensor, &sensor_data);
			if (debug_read_result == 0) {
				HAL_IWDG_Refresh(&hiwdg);
				accel_x = sensor_data.accel_x/2048.0f;
				accel_y = sensor_data.accel_y/2048.0f;
				accel_z = sensor_data.accel_z/2048.0f;
				gyro_x = sensor_data.gyro_x/16.4f;
				gyro_y = sensor_data.gyro_y/16.4f;
				gyro_z = sensor_data.gyro_z/16.4f;
				//temp = sensor_data.temp;
				//HAL_UART_Transmit(&huart1,(uint8_t*)"hello \r\n",8,100);
			}
		}
	}
}
void CheckResetReason(void){
	if(__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) != RESET){
		OLED_NewFrame();
		OLED_PrintString(64, 64 - 42, "reset", &font16x16, OLED_COLOR_NORMAL);
		OLED_ShowFrame();
		__HAL_RCC_CLEAR_RESET_FLAGS();
	}
}
void Complementary_Filter_1D(float gyro_x, float accel_y, float accel_z,float gyro_z) {

    float acc_angle = atan2(accel_y, accel_z) * 57.29578f; // 57.29578 = 180/PI

    float gyro_angle = current_angle_pitch + gyro_x * dt;
		current_angle_yaw += (gyro_z * dt-0.00001f);

    current_angle_pitch = gyro_angle * 0.97f + acc_angle * 0.03f;
}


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
	//SysTick->CTRL =0;
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C2_Init();
  MX_I2C1_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  MX_IWDG_Init();
  /* USER CODE BEGIN 2 */
	HAL_TIM_Base_Start_IT(&htim4);
	HAL_TIM_Base_Start(&htim1);
	HAL_TIM_Base_Start(&htim2);
	OLED_Init();
		tb6612_Init();
	HAL_IWDG_Refresh(&hiwdg);
	CheckResetReason();
	  i2c_driver_init_i2c1(0x68 << 1);
		
    /* Configure sensor */
    imu_sensor.bus.read  = i2c_read_wrapper;
    imu_sensor.bus.write = i2c_write_wrapper;
    /* Initialize sensor */
    debug_init_result = icm42688_init(&imu_sensor);
	//Vofa_FireWater("%d,%d\r\n" ,debug_init_result,debug_read_result); 
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();  /* Call init function for freertos objects (in cmsis_os2.c) */
  MX_FREERTOS_Init();

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSI|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }

  /** Enables the Clock Security System
  */
  HAL_RCC_EnableCSS();
}

/* USER CODE BEGIN 4 */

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
