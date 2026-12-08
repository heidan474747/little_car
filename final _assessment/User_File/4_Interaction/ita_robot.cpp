#include "ita_robot.h"

void Class_Robot::Init()
{
    // 底盘初始化(四个 C620 + 四个轮速环 PID)
    Chassis.Init();
}

void Class_Robot::TIM_2ms_Calculate_PeriodElapsedCallback()
{
    // 遥控器 → 底盘目标速度
    // 原 main.c: v_x=(speed_x-1024)/330, v_y=(speed_y-1024)/330, omenga=-(turn-1024)/110
    // 遥控器已归一化到约 -1~1, 因此分别等价于乘 2.0 和 6.0
    Chassis.Set_Target_Velocity_X(DR16.Get_Right_Y() * 2.0f);
    Chassis.Set_Target_Velocity_Y(DR16.Get_Right_X() * 2.0f);
    Chassis.Set_Target_Omega(-DR16.Get_Left_X() * 6.0f);

    // 底盘运动学解算 + 轮速环, 结果写入 0x200 发送缓冲区
    Chassis.TIM_2ms_Calculate_PeriodElapsedCallback();
}