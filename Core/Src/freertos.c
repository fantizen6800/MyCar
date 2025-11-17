/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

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

#include "gpio.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"

//#include "iwdg.h"

#include "pid.h"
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
/* USER CODE BEGIN Variables */
	float speed_L=0;
	float speed_R=0;
//	float speed_L=0;
//	float speed_R=0;
	uint16_t counter_L =0;
	uint16_t counter_R =0;
	int8_t Dir_L=0;
	int8_t Dir_R=0;
/* USER CODE END Variables */
/* Definitions for OLEDTask */
osThreadId_t OLEDTaskHandle;
const osThreadAttr_t OLEDTask_attributes = {
  .name = "OLEDTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for icmTask */
osThreadId_t icmTaskHandle;
const osThreadAttr_t icmTask_attributes = {
  .name = "icmTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for EncoderTask */
osThreadId_t EncoderTaskHandle;
const osThreadAttr_t EncoderTask_attributes = {
  .name = "EncoderTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for tb6612Task */
osThreadId_t tb6612TaskHandle;
const osThreadAttr_t tb6612Task_attributes = {
  .name = "tb6612Task",
  .stack_size = 192 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartOLEDTask(void *argument);
void StarticmTask(void *argument);
void StartEncoderTask(void *argument);
void Starttb6612Task(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of OLEDTask */
  OLEDTaskHandle = osThreadNew(StartOLEDTask, NULL, &OLEDTask_attributes);

  /* creation of icmTask */
  icmTaskHandle = osThreadNew(StarticmTask, NULL, &icmTask_attributes);

  /* creation of EncoderTask */
  EncoderTaskHandle = osThreadNew(StartEncoderTask, NULL, &EncoderTask_attributes);

  /* creation of tb6612Task */
  tb6612TaskHandle = osThreadNew(Starttb6612Task, NULL, &tb6612Task_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartOLEDTask */
/**
  * @brief  Function implementing the OLEDTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartOLEDTask */
void StartOLEDTask(void *argument)
{
  /* USER CODE BEGIN StartOLEDTask */
  /* Infinite loop */
	for(;;)
  {
  	for (uint8_t i = 0; i <= 255; i+=3) {
      OLED_NewFrame();
      OLED_DrawImage((128 - (bilibiliImg.w)) / 2, 0, &bilibiliImg, OLED_COLOR_NORMAL);
      OLED_PrintString(128 - i, 64 - 42, "hello", &font16x16, OLED_COLOR_NORMAL);
      OLED_ShowFrame();
    }
	}
  /* USER CODE END StartOLEDTask */
}

/* USER CODE BEGIN Header_StarticmTask */
/**
* @brief Function implementing the icmTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StarticmTask */
void StarticmTask(void *argument)
{
  /* USER CODE BEGIN StarticmTask */
  /* Infinite loop */
  for(;;)
  {
		
		Complementary_Filter_1D(gyro_x,accel_y,accel_z,gyro_z);
		//Vofa_FireWater("%f,%f\r\n" ,current_angle_pitch,current_angle_yaw); 
    osDelay(5);
  }
  /* USER CODE END StarticmTask */
}

/* USER CODE BEGIN Header_StartEncoderTask */
/**
* @brief Function implementing the EncoderTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartEncoderTask */
void StartEncoderTask(void *argument)
{
  /* USER CODE BEGIN StartEncoderTask */

  /* Infinite loop */
  for(;;)
  {	
//		HAL_IWDG_Refresh(&hiwdg);

    counter_R=__HAL_TIM_GET_COUNTER(&htim1);
		if(HAL_GPIO_ReadPin (Dir1_GPIO_Port, Dir1_Pin)) Dir_R=-1;
		else Dir_R=1;
		speed_R=Dir_R*360*counter_R/1024.0f;
		//sprintf(message,"R spd:%f \r\n",speed_R);
		//HAL_UART_Transmit(&huart1,(uint8_t*)message,strlen(message),100);
		__HAL_TIM_SET_COUNTER(&htim1, 0);
		
		counter_L=__HAL_TIM_GET_COUNTER(&htim2);
		if(HAL_GPIO_ReadPin (Dir2_GPIO_Port, Dir2_Pin)) Dir_L=1;
		else Dir_L=-1;
		speed_L=Dir_L*360*counter_L/1024.0f;
		//sprintf(message,"L spd:%f \r\n",speed_L);
		//HAL_UART_Transmit(&huart1,(uint8_t*)message,strlen(message),100);
		__HAL_TIM_SET_COUNTER(&htim2, 0);
		
    osDelay(5);
  }
  /* USER CODE END StartEncoderTask */
}

/* USER CODE BEGIN Header_Starttb6612Task */
/**
* @brief Function implementing the tb6612Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Starttb6612Task */
PID_Controller pid_ang;
PID_Controller pid_spdL;
PID_Controller pid_spdR;
#define Forward 1
#define Backward 0
void Starttb6612Task(void *argument)
{
  /* USER CODE BEGIN Starttb6612Task */
	//speed control                                      value:pwm
	pid_spdL = PID_Init(5.0f, 0.3f, 0.0f, 70.0f, -70.0f);
	pid_spdR = PID_Init(5.0f, 0.3f, 0.0f, 70.0f, -70.0f);
	//angle control                                      value:speed
	pid_ang = PID_Init(-2.8f, 0.00f, 0.0f, 60.0f, -60.0f);
	
	
  /* Infinite loop */
  for(;;)
  { 
														// 模拟控制循环
											//  float current_angle = 170.0f;  // 当前角度（度）
											//  float current_angular_velocity = 2.0f;  // 当前角速度（rad/s）
    /*    pid1     */
        // 计算PID输出
     PID_Result result_ang = PID_Calculate_angle(pid_ang , 113, current_angle_pitch , gyro_x/16.4f);
	//	PID_Result result_ang = PID_Calculate(pid_ang , 113 , current_angle_pitch );

		// 更新PID控制器状态
		pid_ang = result_ang.pid;
		//result_ang.output
//					sprintf(message,"cur=%.2f out=%.2f \r\n",current_angle_pitch, result_ang.output);
//					HAL_UART_Transmit(&huart1,(uint8_t*)message,strlen(message),100);
		
		
		

		
		/*    pid2     */
					// 计算PID输出
		PID_Result result_spdL = PID_Calculate(pid_spdL ,result_ang.output , speed_L);
		PID_Result result_spdR = PID_Calculate(pid_spdR ,result_ang.output , speed_R);
		                             //          result_ang.output
//        // 更新PID控制器状态
    pid_spdL = result_spdL.pid;
		pid_spdR = result_spdR.pid;
		
				//sprintf(message,"cur=%.2f out=%.2f \r\n",speed_R, result_spd.output);
				//HAL_UART_Transmit(&huart1,(uint8_t*)message,strlen(message),100);
        
										//        // 模拟系统响应（简化示例）
										//        current_angle += result_spd.output;  // 简化模型
										//        current_angular_velocity = result_spd.output;  // 简化模型
		int8_t pwmA=result_spdR.output;
		int8_t pwmB=result_spdL.output;
		static uint8_t pwm_change_direction_dead_line=8;
		static uint8_t pwm_change_direction_dead_flag=0;
    if(pwmA>=pwm_change_direction_dead_line && pwmB>=pwm_change_direction_dead_line){
			pwm_change_direction_dead_flag=Forward;
			tb6612_Forward(pwmA,pwmB);
		}
		else if(pwmA<=-pwm_change_direction_dead_line && pwmB<=-pwm_change_direction_dead_line){
			pwm_change_direction_dead_flag=Backward;
			tb6612_Backward(-pwmA,-pwmB);
		}
		else{
			if(pwm_change_direction_dead_flag==Forward)
				tb6612_Forward(0,0);
			if(pwm_change_direction_dead_flag==Backward)
				tb6612_Backward(0,0);
		}
		
			
          //  pid_spd = PID_SetParameters(pid_spd, 1.2f, 0.08f, 0.06f);
     Vofa_FireWater("%f,%f\r\n" ,result_ang.output,current_angle_pitch); 

		osDelay(5);
	//vTaskDelayUntil
    
  }
  /* USER CODE END Starttb6612Task */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

