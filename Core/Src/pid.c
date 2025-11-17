//#include <stdio.h>
#include  "pid.h"
// PID控制器结构体

/**
 * PID控制器初始化
 * @return 初始化后的PID控制器
 */
PID_Controller PID_Init(float kp, float ki, float kd, 
                       float output_max, float output_min) {
    PID_Controller pid;
    pid.kp = kp;
    pid.ki = ki;
    pid.kd = kd;
    pid.error_sum = 0.0f;
    pid.error_pre = 0.0f;
    pid.output_max = output_max;
    pid.output_min = output_min;
    pid.integral_max = output_max;
    return pid;
}

/**
 * PID计算函数
 * @param pid PID控制器  
 * @param current 当前角度
 * @param w_radps 角速度（用于微分项）
 * @return 更新后的PID控制器和输出值的结构体
 */

PID_Result PID_Calculate(PID_Controller pid, float set, float current) {
    PID_Result result;

    // 计算当前误差
    float error = set - current;

    // 比例项
    float proportional = pid.kp * error;

    // 积分项（带积分限幅防饱和）
    pid.error_sum += error;

    // 积分项限幅
    if (pid.error_sum > pid.integral_max) {
        pid.error_sum = pid.integral_max;
    }
    else if (pid.error_sum < -pid.integral_max) {
        pid.error_sum = -pid.integral_max;
    }

    float integral = pid.ki * pid.error_sum;

    // 微分项
    float derivative = pid.kd * (error-pid.error_pre);

    // 计算PID输出
    float output = proportional + integral + derivative;

    // 输出限幅
    if (output > pid.output_max) {
        output = pid.output_max;
    }
    else if (output < pid.output_min) {
        output = pid.output_min;
    }
    pid.error_pre = error;
    result.pid = pid;
    result.output = output;

    return result;
}

PID_Result PID_Calculate_angle(PID_Controller pid, float set, float current, float w_radps) {
    PID_Result result;
    
    // 计算当前误差
    float error = set-current;
    
    // 比例项
    float proportional = pid.kp * error;
    
    // 积分项（带积分限幅防饱和）
    pid.error_sum += error ;
    
    // 积分项限幅
    if (pid.error_sum > pid.integral_max) {
        pid.error_sum = pid.integral_max;
    } else if (pid.error_sum < -pid.integral_max) {
        pid.error_sum = -pid.integral_max;
    }
    
    float integral = pid.ki * pid.error_sum;
    
    // 微分项（根据您的公式使用角速度w_radps）
    float derivative = pid.kd * w_radps;
    
    // 计算PID输出
    float output = proportional + integral + derivative;
    
    // 输出限幅
    if (output > pid.output_max) {
        output = pid.output_max;
    } else if (output < pid.output_min) {
        output = pid.output_min;
    }
    
    result.pid = pid;
    result.output = output;
    
    return result;
}

/**
 * 重置PID控制器（清除积分项和上一次误差）
 * @param pid PID控制器
 * @return 重置后的PID控制器
 */
PID_Controller PID_Reset(PID_Controller pid) {
    pid.error_sum = 0.0f;
    return pid;
}

/**
 * 设置PID参数
 * @param pid PID控制器
 * @param kp 比例系数
 * @param ki 积分系数
 * @param kd 微分系数
 * @return 更新参数后的PID控制器
 */
PID_Controller PID_SetParameters(PID_Controller pid, float kp, float ki, float kd) {
    pid.kp = kp;
    pid.ki = ki;
    pid.kd = kd;
    return pid;
}
