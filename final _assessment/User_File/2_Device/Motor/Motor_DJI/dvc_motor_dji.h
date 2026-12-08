#ifndef DVC_MOTOR_DJI_H
#define DVC_MOTOR_DJI_H


#include "1_Middleware/2_Algorithm/PID/alg_pid.h"
#include "1_Middleware/1_Driver/CAN/drv_can.h"


enum Enum_Motor_DJI_ID
{
    Motor_DJI_ID_0x201 = 0x201,
    Motor_DJI_ID_0x202,
    Motor_DJI_ID_0x203,
    Motor_DJI_ID_0x204,
};


class Class_Motor_DJI_C620
{
public:
    Class_PID PID_Omega;
    void Init(Enum_Motor_DJI_ID __CAN_Rx_ID,int16_t __Gearbox_Rate,float __LPF_Alpha, float __Direction);
    void CAN_RxCpltCallback(uint8_t *Rx_Data) ;
    void TIM_Calculate_PeriodElapsedCallback();
    uint8_t *Tx_Data = nullptr;
    inline float Get_Now_Omega();

    inline float Get_Target_Omega();
    inline void Set_Target_Omega(float __Target_Omega);

protected:
    float LPF_Alpha = 0.2f;
    int16_t Gearbox_Rate=36;
    float Direction=1.0f;
    float Now_Omega_Raw=0.0f;
    float Now_Omega=0.0f;

    float Target_Omega = 0.0f;

    void Output();
    void Data_Process(uint8_t *Rx_Data);

};

inline float Class_Motor_DJI_C620::Get_Now_Omega() { return (Now_Omega); }
inline float Class_Motor_DJI_C620::Get_Target_Omega() { return (Target_Omega); }
inline void Class_Motor_DJI_C620::Set_Target_Omega(float __Target_Omega) { Target_Omega = __Target_Omega; }







#endif