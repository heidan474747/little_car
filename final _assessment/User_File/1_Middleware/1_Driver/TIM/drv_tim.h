#ifndef DRV_TIM_H
#define DRV_TIM_H

#include "stm32f4xx_hal.h"
#include "tim.h"

typedef void (*TIM_Call_Back)();









void TIM_Init(TIM_Call_Back   Callback_Function);


#endif