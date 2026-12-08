#include "drv_uart.h"


Struct_UART_Manage_Object UART3_Manage_Object = {};

void UART_Init(UART_HandleTypeDef *huart,UART_Call_Back Callback_Function,uint16_t Rx_Buffer_Length)
{

     UART3_Manage_Object.Callback_Function= Callback_Function;
    UART3_Manage_Object.Rx_Buffer_Length=Rx_Buffer_Length;
    HAL_UARTEx_ReceiveToIdle_DMA(huart, UART3_Manage_Object.Rx_Buffer, UART3_Manage_Object.Rx_Buffer_Length);

}

void UART_Send_Data(UART_HandleTypeDef *huart,uint8_t *Data, uint16_t Length)
{
    HAL_UART_Transmit(huart, Data, Length, 1000);
}


void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (UART3_Manage_Object.Callback_Function != nullptr)
    {
        UART3_Manage_Object.Callback_Function(UART3_Manage_Object.Rx_Buffer, Size);
    }
    HAL_UARTEx_ReceiveToIdle_DMA(huart, UART3_Manage_Object.Rx_Buffer, UART3_Manage_Object.Rx_Buffer_Length);

}


void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    Struct_UART_Manage_Object *tmp_manage_object = &UART3_Manage_Object;

    if (tmp_manage_object == nullptr) { return; }

    __HAL_UART_CLEAR_OREFLAG(huart);
    huart->ErrorCode = HAL_UART_ERROR_NONE;
    HAL_UARTEx_ReceiveToIdle_DMA(huart, tmp_manage_object->Rx_Buffer, tmp_manage_object->Rx_Buffer_Length);
}
