#ifndef DRV_UART_H
#define DRV_UART_H


#include "stm32f4xx_hal.h"
#include "usart.h"

#define UART_BUFFER_SIZE 512



typedef void (*UART_Call_Back)(uint8_t *Buffer, uint16_t Length);

struct Struct_UART_Manage_Object
{
    UART_HandleTypeDef *UART_Handler;
    uint8_t             Rx_Buffer[UART_BUFFER_SIZE];
    uint16_t            Rx_Buffer_Length;
    UART_Call_Back      Callback_Function;
};


extern Struct_UART_Manage_Object UART3_Manage_Object;

void UART_Init(UART_HandleTypeDef *huart,UART_Call_Back Callback_Function,uint16_t Rx_Buffer_Length);
void UART_Send_Data(UART_HandleTypeDef *huart,uint8_t *Data, uint16_t Length);




#endif