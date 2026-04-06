#ifndef __ACTUATOR_ENCODER_H__
#define __ACTUATOR_ENCODER_H__

#include "main.h" // 包含HAL库定义

// ================= 用户配置区 (移植修改此处) =================

// 定义两路推杆使用的定时器句柄
// 请确保在 main.c 中这些句柄是可见的 (通常由CubeMX生成)
extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim8;

#define ACTUATOR1_TIM_HANDLE    &htim1
#define ACTUATOR2_TIM_HANDLE    &htim8

// 编码器参数配置
#define ENCODER_TIM_PERIOD      65535   // 定时器 ARR 值 (16位定时器通常为65535)
#define ENCODER_FILTER_VAL      8      // 滤波值 (仅作记录，实际在CubeMX配置)
#define ENCODER_LINES           7       // 磁编码器线数 [cite: 106, 122]
#define ENCODER_MULTIPLIER      4       // TI1 and TI2 模式下的4倍频 
#define PULSES_PER_REV          (ENCODER_LINES * ENCODER_MULTIPLIER) // 每圈28脉冲
// ==========================================================

// 推杆编码器对象结构体
typedef struct {
    TIM_HandleTypeDef *htim;    // 定时器句柄
    int32_t  total_count;       // 累计总脉冲数 (处理溢出后的真实位置)
    uint16_t  last_counter_val;  // 上一次读取的CNT值
    int16_t  speed_raw;         // 当前速度 (单位: 脉冲/采样周期)
    int8_t   direction;         // 方向: +1 (伸出/正转), -1 (缩回/反转), 0 (静止)
} ActuatorEncoder_t;

// 函数声明
void Actuator_Encoder_Init(void);
void Actuator_Encoder_Update(ActuatorEncoder_t *encoder);
int32_t Actuator_Get_Position(ActuatorEncoder_t *encoder);
int16_t Actuator_Get_Speed(ActuatorEncoder_t *encoder);
void Actuator_Reset_Position(ActuatorEncoder_t *encoder);

// 暴露给外部的实例
extern ActuatorEncoder_t g_actuator1;
extern ActuatorEncoder_t g_actuator2;

#endif /* __ACTUATOR_ENCODER_H__ */