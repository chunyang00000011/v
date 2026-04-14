#ifndef __ACTUATOR_DRIVER_H__
#define __ACTUATOR_DRIVER_H__

#include "main.h" // 引入 HAL 库及 CubeMX 生成的定义

// ================= 类型定义 =================

/**
 * @brief 电机运动方向枚举
 */
typedef enum {
    ACTUATOR_DIR_STOP    = 0, // 停止 (Coast/Brake取决于驱动芯片，TB6612 IN1=0 IN2=0 为空挡滑行)
    ACTUATOR_DIR_FORWARD = 1, // 正转/伸出
    ACTUATOR_DIR_BACK = 2  // 反转/缩回
} Actuator_Dir_t;

/**
 * @brief 推杆电机句柄结构体
 * 包含驱动一个电机所需的所有硬件资源
 */
typedef struct {
    // PWM 相关
    TIM_HandleTypeDef *htim;       // PWM 定时器句柄 (如 &htim12)
    uint32_t           pwm_channel; // PWM 通道 (如 TIM_CHANNEL_1)
    
    // 方向控制 GPIO 相关
    GPIO_TypeDef      *in1_port;   // AIN1/BIN1 端口
    uint16_t           in1_pin;    // AIN1/BIN1 引脚
    GPIO_TypeDef      *in2_port;   // AIN2/BIN2 端口
    uint16_t           in2_pin;    // AIN2/BIN2 引脚

} Actuator_Handle_t;

// ================= 全局实例声明 =================
// 方便在 main.c 中直接调用
extern Actuator_Handle_t g_pusher1;
extern Actuator_Handle_t g_pusher2;

// ================= 函数接口 =================

/**
 * @brief 初始化推杆驱动 (启动 PWM)
 */
void Actuator_Driver_Init(void);

/**
 * @brief 设置推杆运动状态
 * @param handle: 推杆句柄指针
 * @param dir:    方向 (ACTUATOR_DIR_FORWARD / REVERSE / STOP)
 * @param speed:  速度 (PWM占空比，范围 0 ~ 1000，对应 CubeMX 设置的 ARR)
 */
void Actuator_Set_Motion(Actuator_Handle_t *handle, Actuator_Dir_t dir, uint16_t speed);

#endif /* __ACTUATOR_DRIVER_H__ */


