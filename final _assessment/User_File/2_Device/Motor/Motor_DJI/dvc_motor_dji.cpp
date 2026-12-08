#include "dvc_motor_dji.h"



void Class_Motor_DJI_C620::Init(Enum_Motor_DJI_ID __CAN_Rx_ID,int16_t __Gearbox_Rate,float __LPF_Alpha, float __Direction)
{
    uint8_t *tmp_tx_data = nullptr;
    tmp_tx_data = CAN1_0x200_Tx_Data;//临时选择CAN1还是CAN2
    if (tmp_tx_data != nullptr) { Tx_Data = &tmp_tx_data[(__CAN_Rx_ID - Motor_DJI_ID_0x201) * 2]; }
    Gearbox_Rate  = __Gearbox_Rate;//减速比
    Direction     = __Direction;//电机方向
    LPF_Alpha     = __LPF_Alpha;//滤波系数

}

void Class_Motor_DJI_C620::Data_Process(uint8_t *Rx_Data)
{
    int16_t tmp_omega = (int16_t) (((uint16_t) Rx_Data[2] << 8) | Rx_Data[3]);
    Now_Omega_Raw = Direction * (float) ((float)tmp_omega / Gearbox_Rate);

}

void Class_Motor_DJI_C620::CAN_RxCpltCallback(uint8_t *Rx_Data) { Data_Process(Rx_Data); }


void Class_Motor_DJI_C620::Output()
{
    if (Tx_Data == nullptr) { return; }

    int16_t tmp_out = (int16_t)(Direction *PID_Omega.Get_Out());

    Tx_Data[0] = (tmp_out >> 8) & 0xFF;
    Tx_Data[1] = tmp_out & 0xFF;
}


void Class_Motor_DJI_C620::TIM_Calculate_PeriodElapsedCallback()
{
    Now_Omega += LPF_Alpha * (Now_Omega_Raw - Now_Omega);//滤波

    PID_Omega.Set_Target(Target_Omega);
    PID_Omega.Set_Now(Now_Omega);
    PID_Omega.TIM_Calculate_PeriodElapsedCallback();

    Output();
}



