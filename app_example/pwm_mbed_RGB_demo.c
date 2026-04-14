#include "pwm_mbed_RGB_demo.h"

extern void RtlMsleepOS(u32 ms);
extern u8 prescaler;

#if USE_FLOAT
	float pwms[PWM_STEP_CNT] = {1.0, 1.0/2, 1.0/4, 1.0/8, 1.0/16, 1.0/32, 1.0/64, 0.0};     
#else   
    int pwms[PWM_STEP_CNT] = {PWM_PERIOD, PWM_PERIOD / 2, PWM_PERIOD / 4, PWM_PERIOD / 8 , PWM_PERIOD / 16, PWM_PERIOD / 32, PWM_PERIOD / 64, 0};    
#endif

void pwm_delay(void)
{
	int i;
	for (i = 0; i < 10000000; i++) {
		asm(" nop");
	}
}

/*  @brief struct pwmout_s
struct pwmout_s {
	uint8_t pwm_idx;
	uint32_t period;//in us
	float pulse;//in us
};
 */
void pwm_mbed_RGB_demo()
{
	pwmout_t pwm_RGB[PWM_RGB_CHANNEL];
	PinName  pwm_RGB_pin[PWM_RGB_CHANNEL] =  {PWM1_G, PWM2_R, PWM3_B};
	int pwm_chan = 0;
	int i = 0;
	int j = 0;
	for (pwm_chan = 0; pwm_chan < PWM_RGB_CHANNEL; pwm_chan++)
	{
		pwm_RGB[pwm_chan].pwm_idx = pwm_chan;
		pwm_RGB[pwm_chan].period = 0;
		/**
		 * @brief  Set the period of the specified channel in microseconds.
		 * @param  obj: PWM object defined in application software.
		 * @param  us: The period value to be set in microseconds(us).
		 * @retval none
		 */
		pwmout_period_us(&pwm_RGB[pwm_chan], PWM_PERIOD);//20ms
	}
	while (1) 
	{
		#if USE_FLOAT
			for (j = 0; j < PWM_RGB_CHANNEL; j++)
			{
				for(i = PWM_STEP_CNT - 1; i >= 0; i--)
				{
					pwmout_write(&pwm_RGB[j], pwms[i]);	//write duty-cycle[0,1]
					printf("pwm_chan_%d pwms = %.4f\r\n",j, (float)pwms[i]);
					pwmout_init(&pwm_RGB[j], pwm_RGB_pin[j]);
					DelayMs(100);
				}
				DelayMs(250);
				for (i = 0; i < PWM_STEP_CNT; i++)
				{
					pwmout_write(&pwm_RGB[j], pwms[i]);			
					printf("pwm_chan_%d pwms = %.4f\r\n",j, (float)pwms[i]);
					pwmout_init(&pwm_RGB[j], pwm_RGB_pin[j]);
					DelayMs(100);
				}		
			}
		#else
			for (j = 0; j < PWM_RGB_CHANNEL; j++)
			{
				for(i = PWM_STEP_CNT - 1; i >= 0; i--)
				{
					pwmout_pulsewidth_us(&pwm_RGB[j], pwms[i]);
					printf("pwm_chan_%d pwms = %lu\r\n",j, (uint32_t)pwms[i]);
					pwmout_init(&pwm_RGB[j], pwm_RGB_pin[j]);
					DelayMs(100);
				}
				DelayMs(250);
				for (i = 0; i < PWM_STEP_CNT; i++)
				{
					pwmout_pulsewidth_us(&pwm_RGB[j], pwms[i]);				
					printf("pwm_chan_%d pwms = %lu\r\n",j, (uint32_t)pwms[i]);
					pwmout_init(&pwm_RGB[j], pwm_RGB_pin[j]);
					DelayMs(100);
				}
				
				//DelayMs(1);	
			}
#endif
		DelayMs(500);
#if !HIGH_FREQUENCY
		pwm_delay();
#endif
	}
	
	rtos_task_delete(NULL);
}
