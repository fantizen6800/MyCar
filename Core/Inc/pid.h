#ifndef PID_H_
#define PID_H_
typedef struct {
    float kp;           // 比例系数
    float ki;           // 积分系数  
    float kd;           // 微分系数
    float error_sum;    // 误差累计值
    float error_pre;    // 前一次值
    float output_max;   // 输出最大值限制
    float output_min;   // 输出最小值限制
    float integral_max; // 积分项最大值限制
} PID_Controller;
typedef struct {
    PID_Controller pid;  // 更新后的PID控制器
    float output;        // PID输出值
} PID_Result;

PID_Controller PID_Init(float kp, float ki, float kd, 
                       float output_max, float output_min);

PID_Result PID_Calculate(PID_Controller pid, float set, float current);

PID_Result PID_Calculate_angle(PID_Controller pid, float set, float current, float w_radps) ;

PID_Controller PID_Reset(PID_Controller pid) ;

PID_Controller PID_SetParameters(PID_Controller pid, float kp, float ki, float kd);


#endif