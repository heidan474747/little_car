#include "dvc_dr16.h"



void Class_DR16::UART_RxCpltCallback(uint8_t *Rx_Data, uint16_t Length)
{
    if (Length == 18) { Data_Process(Rx_Data); }
}


void Class_DR16::Data_Process(uint8_t *Rx_Data)
{
    // 通道0: 右摇杆X
    uint16_t tmp_channel_0 = (Rx_Data[0] | Rx_Data[1] << 8) & 0x7FF;
    // 通道1: 右摇杆Y
    uint16_t tmp_channel_1 = (Rx_Data[1] >> 3 | Rx_Data[2] << 5) & 0x7FF;
    // 通道2: 左摇杆X
    uint16_t tmp_channel_2 = (Rx_Data[2] >> 6 | Rx_Data[3] << 2 | Rx_Data[4] << 10) & 0x7FF;

    // 归一化
    Data.Right_X = (tmp_channel_0 - Rocker_Offset) / Rocker_Num;
    Data.Right_Y = (tmp_channel_1 - Rocker_Offset) / Rocker_Num;
    Data.Left_X  = (tmp_channel_2 - Rocker_Offset) / Rocker_Num;
}


