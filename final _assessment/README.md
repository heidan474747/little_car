# PID_M3508 —— CLion / CMake 重构说明

这个工程原来是用 CubeMX + Keil5 写的，业务代码几乎都堆在 `Core/Src/main.c` 里。
现在按 `robowalker2024bottominfantry-main/test` 的分层思路重新组织，并改成 CLion 可以直接打开的 CMake 工程。

**只做了“拆分 + 封装”**：电机 ID、方向、PID 参数、限幅、200Hz 控制周期、低通滤波、运动学公式、串口打印格式都保持原样。
没有加入标准框架里的 AHRS、裁判系统、超电、USB、DSP、Eigen 等本项目暂时没有的东西。

---

## 1. 怎么用 CLion 打开

1. CLion → `File` → `Open`，选择这个文件夹（`final/wheel`，即包含 `CMakeLists.txt` 的这一层）。
2. 等待 CMake 配置完成。可选构建类型：`Debug` / `Release`。
3. 点击 Build，生成文件在 CLion 的构建目录下（默认 `cmake-build-debug/` 或 `cmake-build-release/`）：
   - `PID_M3508.elf`
   - `PID_M3508.hex`
   - `PID_M3508.bin`

工具链要求：

- `arm-none-eabi-gcc` / `arm-none-eabi-g++` 在系统 PATH 中（本机是 `D:\STM32CubeCLT_1.18.0\GNU-tools-for-STM32\bin`）。
- CMake 与 Ninja 用 CLion 自带的即可。

> 注意：本机 `D:\STM32CubeCLT_1.18.0\CMake\bin\cmake.exe`（3.28.1）在 configure 阶段会直接崩溃，
> 用 CLion 自带的 CMake（4.4.x）正常。若在终端手敲 `cmake`，请用 CLion 自带的那一个。
>
> 如果 CLion 也崩，去 `Settings` → `Build, Execution, Deployment` → `CMake`，把 `CMake executable`
> 改成 `D:\DLion\CLion 2026.3.0.1\bin\cmake\win\x64\bin\cmake.exe`（按你机器上的 CLion 安装路径）。

已验证：

- Debug：ROM 43,704 B / RAM 8,336 B
- Release：ROM 43,192 B / RAM 8,336 B
- 编译器：GNU Tools for STM32 13.3.1

**只做了编译验证，没有上机跑过。** 上机前建议先架空轮子、确认 CAN 和遥控器方向。

---

## 2. 目录结构

```
final/wheel/
├── CMakeLists.txt                  CLion 工程入口
├── STM32F407IGHX_FLASH.ld          GCC 链接脚本（1024K ROM / 128K RAM）
├── Core/
│   ├── Inc/                        CubeMX 生成的头文件（未改）
│   ├── Src/                        CubeMX 生成的初始化代码（main.c 已瘦身）
│   └── Startup/startup_stm32f407xx.s   GCC 启动文件（Keil 的 .s 不能直接用）
├── Drivers/                        STM32F4 HAL + CMSIS（未改）
├── MDK-ARM/                        原 Keil 工程（保留做对照，不再同步）
├── User_Config/                    OpenOCD 下载配置（ST-Link / DAPLink）
├── .run/                           CLion 运行配置
└── User_File/                      ★ 新写的用户代码
    ├── 1_Middleware/
    │   ├── 1_Driver/
    │   │   ├── CAN/drv_can.{h,cpp}
    │   │   ├── UART/drv_uart.{h,cpp}
    │   │   └── TIM/drv_tim.{h,cpp}
    │   └── 2_Algorithm/
    │       └── PID/alg_pid.{h,cpp}
    ├── 2_Device/
    │   ├── DR16/dvc_dr16.{h,cpp}
    │   └── Motor/Motor_DJI/dvc_motor_dji.{h,cpp}
    ├── 3_Chariot/
    │   └── 1_Module/Chassis/crt_chassis.{h,cpp}
    ├── 4_Interaction/
    │   └── ita_robot.{h,cpp}
    └── 5_Task/
        └── tsk_config_and_callback.{h,cpp}
```

分层仍然遵守“只能向下调用”：

```
5_Task  →  4_Interaction  →  3_Chariot  →  2_Device  →  1_Middleware
```

- 全局对象只有 `Robot`，放在 `5_Task`；`Robot` 里再持有 `DR16` 和 `Chassis`。
- 四个 C620 是 `Class_Chassis` 的成员，每个 C620 内部带一个 `PID_Omega`；都在 `Class_Chassis::Init()` 里初始化。
- `4_Interaction` 只做“遥控器 → 底盘目标值”的映射；本项目没有云台、发射机构、裁判系统等交互逻辑，所以 `Class_Robot` 里没有标准框架那么多东西。
- 本项目没有多个上层共用的对象，所以没有用指针注入。

---

## 3. 原 main.c 的每一块去了哪里

| 原 main.c 里的东西 | 现在的位置 |
|---|---|
| `Kp/Ki/Kd/OUT_MAX/OUT_MIN/INT_MAX/INT_MIN` | `crt_chassis.h` 的常量 + `Class_PID::Init()` |
| `v_fl/v_fr/v_bl/v_br` | `Class_Chassis::Target_Wheel_Omega[4]` |
| `act_fl/.../act_br` | `Class_Motor_DJI_C620::Now_Omega_Raw` |
| `act_fl_f/.../act_br_f`、`LPF_ALPHA` | `Class_Motor_DJI_C620::Now_Omega` + `LPF_Alpha` |
| `current_fl/.../current_br` | `Class_Motor_DJI_C620::Output()` 里写入 0x200 缓冲区 |
| `PID_Control()` | `Class_PID::TIM_Calculate_PeriodElapsedCallback()` |
| `get_max_wheel()` | `Class_Chassis::Get_Max_Wheel()` |
| `CAN_Filter_Init()` | `can_filter_config()`（`drv_can.cpp`） |
| `CAN_Send_Msg1()` | `CAN_Send_Data()`（`drv_can.cpp`） |
| `CAN_Receive_Msg()` 轮询 | `HAL_CAN_RxFifo0MsgPendingCallback()` + `Device_CAN1_Callback()` |
| `DBUS_Decode()` / `dbus_buf` / `dbus_ready` | `Class_DR16::UART_RxCpltCallback()` |
| `speed_x/speed_y/turn` | `Class_DR16::Data.Right_X / Right_Y / Left_X` |
| `v_x/v_y/omenga` | `Class_Robot::TIM_5ms_Calculate_PeriodElapsedCallback()` 里由 DR16 算给 Chassis |
| `HAL_UARTEx_RxEventCallback()` | `drv_uart.cpp` + `DR16_UART3_Callback()` |
| `HAL_UART_ErrorCallback()` | `drv_uart.cpp` |
| `HAL_TIM_PeriodElapsedCallback()` | `drv_tim.cpp` + `Task1ms_TIM4_Callback()` |
| `while(1)` 里的打印 | `Task_Loop()` |
| 串口打印缓冲区 `buf` | `Task_Loop()` 里的 `Debug_Buffer` |

`main.c` 现在只剩 CubeMX 的初始化和：

```c
Task_Init();

while (1)
{
  Task_Loop();
}
```

---

## 4. 运行链路（和原来一样）

```
USART3 DMA 空闲中断
  → HAL_UARTEx_RxEventCallback()            drv_uart.cpp
  → DR16_UART3_Callback()                   tsk_config_and_callback.cpp
  → Robot.DR16.UART_RxCpltCallback()        18 字节 → 三路摇杆归一化

CAN1 RX0 中断
  → HAL_CAN_RxFifo0MsgPendingCallback()     drv_can.cpp
  → Device_CAN1_Callback()                  tsk_config_and_callback.cpp
  → Robot.Chassis.Motor_Wheel[i].CAN_RxCpltCallback()   0x201~0x204 → 转速反馈

TIM4 1ms 中断
  → HAL_TIM_PeriodElapsedCallback()         drv_tim.cpp
  → Task1ms_TIM4_Callback()                 tsk_config_and_callback.cpp
      每 5 个 tick（5ms / 200Hz）:
        Robot.TIM_5ms_Calculate_PeriodElapsedCallback()
          DR16 → Chassis 目标 vx/vy/ω
          Chassis 运动学逆解 + 3000 限幅
        四个 C620 的 5ms 回调：低通 → PID → 写 0x200 缓冲区
        CAN_Send_Data(&hcan1, 0x200, ...)
```

---

## 5. 刻意保持不变的细节

- **CAN ID 与顺序**：0x203 左前、0x204 右前、0x201 左后、0x202 右后；0x200 帧顺序仍是 `[左后, 右后, 左前, 右前]`。
- **右前/右后取反**：`Wheel_Direction[4] = {+1, -1, +1, -1}`，在 `Class_Motor_DJI_C620::Init()` 时作为 `Direction` 传入；反馈和输出都在电机内部乘这个方向，和原代码 `act_fr = -raw/36`、`current_fr = -PID(...)` 完全等价，所以调试打印里右轮的符号也和原来一致。
- **PID**：`Kp=5, Ki=0.25, Kd=0.075`，积分限幅 ±3000，输出限幅 ±6000，后两轮 Kp+0.5，200Hz 计算一次。
- **反馈滤波**：`Now_Omega += 0.2 * (Now_Omega_Raw - Now_Omega)`，仍在 200Hz 里做。
- **运动学**：`L=0.09794, W=0.1163, r=0.058`，单轮最大 3000，四个公式一字未改。
- **遥控器**：通道 0/1/2，`(ch-1024)/660` 归一化后再乘 2.0 / 2.0 / 6.0，与原来的 `/330`、`/110` 数值完全等价。
- **调试打印**：仍是 `%.2f,%.2f,%.2f,%.2f,%.2f\n`，仍是每 1000 次循环一次，走 USART1 115200 阻塞发送。
- **外设配置**：`Core/Src/can.c`、`usart.c`、`tim.c`、`dma.c`、`gpio.c`、`SystemClock_Config()` 均未改。

> 数值等价性用脚本对随机输入做过对比：新旧两边电流输出的最大差异约 1.8e-12（只是浮点舍入）。

---

## 6. 为了改成框架结构，机制上改了三处

1. **CAN 接收：轮询 → RX0 中断**
   原先是主循环里 `CAN_Receive_Msg()` 轮询，现在改成 `HAL_CAN_RxFifo0MsgPendingCallback()` 回调。
   为此在 `stm32f4xx_it.c` 的 `USER CODE BEGIN 1` 里补了 `CAN1_RX0_IRQHandler()`，
   并在 `drv_can.cpp` 的 `CAN_Init()` 里打开 `CAN1_RX0_IRQn`。
   这样主循环里那个阻塞的串口打印不会再拖慢 CAN 接收。

   > 如果以后在 CubeMX 的 NVIC 面板里勾选了 `CAN1_RX0_IRQn`，CubeMX 会在生成区再生成一个同名的
   > `CAN1_RX0_IRQHandler()`，记得把 `USER CODE BEGIN 1` 里的那一份删掉，避免重复定义。

2. **遥控器归一化移到设备层**
   原来在 main 里直接 `(raw-1024)/330`，现在 `Class_DR16` 输出约 -1~1，
   `Class_Robot::TIM_5ms_Calculate_PeriodElapsedCallback()` 再乘 2.0 / 6.0。数值不变，但“传感器归一化”和“最大速度”分开了。

3. **PID 和低通滤波放进电机类**
   原来 `PID_Control()` 和 `act_xx_f` 都在 main.c 里按四个轮子写死；
   现在每个 `Class_Motor_DJI_C620` 自带一个 `PID_Omega` 和一个安装方向 `Direction`，`Class_Chassis` 只负责解算目标和下发。
   PID 仍然 5ms 调一次。

另外，工程从 Keil 的 ARMCC 换成了 GCC：加了 `Core/Startup/startup_stm32f407xx.s`、`STM32F407IGHX_FLASH.ld`、`syscalls.c`、`sysmem.c`，业务代码从 C 改成了 C++ 类（框架本身也是 C++）。

**没有引入 `init_finished` 总闸**：本工程先 `Robot.Init()`（内部 `Chassis.Init()`），再 `CAN_Init()` / `UART_Init()`，最后才启动 TIM4，中断不会碰到未初始化的对象。以后如果调整初始化顺序，建议补上这个标志。

---

## 7. 调参改哪里

| 想改什么 | 改哪里 |
|---|---|
| 轮速环 P/I/D、积分/输出限幅 | `crt_chassis.h` 的 `K_P/K_I/K_D/Integral_Out_Max/Out_Max` |
| 后轮 P 偏置 | `crt_chassis.h` 的 `Back_Wheel_K_P_Offset` |
| 反馈低通系数 | `Class_Motor_DJI_C620::Init()` 的 `__LPF_Alpha`（默认 0.2） |
| 最大轮速 | `crt_chassis.h` 的 `Max_Wheel_Omega` |
| 车体尺寸 | `crt_chassis.h` 的 `Wheel_Half_Length/Wheel_Half_Width` |
| 最大线速度/角速度 | `4_Interaction/ita_robot.cpp` 里的 `2.0f` / `6.0f` |
| 调试打印周期/内容 | `Task_Loop()` |
| 电机 ID/方向 | `Class_Chassis::Init()` 和 `Wheel_Direction` |

---

## 8. 下载 / 调试

- ST-Link：`.run/PID_M3508.stlink`，配置文件 `User_Config/stlink.cfg`
- DAPLink：`.run/PID_M3508.daplink`，配置文件 `User_Config/daplink.cfg`

`.run` 里用的是 `$PROJECT_DIR$` 宏；如果 CLion 没有展开，改成工程里 `User_Config` 的绝对路径即可。
这两个运行配置需要 CLion 的 Embedded Development 插件。

---

## 9. 暂时保留但没用的东西

- `MX_CAN2_Init()` 仍然调用，但 CAN2 没有配过滤器、没有启动、没有注册回调（和原工程一致）。
- `MX_USART2_UART_Init()`、`MX_USART6_UART_Init()` 仍然调用，但没有注册接收回调（和原工程一致）。
- `MDK-ARM` 目录保留做对照；它引用的还是旧文件列表，**不要再用 Keil 编译这个工程**。
- `.ioc` 没有改，CubeMX 里仍显示 MDK-ARM 工具链。如果以后要在 CubeMX 里重新生成，建议先备份 `CMakeLists.txt` 和 `User_File`。
- 遥控器没有做掉线保护：USART3 收不到数据时，DR16 会保留最后一帧的摇杆值，底盘目标也保持不变（和原工程一致）。如果要“掉线自动停车”，需要像标准框架那样加 `TIM_100ms_Alive_PeriodElapsedCallback()` 心跳。
- 调试打印是阻塞发送，而且每 1000 次主循环就打印一次；主循环现在很空，实际会几乎连续打印。原工程也是这样。如果觉得串口太吵，把 `Task_Loop()` 里的 `Debug_Print_Count > 1000` 改大，或者注释掉 `UART_Send_Data()`。

---

## 10. 以后加新模块的套路

1. 新外设/协议 → `1_Middleware/1_Driver/`，照 `drv_can` / `drv_uart` 写一个 `Struct_Xxx_Manage_Object` + `Xxx_Init()` + HAL 回调分发。
2. 纯算法 → `1_Middleware/2_Algorithm/`，写成 `Class_Xxx`，`Init()` + `TIM_Calculate_PeriodElapsedCallback()`。
3. 具体硬件 → `2_Device/`，负责“解析协议 / 换算单位 / 写发送缓冲”。
4. 机构 → `3_Chariot/1_Module/`，只做运动学/动力学，向下调用设备层。
5. 人机交互 → `4_Interaction/`，负责“遥控器/键鼠/开关 → 机构目标值”，向下调用战车层。
6. 全局对象和回调注册 → `5_Task/tsk_config_and_callback.cpp`。
7. 新加的 `.cpp` 放在 `User_File` 下会被 CMake 的 `GLOB_RECURSE` 自动收进来，不用改 `CMakeLists.txt`；新增 `.c` 放在 `Core/Src` 也会自动收进来。`CMakeLists.txt` 里已经加了 `CONFIGURE_DEPENDS`，构建时会自动重新扫描；如果 CLion 还是没识别到新文件，点一下 `Tools` → `CMake` → `Reload CMake Project`（或右键 `CMakeLists.txt` → `Reload CMake Project`）。
