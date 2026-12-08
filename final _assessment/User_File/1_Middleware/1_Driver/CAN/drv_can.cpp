#include "drv_can.h"





Struct_CAN_Manage_Object CAN1_Manage_Object = {};
uint8_t CAN1_0x200_Tx_Data[8];

static void can_filter_config(CAN_HandleTypeDef *hcan, uint32_t filter_bank)
{
    CAN_FilterTypeDef filter = {0};

    filter.FilterBank           = filter_bank;
    filter.FilterMode           = CAN_FILTERMODE_IDMASK;
    filter.FilterScale          = CAN_FILTERSCALE_32BIT;
    filter.FilterIdHigh         = 0x0000;
    filter.FilterIdLow          = 0x0000;
    filter.FilterMaskIdHigh     = 0x0000;
    filter.FilterMaskIdLow      = 0x0000;
    filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
    filter.FilterActivation     = ENABLE;
    filter.SlaveStartFilterBank = 14;

    HAL_CAN_ConfigFilter(hcan, &filter);
}

void CAN_Init( CAN_HandleTypeDef *hcan,CAN_Call_Back Callback_Function)
{
    if (hcan->Instance == CAN1)
    {
        can_filter_config(hcan, 0);
        HAL_CAN_Start(hcan);
        __HAL_CAN_ENABLE_IT(hcan, CAN_IT_RX_FIFO0_MSG_PENDING);

        CAN1_Manage_Object.Callback_Function = Callback_Function;
    }
}

void CAN_Send_Data(uint16_t ID,uint8_t *Data,uint16_t Length)
{
    CAN_TxHeaderTypeDef tx_header = {};
    uint32_t            used_mailbox;
    tx_header.StdId = ID;
    tx_header.ExtId = 0;
    tx_header.IDE   = CAN_ID_STD;
    tx_header.RTR   = CAN_RTR_DATA;
    tx_header.DLC   = Length;

    HAL_CAN_AddTxMessage(&hcan1, &tx_header, Data, &used_mailbox);
}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    if (hcan->Instance == CAN1)
    {
        HAL_CAN_GetRxMessage(&hcan1,CAN_RX_FIFO0,&CAN1_Manage_Object.Rx_Buffer.Header,CAN1_Manage_Object.Rx_Buffer.Data);
        if (CAN1_Manage_Object.Callback_Function != nullptr)
        {
            CAN1_Manage_Object.Callback_Function(&CAN1_Manage_Object.Rx_Buffer);
        }

    }
}