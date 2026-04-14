#ifndef _PWM_MBED_DEMO_H_
#define _PWM_MBED_DEMO_H_
#include "platform_autoconf.h"
#include "device.h"
#include "os_wrapper.h"
#include <stdio.h>
#include "pwmout_api.h"

//定义三个gpio对应的evb pin idex PWM_RGB_CHANNEL=3
#define PWM1_G _PA_14
#define PWM2_R _PA_15
#define PWM3_B _PA_16


//对应evb 3个gpio
#define PWM_RGB_CHANNEL    3
#define PWM_STEP_CNT		8
#define PWM_PERIOD  20000
#define USE_FLOAT   1
#define HIGH_FREQUENCY 0

void pwm_mbed_RGB_demo(void);

#endif