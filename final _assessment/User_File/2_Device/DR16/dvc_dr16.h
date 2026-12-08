#ifndef DVC_DR16_H
#define DVC_DR16_H

#include "stm32f4xx_hal.h"

struct Struct_DR16_Data
{
    // 右摇杆X, 原 speed_y
    float Right_X;
    // 右摇杆Y, 原 speed_x
    float Right_Y;
    // 左摇杆X, 原 turn
    float Left_X;
};


class Class_DR16
{
public:
    inline float Get_Right_X();

    inline float Get_Right_Y();

    inline float Get_Left_X();

    void UART_RxCpltCallback(uint8_t *Rx_Data, uint16_t Length);

protected:
    // 常量

    // 摇杆偏移量
    const float Rocker_Offset = 1024.0f;
    // 摇杆总刻度, 由 0~2047 映射到 -1~1
    const float Rocker_Num = 660.0f;

    Struct_DR16_Data Data = {0.0f, 0.0f, 0.0f};

    void Data_Process(uint8_t *Rx_Data);
};

inline float Class_DR16::Get_Right_X() { return (Data.Right_X); }
inline float Class_DR16::Get_Right_Y() { return (Data.Right_Y); }
inline float Class_DR16::Get_Left_X() { return (Data.Left_X); }

#endif

