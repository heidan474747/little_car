#include "crt_chassis.h"

#include <math.h>

void Class_Chassis::Init()
{
    // 轮向电机初始化
    Motor_Wheel[0].Init( Motor_DJI_ID_0x203, 36, 0.2f, Wheel_Direction[0]); // 左前
    Motor_Wheel[1].Init( Motor_DJI_ID_0x204, 36, 0.2f, Wheel_Direction[1]); // 右前
    Motor_Wheel[2].Init( Motor_DJI_ID_0x201, 36, 0.2f, Wheel_Direction[2]); // 左后
    Motor_Wheel[3].Init(Motor_DJI_ID_0x202, 36, 0.2f, Wheel_Direction[3]); // 右后


    for (int i = 0; i < 4; i++)
    {
        Motor_Wheel[i].PID_Omega.Init(K_P, K_I, K_D, Integral_Out_Max, Out_Max);
    }
}

void Class_Chassis::Kinematics_Inverse_Resolution()
{
    float tmp_circumference = 2.0f * 3.1415926f * Wheel_Radius;
    float tmp_distance      = Wheel_Half_Length + Wheel_Half_Width;

    Target_Wheel_Omega[0] = (Target_Velocity_X - Target_Velocity_Y - Target_Omega * tmp_distance) / tmp_circumference * 60.0f;
    Target_Wheel_Omega[1] = (Target_Velocity_X + Target_Velocity_Y + Target_Omega * tmp_distance) / tmp_circumference * 60.0f;
    Target_Wheel_Omega[2] = (Target_Velocity_X + Target_Velocity_Y - Target_Omega * tmp_distance) / tmp_circumference * 60.0f;
    Target_Wheel_Omega[3] = (Target_Velocity_X - Target_Velocity_Y + Target_Omega * tmp_distance) / tmp_circumference * 60.0f;

    // 给最大轮子速度限幅, 防止无法达到数据造成乱跑
    float tmp_max = Get_Max_Wheel(Target_Wheel_Omega[0], Target_Wheel_Omega[1], Target_Wheel_Omega[2],
                                  Target_Wheel_Omega[3]);

    if (tmp_max > Max_Wheel_Omega)
    {
        float tmp_scale = Max_Wheel_Omega / tmp_max;

        for (int i = 0; i < 4; i++) { Target_Wheel_Omega[i] *= tmp_scale; }
    }
}

void Class_Chassis::TIM_2ms_Calculate_PeriodElapsedCallback()
{
    Kinematics_Inverse_Resolution();

    // 下发给电机
    for (int i = 0; i < 4; i++)
    {
        Motor_Wheel[i].Set_Target_Omega(Target_Wheel_Omega[i]);
    }


    for (int i = 0; i < 4; i++) { Motor_Wheel[i].TIM_Calculate_PeriodElapsedCallback(); }
}



float Class_Chassis::Get_Max_Wheel(float a, float b, float c, float d)
{
    a = fabsf(a);
    b = fabsf(b);
    c = fabsf(c);
    d = fabsf(d);

    return fmaxf(fmaxf(fmaxf(a, b), c), d);
}
