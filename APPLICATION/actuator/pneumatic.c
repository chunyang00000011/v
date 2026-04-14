#include "pneumatic.h"

// 当前夹爪的逻辑状态
static Grab_e current_state = GRIPPER_CLOSE; 


// 气动夹爪初始化
void Pneumatic_Init(void)
{
    // 上电默认让电磁阀处于释放状态
    HAL_GPIO_WritePin(VALVE_PORT, VALVE_PIN, Valve_release_level);
    current_state = GRIPPER_CLOSE;
}

// 设置夹爪状态   state: GRIPPER_OPEN(打开) 或 GRIPPER_CLOSE(关闭)
void Set_Gripper(Grab_e state)
{
    if (state == GRIPPER_OPEN) 
    {
        // 执行打开动作
        HAL_GPIO_WritePin(VALVE_PORT, VALVE_PIN, Valve_action_level);
        current_state = GRIPPER_OPEN;
    } 
    else if (state == GRIPPER_CLOSE) 
    {
        // 执行关闭动作
        HAL_GPIO_WritePin(VALVE_PORT, VALVE_PIN, Valve_release_level);
        current_state = GRIPPER_CLOSE;
    }
}
