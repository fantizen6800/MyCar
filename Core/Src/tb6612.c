/**
 * @file tb6612.c
 * @brief tb6612双H桥电机驱动器控制实现
 */

#include "tb6612.h"
#include "tim.h"


#define PWMA_TIM  &htim3
#define PWMB_TIM  &htim3
#define PWMA_CH   TIM_CHANNEL_1
#define PWMB_CH   TIM_CHANNEL_2

/** @brief 最大速度值 */
#define MAX_SPEED 99


/**
 * @brief 设置PWMA_引脚的PWM占空比
 * @param duty 占空比值
 */
static inline void __SetPWMA_PWM(uint8_t duty)
{
   __HAL_TIM_SET_COMPARE(PWMA_TIM, PWMA_CH, duty);
}

/**
 * @brief 设置PWMB引脚的PWM占空比
 * @param duty 占空比值
 */
static inline void __SetPWMB_PWM(uint8_t duty)
{
    __HAL_TIM_SET_COMPARE(PWMB_TIM, PWMB_CH, duty);
}

/**
 * @brief 初始化tb6612
 */
void tb6612_Init(void)
{
    HAL_TIM_PWM_Start(PWMA_TIM, PWMA_CH);
    HAL_TIM_PWM_Start(PWMB_TIM, PWMB_CH);
}

/**
 * @brief 控制电机前进
 * @param speed 速度值（0-100）
 */
// left:B right:A
void tb6612_Forward(uint8_t speedA,uint8_t speedB)
{
    if (speedA > MAX_SPEED)
        speedA = MAX_SPEED;
    if (speedB > MAX_SPEED)
        speedB = MAX_SPEED;
		
     __SetPWMA_PWM(speedA);
     __SetPWMB_PWM(speedB);
		
		HAL_GPIO_WritePin(AIN1_GPIO_Port,AIN1_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(AIN2_GPIO_Port,AIN2_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(BIN1_GPIO_Port,BIN1_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(BIN2_GPIO_Port,BIN2_Pin,GPIO_PIN_SET);
    
}

/**
 * @brief 控制电机后退
 * @param speed 速度值（0-100）
 */
void tb6612_Backward(uint8_t speedA,uint8_t speedB)
{
    if (speedA > MAX_SPEED)
        speedA = MAX_SPEED;
    if (speedB > MAX_SPEED)
        speedB = MAX_SPEED;
    
		 __SetPWMA_PWM(speedA);
     __SetPWMB_PWM(speedB);
		
		HAL_GPIO_WritePin(AIN1_GPIO_Port,AIN1_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(AIN2_GPIO_Port,AIN2_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(BIN1_GPIO_Port,BIN1_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(BIN2_GPIO_Port,BIN2_Pin,GPIO_PIN_RESET);
}

/**
 * @brief 电机刹车
 */
void tb6612_Brake(void)
{
		 __SetPWMA_PWM(0);
     __SetPWMB_PWM(0);
	
		HAL_GPIO_WritePin(AIN1_GPIO_Port,AIN1_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(AIN2_GPIO_Port,AIN2_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(BIN1_GPIO_Port,BIN1_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(BIN2_GPIO_Port,BIN2_Pin,GPIO_PIN_SET);
}

/**
 * @brief 电机滑行
 */
void tb6612_Coast(void)
{
		 __SetPWMA_PWM(0);
     __SetPWMB_PWM(0);
	
		HAL_GPIO_WritePin(AIN1_GPIO_Port,AIN1_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(AIN2_GPIO_Port,AIN2_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(BIN1_GPIO_Port,BIN1_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(BIN2_GPIO_Port,BIN2_Pin,GPIO_PIN_RESET);
}
