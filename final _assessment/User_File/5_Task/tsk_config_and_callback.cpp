#include "tsk_config_and_callback.h"

#include "1_Middleware/1_Driver/CAN/drv_can.h"
#include "1_Middleware/1_Driver/TIM/drv_tim.h"
#include "1_Middleware/1_Driver/UART/drv_uart.h"
#include "4_Interaction/ita_robot.h"

#include <stdio.h>
#include <string.h>


Class_Robot Robot;

static char Debug_Buffer[64];

static uint32_t Debug_Print_Count = 0;


void Task1ms_TIM4_Callback()
{
    static int calculate_mod1 = 0;
    static int calculate_mod5 = 0;
    calculate_mod1++;
    calculate_mod5++;
    if (calculate_mod1 == 1)
    {
        calculate_mod1 = 0;

    }
    if (calculate_mod5 == 5)
    {
        calculate_mod5 = 0;

        Robot.TIM_2ms_Calculate_PeriodElapsedCallback();
        CAN_Send_Data(0x200,CAN1_0x200_Tx_Data,8);
    }
}

void DR16_UART3_Callback(uint8_t *Buffer, uint16_t Length)
{
    Robot.DR16.UART_RxCpltCallback(Buffer, Length);
}

void Device_CAN1_Callback(Struct_CAN_Rx_Buffer *CAN_RxMessage)
{
    switch (CAN_RxMessage->Header.StdId)
    {
        case (0x201):
        {
            // 左后
            Robot.Chassis.Motor_Wheel[2].CAN_RxCpltCallback(CAN_RxMessage->Data);

            break;
        }
        case (0x202):
        {
            // 右后
            Robot.Chassis.Motor_Wheel[3].CAN_RxCpltCallback(CAN_RxMessage->Data);

            break;
        }
        case (0x203):
        {
            // 左前
            Robot.Chassis.Motor_Wheel[0].CAN_RxCpltCallback(CAN_RxMessage->Data);

            break;
        }
        case (0x204):
        {
            // 右前
            Robot.Chassis.Motor_Wheel[1].CAN_RxCpltCallback(CAN_RxMessage->Data);

            break;
        }
    }


}

void Task_Init()
{
    Robot.Init();
    CAN_Init( &hcan1,Device_CAN1_Callback);
    TIM_Init(Task1ms_TIM4_Callback);
    UART_Init(&huart3,DR16_UART3_Callback,18);

    HAL_TIM_Base_Start_IT(&htim4);

}

void Task_Loop()
{
    Debug_Print_Count++;
    if (Debug_Print_Count > 1000)
    {
        Debug_Print_Count = 0;

        sprintf(Debug_Buffer, "%.2f,%.2f,%.2f,%.2f,%.2f\n", Robot.Chassis.Motor_Wheel[0].Get_Now_Omega(),
                Robot.Chassis.Motor_Wheel[1].Get_Now_Omega(), Robot.Chassis.Motor_Wheel[2].Get_Now_Omega(),
                Robot.Chassis.Motor_Wheel[3].Get_Now_Omega(), Robot.Chassis.Get_Target_Wheel_Omega(0));

        UART_Send_Data(&huart1, (uint8_t *) Debug_Buffer, strlen(Debug_Buffer));
    }
}