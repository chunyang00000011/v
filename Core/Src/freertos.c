/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "actuator_encoder.h"
#include "actuator_driver.h"
#include "actuator_ctrl.h"
#include "remote.h"    // 引入遥控器数据结构与宏定义
#include "pneumatic.h" // 引入气动夹爪控制头文件

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
extern RC_ctrl_t *rc_data; // 引入 main.c 中的遥控器数据指针
/* USER CODE END Variables */
osThreadId defaultTaskHandle;
osThreadId RobotMotorHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void const * argument);
void RobotMotor_f(void const * argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* GetIdleTaskMemory prototype (linked to static allocation support) */
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize );

/* USER CODE BEGIN GET_IDLE_TASK_MEMORY */
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];

void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
{
  *ppxIdleTaskTCBBuffer = &xIdleTaskTCBBuffer;
  *ppxIdleTaskStackBuffer = &xIdleStack[0];
  *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
  /* place for user code */
}
/* USER CODE END GET_IDLE_TASK_MEMORY */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of defaultTask */
  osThreadDef(defaultTask, StartDefaultTask, osPriorityAboveNormal, 0, 2560);
  defaultTaskHandle = osThreadCreate(osThread(defaultTask), NULL);

  /* definition and creation of RobotMotor */
  osThreadDef(RobotMotor, RobotMotor_f, osPriorityIdle, 0, 1280);
  RobotMotorHandle = osThreadCreate(osThread(RobotMotor), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  // 1. 定义推杆的初始坐标（开机时先让推杆处于安全位置）
  float current_x = 0.0f;
  float current_y = 179.05f;
  
  // 2. 配置摇杆死区与灵敏度
  const int16_t deadband = 20;       // 死区：过滤摇杆回中时的轻微抖动误差
  const float sensitivity = 0.003f;  // 灵敏度：决定摇杆推到底时移动的速度大小

  /* Infinite loop */
  for(;;)
  {
    // 3. 核心保护：确保遥控器非空、在线，并且推杆已经完成了开机归零动作
    if (rc_data && RemoteControlIsOnline() && homing_done == 1) {
        
        // ------------- 【摇杆：控制推杆XY轴】 -------------
        // 读取左摇杆水平方向 (X轴)
        // rocker_l_ 对应遥控器左边摇杆的左右拨动
        if (rc_data[TEMP].rc.rocker_l_ > deadband || rc_data[TEMP].rc.rocker_l_ < -deadband) {
            current_x -= rc_data[TEMP].rc.rocker_l_ * sensitivity;
        }

        // 读取右摇杆竖直方向 (Y轴)
        // rocker_r1 对应遥控器右边摇杆的上下拨动
        if (rc_data[TEMP].rc.rocker_r1 > deadband || rc_data[TEMP].rc.rocker_r1 < -deadband) {
            current_y += rc_data[TEMP].rc.rocker_r1 * sensitivity;
        }

        // ------------- 【拨轮：控制气动夹爪】 -------------
        // dial 对应遥控器左上角的侧边拨轮，范围大约在 -660 到 660 之间
        // 设定 300 的防误触阈值：拨轮往上推打开夹爪，往下推关闭夹爪
        if (rc_data[TEMP].rc.dial > 300) {
            Set_Gripper(GRIPPER_OPEN);
        } else if (rc_data[TEMP].rc.dial < -300) {
            Set_Gripper(GRIPPER_CLOSE);
        }


        // 4. 软件限位保护 (⭐⭐⭐极其重要⭐⭐⭐)
        // 宝宝，你需要根据你机械臂/推杆真实的物理运动极限，修改这里的上下限值，防止机械卡死！
        if(current_x > 100.0f) current_x = 100.0f;
        if(current_x < -100.0f) current_x = -100.0f;
        if(current_y > 250.0f) current_y = 250.0f;
        if(current_y < 150.0f) current_y = 150.0f;
    }

    // 5. 下发目标坐标并执行闭环控制
    actuator_SetTarget(current_x, current_y);
    actuator_Task();

    osDelay(2);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_RobotMotor_f */
/**
* @brief Function implementing the RobotMotor thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_RobotMotor_f */
void RobotMotor_f(void const * argument)
{
  /* USER CODE BEGIN RobotMotor_f */
  /* Infinite loop */
  for(;;)
  {

    osDelay(2);
  }
  /* USER CODE END RobotMotor_f */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */