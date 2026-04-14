#ifndef __ACTUATOR_CTRL_H__
#define __ACTUATOR_CTRL_H__

#include "actuator_encoder.h"
#include "actuator_driver.h"

// 物理参数定义 (根据CAD数据)
#define BASE_A      57.50f    // 底座支点间距之半
#define CLAW_H      52.498f   // 夹爪偏移量
#define L_MIN       132.50f   // 推杆最小长度
#define TICKS_PER_MM 1367.4f   // 总行程75mm 总脉冲数（Total Count）：102555。
extern uint8_t homing_done;
extern uint8_t homing_time;
void actuator_Init(void);
void actuator_SetTarget(float x, float y);
void actuator_Task(void); // 放入定时器中断或OS任务

#endif