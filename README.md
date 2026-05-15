

* [中文说明](./README_CN.md)

### RTL8721Dx PWM Example — mbed (FreeRTOS)

🔹 This example demonstrates how to use the PWM timer of the **RTL8721Dx series SoC** with an mbed-style API on FreeRTOS to drive an RGB LED with a smooth brightness fading effect.

- 📎 Development board purchase links:  
  - [🛒 Taobao](https://item.taobao.com/item.htm?id=904981157046)  
  - [📦 Amazon](https://www.amazon.com/-/zh/dp/B0FB33DT2C/)  
- 📄 [Chip & module information](https://aiot.realmcu.com/cn/module/index.html)  
- 📚 [PWM / Timer documentation](https://aiot.realmcu.com/zh/latest/rtos/peripherals/timer/index.html)
- [Ameba SoC PWM video](https://aiot.realmcu.com/zh/center/videos/detail/29?theme_id=3)

---

### Features

✅ Initialize GPIOs corresponding to the RGB LED on the EVB:

```c
// Define three GPIOs for RGB LED on EVB
#define PWM_RGB_CHANNEL 3
#define PWM1_G _PA_14   // Green
#define PWM2_R _PA_15   // Red
#define PWM3_B _PA_16   // Blue
```

✅ After initializing the PWM timer, each color channel of the LED fades:  
- From **dark → brighter → brightest → back to dark**  
- The sequence is **G → R → B**, each channel demonstrating the same fading pattern with different duty cycles.

---

### Hardware Setup

1️⃣ **Required Components**

- 3 x LEDs (optional)  
  ⚠️ The EVB already has an on-board RGB LED, so you can directly observe the effect without external LEDs. Use external LEDs only if you want a more visible demo.

2️⃣ **Wiring (for external LEDs)**

Connect LEDs to the board pins and GND:

- `LED1_PIN (_PA_14)` — Green channel  
- `LED2_PIN (_PA_15)` — Red channel  
- `LED3_PIN (_PA_16)` — Blue channel  
- The other side of each LED should be connected through a current-limiting resistor to **GND**.

> If you only want to test the function, the on-board RGB LED is sufficient.

---

### Getting Started

1️⃣ **Initialize SDK Environment**

Configure the path to `env.sh` (or `env.bat` on Windows):

```bash
source {sdk}/env.sh
```

Replace `{sdk}` with the **absolute path** to the root directory of the [ameba-rtos SDK](https://github.com/Ameba-AIoT/ameba-rtos).

⚡ **Note**: This example requires SDK version **≥ v1.2**.

---

2️⃣ **Build the Example**

```bash
source env.sh
ameba.py build
```

---

3️⃣ **Flash the Firmware to Flash**

Standard flashing method (using the binaries built in the current project directory):

```bash
ameba.py flash --p COMx \
  --image boot.bin 0x08000000 0x8014000 \
  --image app.bin 0x08014000 0x8200000
```

⚠️ If you want to use the **prebuilt binaries** provided in the project directory (parent folder), run:

```bash
ameba.py flash --p COMx \
  --image ../boot.bin 0x08000000 0x8014000 \
  --image ../app.bin 0x08014000 0x8200000
```

> ⚠️ **Note on binary filenames**: The output filenames depend on your SDK revision.
> The latest SDK generates `boot.bin` + `app.bin`;
> older SDK revisions generate `km4_boot_all.bin` + `km0_km4_app.bin`.
> Replace the filenames in the commands above to match your actual build output.

Replace `COMx` with the actual serial port, e.g. `COM5`.

---

4️⃣ **Open Serial Monitor**

Use the following command to view runtime logs:

```bash
ameba.py monitor --port COMx --b 1500000
```

Replace `COMx` with your actual port.

---

5️⃣ **Observe the RGB LED Behavior**

- Press the **RST** button on the EVB to reset the board.  
- Watch the on-board or external RGB LEDs:  
  - The green LED fades from dark to bright and back to dark,  
  - Then the red LED performs the same sequence,  
  - Followed by the blue LED.  
- At the same time, the serial log shows the duty cycle value (`pwms`) for each PWM channel.

---

### Log Example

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