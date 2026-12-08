#include "alg_pid.h"


void Class_PID::Init(float __K_P, float __K_I, float __K_D, float __I_Out_Max, float __Out_Max)
{
    K_P       = __K_P;
    K_I       = __K_I;
    K_D       = __K_D;
    I_Out_Max = __I_Out_Max;
    Out_Max   = __Out_Max;
}


void Class_PID::TIM_Calculate_PeriodElapsedCallback()
{
    float error = Target - Now;

    // 积分
    Integral_Error += error;
    if (I_Out_Max != 0.0f)
    {
        if (Integral_Error > I_Out_Max) { Integral_Error = I_Out_Max; }
        if (Integral_Error < -I_Out_Max) { Integral_Error = -I_Out_Max; }
    }

    // 位置式 PID 输出
    Out = K_P * error + K_I * Integral_Error + K_D * (error - Pre_Error);

    // 输出限幅
    if (Out_Max != 0.0f)
    {
        if (Out > Out_Max) { Out = Out_Max; }
        if (Out < -Out_Max) { Out = -Out_Max; }
    }


    Pre_Error = error;

}






