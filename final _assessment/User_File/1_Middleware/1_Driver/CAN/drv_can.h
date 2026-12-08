#ifndef DRV_CAN_H
#define DRV_CAN_H

#include "stm32f4xx_hal.h"
#include "can.h"


struct Struct_CAN_Rx_Buffer
{
    CAN_RxHeaderTypeDef Header;
    uint8_t             Data[8];
};

typedef void (*CAN_Call_Back)(Struct_CAN_Rx_Buffer *);

struct Struct_CAN_Manage_Object
{
    CAN_HandleTypeDef *  CAN_Handler;
    Struct_CAN_Rx_Buffer Rx_Buffer;
    CAN_Call_Back        Callback_Function;
};

extern uint8_t CAN1_0x200_Tx_Data[8];

extern Struct_CAN_Manage_Object CAN1_Manage_Object;

void CAN_Init( CAN_HandleTypeDef *hcan,CAN_Call_Back Callback_Function);

void CAN_Send_Data(uint16_t ID,uint8_t *Data,uint16_t Length);





#endif
