#ifndef PNEUMATIC_APP_H
#define PNEUMATIC_APP_H

#include "main.h"



/* ========================== 硬件引脚映射 ========================== */
#define VALVE_PORT      GPIOE
#define VALVE_PIN       GPIO_PIN_13


/* ========================== 逻辑方向映射 ========================== */
//如果发现夹爪动作反了，只需要把这里的 GPIO_PIN_SET 和 GPIO_PIN_RESET 互换一下即可

#define Valve_action_level   GPIO_PIN_SET   
#define Valve_release_level  GPIO_PIN_RESET  


/* ========================== 状态枚举定义 ========================== */
typedef enum {
    GRIPPER_CLOSE = 0, // 夹爪关闭
    GRIPPER_OPEN  = 1  // 夹爪打开
} Grab_e;


/* ========================== 对外API接口 ========================== */
// 气动夹爪初始化函数
void Pneumatic_Init(void);

// 设置夹爪状态 state: GRIPPER_OPEN (打开) 或 GRIPPER_CLOSE (关闭)
void Set_Gripper(Grab_e state);

#endif /* PNEUMATIC_APP_H */