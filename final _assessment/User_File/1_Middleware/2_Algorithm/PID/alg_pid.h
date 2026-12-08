#ifndef ALG_PID_H
#define ALG_PID_H


class Class_PID
{
public:
  void Init(float __K_P, float __K_I, float __K_D, float __I_Out_Max = 0.0f, float __Out_Max = 0.0f);

  inline float Get_Integral_Error();
  inline float Get_Out();
  inline void Set_K_P(float __K_P);
  inline void Set_K_I(float __K_I);
  inline void Set_K_D(float __K_D);
  inline void Set_I_Out_Max(float __I_Out_Max);
  inline void Set_Out_Max(float __Out_Max);
  inline void Set_Target(float __Target);
  inline void Set_Now(float __Now);
  inline void Set_Integral_Error(float __Integral_Error);

  void TIM_Calculate_PeriodElapsedCallback();


protected:
  float K_P = 0.0f;
  // PID的I
  float K_I = 0.0f;
  // PID的D
  float K_D = 0.0f;

  // 积分限幅, 0为不限制
  float I_Out_Max = 0.0f;
  // 输出限幅, 0为不限制
  float Out_Max = 0.0f;

  // 目标值
  float Target = 0.0f;
  // 当前值
  float Now = 0.0f;
  float Pre_Error = 0.0f;
  // 积分值
  float Integral_Error = 0.0f;
  // 输出值
  float Out = 0.0f;


};

inline float Class_PID::Get_Integral_Error() { return (Integral_Error); }

inline float Class_PID::Get_Out() { return (Out); }

inline void Class_PID::Set_K_P(float __K_P) { K_P = __K_P; }

inline void Class_PID::Set_K_I(float __K_I) { K_I = __K_I; }

inline void Class_PID::Set_K_D(float __K_D) { K_D = __K_D; }

inline void Class_PID::Set_I_Out_Max(float __I_Out_Max) { I_Out_Max = __I_Out_Max; }

inline void Class_PID::Set_Out_Max(float __Out_Max) { Out_Max = __Out_Max; }

inline void Class_PID::Set_Target(float __Target) { Target = __Target; }

inline void Class_PID::Set_Now(float __Now) { Now = __Now; }

inline void Class_PID::Set_Integral_Error(float __Integral_Error) { Integral_Error = __Integral_Error; }



#endif