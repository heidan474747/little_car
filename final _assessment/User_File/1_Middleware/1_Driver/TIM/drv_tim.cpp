#include "drv_tim.h"

TIM_Call_Back      TIM4_Manage_Object_Callback_Function;


void TIM_Init(TIM_Call_Back   Callback_Function)
{
    TIM4_Manage_Object_Callback_Function = Callback_Function;
}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM4)
    {
        TIM4_Manage_Object_Callback_Function();
    }
}