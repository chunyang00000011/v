#include "actuator_encoder.h"
#include "actuator_driver.h"
#include "FreeRTOS.h"
#include "cmsis_os.h"
// 定义全局实例
ActuatorEncoder_t g_actuator1;
ActuatorEncoder_t g_actuator2;

/**
 * @brief  初始化编码器结构体并开启定时器
 */
void Actuator_Encoder_Init(void) {
	
		
    // 初始化推杆1
    g_actuator1.htim = ACTUATOR1_TIM_HANDLE;
    g_actuator1.total_count = 0;
    g_actuator1.last_counter_val = 0;
    g_actuator1.speed_raw = 0;
    g_actuator1.direction = 0;

    // 初始化推杆2
    g_actuator2.htim = ACTUATOR2_TIM_HANDLE;
    g_actuator2.total_count = 0;
    g_actuator2.last_counter_val = 0;
    g_actuator2.speed_raw = 0;
    g_actuator2.direction = 0;

    // 开启硬件定时器编码器模式
    HAL_TIM_Encoder_Start(g_actuator1.htim, TIM_CHANNEL_ALL);
    HAL_TIM_Encoder_Start(g_actuator2.htim, TIM_CHANNEL_ALL);
	
		// 初始清零CNT，防止初始值随机
    __HAL_TIM_SET_COUNTER(g_actuator1.htim, 0);
    __HAL_TIM_SET_COUNTER(g_actuator2.htim, 0);
}

/**
 * @brief  更新编码器数据 (需在主循环或高频定时器中断中调用)
 * 建议调用频率: 100Hz ~ 1kHz
 * @param  encoder: 推杆对象指针
 */
void Actuator_Encoder_Update(ActuatorEncoder_t *encoder) {
    // 读取当前硬件计数器值 (0 ~ 65535)
    uint16_t curr_counter = __HAL_TIM_GET_COUNTER(encoder->htim);
    
    // 计算自上次调用以来的增量 (利用int16_t溢出特性自动处理过零)
    int16_t diff = (int16_t)(curr_counter - encoder->last_counter_val);
    
    // 更新累计值
    encoder->total_count += diff;
    
    // 更新速度 (即单位时间内的脉冲增量)
    encoder->speed_raw = diff;
    
    // 更新方向
    if (diff > 0) {
        encoder->direction = 1;
    } else if (diff < 0) {
        encoder->direction = -1;
    } else {
        encoder->direction = 0;
    }
    
    // 保存当前值供下次计算
    encoder->last_counter_val = curr_counter;
}

/**
 * @brief  获取当前绝对位置 (累计脉冲数)
 */
int32_t Actuator_Get_Position(ActuatorEncoder_t *encoder) {
    return encoder->total_count;
}

/**
 * @brief  获取当前原始速度 (脉冲/周期)
 */
int16_t Actuator_Get_Speed(ActuatorEncoder_t *encoder) {
    return encoder->speed_raw;
}

/**
 * @brief  位置清零 (通常在接触限位开关时调用)
 */
void Actuator_Reset_Position(ActuatorEncoder_t *encoder) {
    encoder->total_count = 0;
    __HAL_TIM_SET_COUNTER(encoder->htim, 0);
    encoder->last_counter_val = 0;
}

