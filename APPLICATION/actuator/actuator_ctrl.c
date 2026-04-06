#include "actuator_ctrl.h"
#include "math.h"

int32_t target_L_ticks, target_R_ticks;
uint8_t homing_done = 0;
uint8_t homing_time = 0;
static uint16_t stop_confirm_count = 0;

void actuator_Init(void) {
		HAL_TIM_Encoder_Start(&htim1, TIM_CHANNEL_ALL); // 开启编码器接口
		HAL_TIM_Encoder_Start(&htim8, TIM_CHANNEL_ALL);
	
		Actuator_Driver_Init();
    Actuator_Encoder_Init();

}

void actuator_SetTarget(float x, float y) {
    float y_joint = y - CLAW_H;
    // 逆运动学公式
		float l1=x + BASE_A;
		float l2=x - BASE_A;
    float L1 = sqrtf((l1*l1) + (y_joint*y_joint));
    float L2 = sqrtf((l2*l2) + (y_joint*y_joint));
//	float L1=150.0f;
//	float L2=150.0f;
    // 计算需要的伸长量 (当前长度 - 最小长度)
    float extension_L = L1 - L_MIN;
    float extension_R = L2 - L_MIN;
    
    // 安全限幅：伸长量不能小于0，不能大于最大行程(75mm)
    if(extension_L < 0) extension_L = 0;
    if(extension_L > 75.0f) extension_L = 75.0f;
    
    if(extension_R < 0) extension_R = 0;
    if(extension_R > 75.0f) extension_R = 75.0f;
	
    target_L_ticks = (int32_t)((L1 - L_MIN) * TICKS_PER_MM);
    target_R_ticks = (int32_t)((L2 - L_MIN) * TICKS_PER_MM);
}

void actuator_Task(void) {
    // 归零
    if (homing_done == 0) {
        //向后退
        Actuator_Set_Motion(&g_pusher1, ACTUATOR_DIR_BACK, 1000);
        Actuator_Set_Motion(&g_pusher2, ACTUATOR_DIR_BACK, 1000);

        Actuator_Encoder_Update(&g_actuator1);
        Actuator_Encoder_Update(&g_actuator2);
        homing_time++;
			
        //启动缓冲
        if (homing_time >= 20) { 
            if (g_actuator1.direction == 0 && g_actuator2.direction == 0) {
                stop_confirm_count++; // 计数器累加
            } 
            else {
                stop_confirm_count = 0; 
            }

            //判定阈值
            if (stop_confirm_count >= 100) { 
                homing_done = 1;
                
                // 停止电机
                Actuator_Set_Motion(&g_pusher1, ACTUATOR_DIR_STOP, 0);
                Actuator_Set_Motion(&g_pusher2, ACTUATOR_DIR_STOP, 0);
                
                // 归零后重置位置计数
                g_actuator1.total_count = 0;
                g_actuator2.total_count = 0;
            }
        }
        
        // 归零未完成时，直接退出函数
        return; 
    }

    // 位置控制 

    Actuator_Encoder_Update(&g_actuator1);
    Actuator_Encoder_Update(&g_actuator2);

    // 左推杆
    int errL = target_L_ticks - g_actuator1.total_count;
    if (errL > 30) {
        Actuator_Set_Motion(&g_pusher1, ACTUATOR_DIR_FORWARD, 666);
    } else if (errL < -30) {
        Actuator_Set_Motion(&g_pusher1, ACTUATOR_DIR_BACK, 666);
    } else {
        Actuator_Set_Motion(&g_pusher1, ACTUATOR_DIR_STOP, 666);
    }

    // 右推杆
    int errR = target_R_ticks - g_actuator2.total_count; // 假设你有 target_R_ticks
    if (errR > 30) {
        Actuator_Set_Motion(&g_pusher2, ACTUATOR_DIR_FORWARD, 666);
    } else if (errR < -30) {
        Actuator_Set_Motion(&g_pusher2, ACTUATOR_DIR_BACK, 666);
    } else {
        Actuator_Set_Motion(&g_pusher2, ACTUATOR_DIR_STOP, 666);
    }
}