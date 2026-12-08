#ifndef ITA_ROBOT_H
#define ITA_ROBOT_H


#include "2_Device/DR16/dvc_dr16.h"
#include "3_Chariot/1_Module/Chassis/crt_chassis.h"

class Class_Robot
{
public:
    // 遥控器
    Class_DR16 DR16;

    // 底盘
    Class_Chassis Chassis;

    void Init();

    void TIM_2ms_Calculate_PeriodElapsedCallback();
};





#endif