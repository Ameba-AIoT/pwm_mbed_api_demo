* [English Version](./README.md)

### RTL8721Dx PWM 示例 — mbed（FreeRTOS）

🔹 本示例展示如何在 **RTL8721Dx 系列 SoC** 上，基于 mbed 风格 API 和 FreeRTOS，使用 PWM 定时器驱动 RGB LED 灯的亮度渐变效果。

- 📎 开发板购买链接：  
  - [🛒 Taobao](https://item.taobao.com/item.htm?id=904981157046)  
  - [📦 Amazon](https://www.amazon.com/-/zh/dp/B0FB33DT2C/)  
- 📄 [芯片与模组详情](https://aiot.realmcu.com/cn/module/index.html)  
- 📚 [PWM 文档（Timer 外设）](https://aiot.realmcu.com/zh/latest/rtos/peripherals/timer/index.html)
- [Ameba SoC PWM 学习视频](https://aiot.realmcu.com/zh/center/videos/detail/29?theme_id=3)
---

### 功能说明

✅ 初始化与 EVB 上 RGB LED 对应的 GPIO 引脚：  
```c
// 定义三个 GPIO，对应 EVB 上 RGB 三色 LED
#define PWM_RGB_CHANNEL 3
#define PWM1_G _PA_14   // 绿色
#define PWM2_R _PA_15   // 红色
#define PWM3_B _PA_16   // 蓝色
```

✅ 初始化 PWM 定时器后，RGB 三色依次进行亮度渐变：  
- 每个颜色 LED 以不同占空比变化，实现：  
  **最暗 → 逐步变亮 → 最亮 → 再逐步变暗**  
- 依次切换 G / R / B 三个通道进行演示。

---

### 硬件环境搭建

1️⃣ **所需组件**  

- 3 个 LED（可选）  
  ⚠️ 开发板上已集成 RGB LED，通常可以直接观察板载 LED 的闪烁效果，如需更直观展示，可外接 3 颗 LED

2️⃣ **连线说明（如使用外接 LED）**  

- 将 LED 分别连接到开发板对应引脚与 GND：  
  - `LED1_PIN (_PA_14)` —— 绿色通道  
  - `LED2_PIN (_PA_15)` —— 红色通道  
  - `LED3_PIN (_PA_16)` —— 蓝色通道  
  - 另一端分别接到电阻后再接 `GND`（推荐串联限流电阻以保护 LED 和 IO 口）

> 若仅体验功能，可直接使用开发板板载 RGB LED，无需外接元件。

---

### 快速开始

1️⃣ **初始化 SDK 环境**

- 配置 `env.sh`（或 Windows 下的 `env.bat`）路径：

  ```bash
  source {sdk}/env.sh
  ```

- 将 `{sdk}` 替换为 [ameba-rtos SDK](https://github.com/Ameba-AIoT/ameba-rtos) 根目录的**绝对路径**。

⚡ **注意**：本示例仅支持 SDK 版本 **≥ v1.2**。

---

2️⃣ **编译示例工程**

```bash
source env.sh
ameba.py build
```

---

3️⃣ **烧录固件到 Flash**

标准烧录方式（使用当前工程目录下生成的 bin 文件）：

```bash
ameba.py flash --p COMx \
  --image boot.bin 0x08000000 0x8014000 \
  --image app.bin 0x08014000 0x8200000
```

⚠️ 若直接使用项目目录中已提供的**预编译 bin 文件**，可使用如下命令（注意相对路径）：

```bash
ameba.py flash --p COMx \
  --image ../boot.bin 0x08000000 0x8014000 \
  --image ../app.bin 0x08014000 0x8200000
```

> ⚠️ **bin 文件命名说明**：bin 文件名称取决于所使用的 SDK 版本。
> 最新 SDK 编译产物为 `boot.bin` + `app.bin`；
> 旧版 SDK 编译产物为 `km4_boot_all.bin` + `km0_km4_app.bin`。
> 请根据实际编译输出修改上方命令中的文件名。

请将 `COMx` 替换为实际串口号（如 `COM5`）。

---

4️⃣ **打开串口监视器**

使用以下命令查看运行日志：

```bash
ameba.py monitor --port COMx --b 1500000
```

同样将 `COMx` 替换为实际端口号。

---

5️⃣ **观察 RGB LED 效果**

- 按下 EVB 上的 **RST**（复位）按钮。  
- 观察板载或外接的 RGB LED：  
  - 绿色 LED 从暗到亮再到暗  
  - 之后红色 LED 重复同样的渐变过程  
  - 然后蓝色 LED 依次进行  
- 对应串口日志中可看到各 PWM 通道占空比（`pwms`）的变化。

---

### 日志示例

```text
[MONITOR] 2026-04-02 18:22:30.829 ROM:[V1.1]
[MONITOR] 2026-04-02 18:22:30.829 FLASH RATE:1, Pinmux:1
[MONITOR] 2026-04-02 18:22:30.829 IMG1(OTA1) VALID, ret: 0
[MONITOR] 2026-04-02 18:22:30.829 IMG1 ENTRY[f800779:0]
[MONITOR] 2026-04-02 18:22:30.829 [BOOT-I] KM4 BOOT REASON 0: Initial Power on
[MONITOR] 2026-04-02 18:22:30.829 [BOOT-I] KM4 CPU CLK: 240000000 Hz
[MONITOR] 2026-04-02 18:22:30.829 [BOOT-I] KM0 CPU CLK: 96000000 Hz
[MONITOR] 2026-04-02 18:22:30.829 [BOOT-I] PSRAM Ctrl CLK: 240000000 Hz
[MONITOR] 2026-04-02 18:22:30.839 [BOOT-I] IMG1 ENTER MSP:[30009FDC]
[MONITOR] 2026-04-02 18:22:30.839 [BOOT-I] Build Time: Apr  1 2026 18:25:00
[MONITOR] 2026-04-02 18:22:30.839 [BOOT-I] IMG1 SECURE STATE: 1
[MONITOR] 2026-04-02 18:22:30.839 [FLASH-I] FLASH CLK: 80000000 Hz
[MONITOR] 2026-04-02 18:22:30.839 [FLASH-I] Flash ID: 85-20-16 (Capacity: 32M-bit)
[MONITOR] 2026-04-02 18:22:30.839 [FLASH-I] Flash Read 4IO
[MONITOR] 2026-04-02 18:22:30.839 [FLASH-I] FLASH HandShake[0x2 OK]
[MONITOR] 2026-04-02 18:22:30.849 [BOOT-I] KM0 XIP IMG[0c000000:8400]
[MONITOR] 2026-04-02 18:22:30.849 [BOOT-I] KM0 SRAM[20068000:860]
[MONITOR] 2026-04-02 18:22:30.849 [BOOT-I] KM0 PSRAM[0c008c60:20]
[MONITOR] 2026-04-02 18:22:30.849 [BOOT-I] KM0 ENTRY[20004d00:60]
[MONITOR] 2026-04-02 18:22:30.849 [BOOT-I] KM4 XIP IMG[0e000000:18740]
[MONITOR] 2026-04-02 18:22:30.849 [BOOT-I] KM4 SRAM[2000b000:4a0]
[MONITOR] 2026-04-02 18:22:30.849 [BOOT-I] KM4 PSRAM[0e018be0:20]
[MONITOR] 2026-04-02 18:22:30.849 [BOOT-I] KM4 ENTRY[20004d80:40]
[MONITOR] 2026-04-02 18:22:30.849 [BOOT-I] IMG2 BOOT from OTA 1, Version: 1.1
[MONITOR] 2026-04-02 18:22:30.849 [BOOT-I] Image2Entry @ 0xe007825 ...
[MONITOR] 2026-04-02 18:22:30.849 [APP-I] [KM4 APP LOCKS-I]START
[MONITOR] 2026-04-02 18:22:30.849  KM0 ini[APP-I] t_retargVTOR: 30et_locks007000, VTOR_NS:
[MONITOR] 2026-04-02 18:22:30.849 30007000
[MONITOR] 2026-04-02 18:22:30.849 [APP-I] VTOR: 30007000, VTOR_NS:30007000
[MONITOR] 2026-04-02 18:22:30.849 [APP-I] IMG2 SECURE STA[MAIN-I]TE: 1
[MONITOR] 2026-04-02 18:22:30.849  IWDG refresh on!
[MONITOR] 2026-04-02 18:22:30.849 [MAIN-I] KM0 OS START
[MONITOR] 2026-04-02 18:22:30.849 [CLK-I] [CAL4M]: delta:2 target:320 PPM: 6250 PPM_Limit:30000
[MONITOR] 2026-04-02 18:22:30.859 [CLK-I] [CAL131K]: delta:12 target:2441 PPM: 4916 PPM_Limit:30000
[MONITOR] 2026-04-02 18:22:30.859 [LOCKS-I] KM4 init_retarget_locks
[MONITOR] 2026-04-02 18:22:30.859 [APP-I] BOR arises when supply voltage decreases under 2.57V and recovers above 2.7V.
[MONITOR] 2026-04-02 18:22:30.859 [MAIN-I] KM4 MAIN
[MONITOR] 2026-04-02 18:22:30.859 [VER-I] AMEBA-RTOS SDK VERSION: 1.2.0
[MONITOR] 2026-04-02 18:22:30.859 [MAIN-I] File System Init Success
[MONITOR] 2026-04-02 18:22:30.869 [TAG-I] pwm_mbed_RGB_demo start!
[MONITOR] 2026-04-02 18:22:30.869 [MAIN-I] KM4 START SCHEDULER
[MONITOR] 2026-04-02 18:22:30.869 pwm_chan_0 pwms = 0.0000
[MONITOR] 2026-04-02 18:22:31.071 pwm_chan_0 pwms = 0.0156
[MONITOR] 2026-04-02 18:22:31.273 pwm_chan_0 pwms = 0.0312
[MONITOR] 2026-04-02 18:22:31.465 pwm_chan_0 pwms = 0.0625
[MONITOR] 2026-04-02 18:22:31.666 pwm_chan_0 pwms = 0.1250
[MONITOR] 2026-04-02 18:22:31.868 pwm_chan_0 pwms = 0.2500
[MONITOR] 2026-04-02 18:22:32.069 pwm_chan_0 pwms = 0.5000
[MONITOR] 2026-04-02 18:22:32.270 pwm_chan_0 pwms = 1.0000
[MONITOR] 2026-04-02 18:22:32.975 pwm_chan_0 pwms = 1.0000
[MONITOR] 2026-04-02 18:22:33.176 pwm_chan_0 pwms = 0.5000
[MONITOR] 2026-04-02 18:22:33.378 pwm_chan_0 pwms = 0.2500
[MONITOR] 2026-04-02 18:22:33.579 pwm_chan_0 pwms = 0.1250
[MONITOR] 2026-04-02 18:22:33.780 pwm_chan_0 pwms = 0.0625
[MONITOR] 2026-04-02 18:22:33.982 pwm_chan_0 pwms = 0.0312
[MONITOR] 2026-04-02 18:22:34.173 pwm_chan_0 pwms = 0.0156
[MONITOR] 2026-04-02 18:22:34.375 pwm_chan_0 pwms = 0.0000
[MONITOR] 2026-04-02 18:22:34.576 pwm_chan_1 pwms = 0.0000
[MONITOR] 2026-04-02 18:22:34.777 pwm_chan_1 pwms = 0.0156
[MONITOR] 2026-04-02 18:22:34.979 pwm_chan_1 pwms = 0.0312
[MONITOR] 2026-04-02 18:22:35.180 pwm_chan_1 pwms = 0.0625
[MONITOR] 2026-04-02 18:22:35.381 pwm_chan_1 pwms = 0.1250
[MONITOR] 2026-04-02 18:22:35.582 pwm_chan_1 pwms = 0.2500
[MONITOR] 2026-04-02 18:22:35.784 pwm_chan_1 pwms = 0.5000
[MONITOR] 2026-04-02 18:22:35.985 pwm_chan_1 pwms = 1.0000
[MONITOR] 2026-04-02 18:22:36.690 pwm_chan_1 pwms = 1.0000
[MONITOR] 2026-04-02 18:22:36.891 pwm_chan_1 pwms = 0.5000
[MONITOR] 2026-04-02 18:22:37.082 pwm_chan_1 pwms = 0.2500
[MONITOR] 2026-04-02 18:22:37.284 pwm_chan_1 pwms = 0.1250
[MONITOR] 2026-04-02 18:22:37.485 pwm_chan_1 pwms = 0.0625
[MONITOR] 2026-04-02 18:22:37.686 pwm_chan_1 pwms = 0.0312
[MONITOR] 2026-04-02 18:22:37.888 pwm_chan_1 pwms = 0.0156
[MONITOR] 2026-04-02 18:22:38.089 pwm_chan_1 pwms = 0.0000
[MONITOR] 2026-04-02 18:22:38.290 pwm_chan_2 pwms = 0.0000
[MONITOR] 2026-04-02 18:22:38.492 pwm_chan_2 pwms = 0.0156
[MONITOR] 2026-04-02 18:22:38.693 pwm_chan_2 pwms = 0.0312
[MONITOR] 2026-04-02 18:22:38.894 pwm_chan_2 pwms = 0.0625
[MONITOR] 2026-04-02 18:22:39.096 pwm_chan_2 pwms = 0.1250
[MONITOR] 2026-04-02 18:22:39.297 pwm_chan_2 pwms = 0.2500
[MONITOR] 2026-04-02 18:22:39.498 pwm_chan_2 pwms = 0.5000
[MONITOR] 2026-04-02 18:22:39.700 pwm_chan_2 pwms = 1.0000
[MONITOR] 2026-04-02 18:22:40.395 pwm_chan_2 pwms = 1.0000
[MONITOR] 2026-04-02 18:22:40.596 pwm_chan_2 pwms = 0.5000
[MONITOR] 2026-04-02 18:22:40.798 pwm_chan_2 pwms = 0.2500
[MONITOR] 2026-04-02 18:22:40.999 pwm_chan_2 pwms = 0.1250
[MONITOR] 2026-04-02 18:22:41.200 pwm_chan_2 pwms = 0.0625
[MONITOR] 2026-04-02 18:22:41.402 pwm_chan_2 pwms = 0.0312
[MONITOR] 2026-04-02 18:22:41.603 pwm_chan_2 pwms = 0.0156
[MONITOR] 2026-04-02 18:22:41.805 pwm_chan_2 pwms = 0.0000
[MONITOR] 2026-04-02 18:22:43.335 pwm_chan_0 pwms = 0.0000
[MONITOR] 2026-04-02 18:22:43.536 pwm_chan_0 pwms = 0.0156
[MONITOR] 2026-04-02 18:22:43.737 pwm_chan_0 pwms = 0.0312
[MONITOR] 2026-04-02 18:22:43.938 pwm_chan_0 pwms = 0.0625
[MONITOR] 2026-04-02 18:22:44.140 pwm_chan_0 pwms = 0.1250
[MONITOR] 2026-04-02 18:22:44.341 pwm_chan_0 pwms = 0.2500
[MONITOR] 2026-04-02 18:22:44.542 pwm_chan_0 pwms = 0.5000
[MONITOR] 2026-04-02 18:22:44.738 pwm_chan_0 pwms = 1.0000
...
```
