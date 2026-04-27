#ifndef __SERVO_H
#define __SERVO_H

#include "stm32f10x.h"

// 舵机1 - PA6 (TIM3_CH1)
#define SERVO1_GPIO_PORT    GPIOA
#define SERVO1_GPIO_PIN     GPIO_Pin_6
#define SERVO1_GPIO_CLK     RCC_APB2Periph_GPIOA
#define SERVO1_TIM          TIM3
#define SERVO1_TIM_CH       TIM_Channel_1
#define SERVO1_TIM_CLK      RCC_APB1Periph_TIM3

// 舵机2 - PA7 (TIM3_CH2)
#define SERVO2_GPIO_PORT    GPIOA
#define SERVO2_GPIO_PIN     GPIO_Pin_7
#define SERVO2_GPIO_CLK     RCC_APB2Periph_GPIOA
#define SERVO2_TIM          TIM3
#define SERVO2_TIM_CH       TIM_Channel_2
#define SERVO2_TIM_CLK      RCC_APB1Periph_TIM3

// 舵机3 - PB0 (TIM3_CH3)
#define SERVO3_GPIO_PORT    GPIOB
#define SERVO3_GPIO_PIN     GPIO_Pin_0
#define SERVO3_GPIO_CLK     RCC_APB2Periph_GPIOB
#define SERVO3_TIM          TIM3
#define SERVO3_TIM_CH       TIM_Channel_3
#define SERVO3_TIM_CLK      RCC_APB1Periph_TIM3

// 舵机4 - PB1 (TIM3_CH4)
#define SERVO4_GPIO_PORT    GPIOB
#define SERVO4_GPIO_PIN     GPIO_Pin_1
#define SERVO4_GPIO_CLK     RCC_APB2Periph_GPIOB
#define SERVO4_TIM          TIM3
#define SERVO4_TIM_CH       TIM_Channel_4
#define SERVO4_TIM_CLK      RCC_APB1Periph_TIM3

// 舵机控制参数（50Hz PWM，周期20ms）
#define SERVO_MIN_CCR       500   // 0.5ms 对应0度
#define SERVO_90_DEG        1500  // 1.5ms 对应90度
#define SERVO_MAX_CCR       2500  // 2.5ms 对应180度

// 函数声明
void Servo_Init(void);
void Servo_SetAngle(uint8_t servo_num, uint8_t angle);
void Servo_SetCCR(uint8_t servo_num, uint16_t ccr);

#endif

