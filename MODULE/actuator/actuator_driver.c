#include "actuator_driver.h"
#include "tim.h"  // 引入 tim.h 以获取 htim12 变量

// ================= 实例定义 =================

/* * 根据之前的接线方案进行实例化：
 * 推杆1 (Motor A): TIM12_CH1 (PB14), AIN1(PF0), AIN2(PF1)
 * 推杆2 (Motor B): TIM12_CH2 (PB15), BIN1(PB12), BIN2(PB13)
 */
Actuator_Handle_t g_pusher1 = {
    .htim        = &htim12,
    .pwm_channel = TIM_CHANNEL_1,
    .in1_port    = GPIOF,
    .in1_pin     = GPIO_PIN_0,
    .in2_port    = GPIOF,
    .in2_pin     = GPIO_PIN_1
};

Actuator_Handle_t g_pusher2 = {
    .htim        = &htim12,
    .pwm_channel = TIM_CHANNEL_2,
    .in1_port    = GPIOB,
    .in1_pin     = GPIO_PIN_12,
    .in2_port    = GPIOB,
    .in2_pin     = GPIO_PIN_13
};

// ================= 函数实现 =================

/**
 * @brief 初始化驱动，启动 PWM 输出
 * 注意：GPIO 的初始化代码由 CubeMX 在 main.c 的 MX_GPIO_Init 中生成，此处只需启动 PWM
 */
void Actuator_Driver_Init(void) {
    HAL_TIM_PWM_Start(g_pusher1.htim, g_pusher1.pwm_channel);
    HAL_TIM_PWM_Start(g_pusher2.htim, g_pusher2.pwm_channel);
}

/**
 * @brief 核心驱动函数
 */
void Actuator_Set_Motion(Actuator_Handle_t *handle, Actuator_Dir_t dir, uint16_t speed) {
    // 1. 安全限幅 (防止输入超过 ARR 值 999)
    if (speed > 999) {
        speed = 999;
    }

    // 2. 根据方向设置 GPIO 电平 (TB6612 逻辑)
    switch (dir) {
        case ACTUATOR_DIR_FORWARD:
            // 正转: IN1 = High, IN2 = Low
            HAL_GPIO_WritePin(handle->in1_port, handle->in1_pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(handle->in2_port, handle->in2_pin, GPIO_PIN_RESET);
            break;

        case ACTUATOR_DIR_BACK:
            // 反转: IN1 = Low, IN2 = High
            HAL_GPIO_WritePin(handle->in1_port, handle->in1_pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(handle->in2_port, handle->in2_pin, GPIO_PIN_SET);
            break;

        case ACTUATOR_DIR_STOP:
        default:
            // 停止: IN1 = Low, IN2 = Low (Short Brake / Coast)
            HAL_GPIO_WritePin(handle->in1_port, handle->in1_pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(handle->in2_port, handle->in2_pin, GPIO_PIN_RESET);
            speed = 0; // 停止时 PWM 强制为 0
            break;
    }

    // 3. 设置 PWM 占空比 (修改 CCR 寄存器)
    __HAL_TIM_SET_COMPARE(handle->htim, handle->pwm_channel, speed);
}



