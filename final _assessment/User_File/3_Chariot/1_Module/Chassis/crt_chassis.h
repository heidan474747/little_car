#ifndef CRT_CHASSIS_H
#define CRT_CHASSIS_H


#include "2_Device/Motor/Motor_DJI/dvc_motor_dji.h"

class Class_Chassis
{
public:
    // 轮向电机
    Class_Motor_DJI_C620 Motor_Wheel[4];
    void Init();

    inline float Get_Target_Velocity_X();

    inline float Get_Target_Velocity_Y();

    inline float Get_Target_Omega();

    inline float Get_Target_Wheel_Omega(int index);

    inline void Set_Target_Velocity_X(float __Target_Velocity_X);

    inline void Set_Target_Velocity_Y(float __Target_Velocity_Y);

    inline void Set_Target_Omega(float __Target_Omega);


    void TIM_2ms_Calculate_PeriodElapsedCallback();


protected:
    // 轮组半径, m
    const float Wheel_Radius = 0.058f;
    // 原 main.c 中的 L, m
    const float Wheel_Half_Length = 0.09794f;
    // 原 main.c 中的 W, m
    const float Wheel_Half_Width = 0.1163f;

    // 单轮最大转速限幅, 原 speed_max
    const float Max_Wheel_Omega = 3000.0f;
    // 电机安装方向, 在电机 Init() 时传入, 与原代码中对右前/右后取反一致
    const float Wheel_Direction[4] = {1.0f, -1.0f, 1.0f, -1.0f};

    const float K_P = 5.0f;
    const float K_I = 0.25f;
    const float K_D = 0.075f;
    const float Integral_Out_Max = 3000.0f;
    const float Out_Max = 6000.0f;



    float Target_Velocity_X = 0.0f;

    float Target_Velocity_Y = 0.0f;

    float Target_Omega = 0.0f;

    float Target_Wheel_Omega[4] = {0.0f, 0.0f, 0.0f, 0.0f};

    void Kinematics_Inverse_Resolution();
    static float Get_Max_Wheel(float a, float b, float c, float d);
};


inline float Class_Chassis::Get_Target_Velocity_X() { return (Target_Velocity_X); }

inline float Class_Chassis::Get_Target_Velocity_Y() { return (Target_Velocity_Y); }

inline float Class_Chassis::Get_Target_Omega() { return (Target_Omega); }


inline float Class_Chassis::Get_Target_Wheel_Omega(int index) { return (Target_Wheel_Omega[index]); }


inline void Class_Chassis::Set_Target_Velocity_X(float __Target_Velocity_X)
{
    Target_Velocity_X = __Target_Velocity_X;
}


inline void Class_Chassis::Set_Target_Velocity_Y(float __Target_Velocity_Y)
{
    Target_Velocity_Y = __Target_Velocity_Y;
}


inline void Class_Chassis::Set_Target_Omega(float __Target_Omega)
{
    Target_Omega = __Target_Omega;
}










#endif