#ifndef __HCSR04_H
#define __HCSR04_H

#include "stm32f10x.h"
#include "Timer.h"
#include "Delay.h"

// 超声波模块数量
#define HCSR04_NUM 4

// 超声波模块1: PA1(Trig), PA0(Echo)
#define TRIG1_PORT        GPIOA
#define TRIG1_PIN         GPIO_Pin_1
#define TRIG1_RCC         RCC_APB2Periph_GPIOA
#define ECHO1_PORT        GPIOA
#define ECHO1_PIN         GPIO_Pin_0
#define ECHO1_RCC         RCC_APB2Periph_GPIOA

// 超声波模块2: PA5(Trig), PA4(Echo)
#define TRIG2_PORT        GPIOA
#define TRIG2_PIN         GPIO_Pin_5
#define TRIG2_RCC         RCC_APB2Periph_GPIOA
#define ECHO2_PORT        GPIOA
#define ECHO2_PIN         GPIO_Pin_4
#define ECHO2_RCC         RCC_APB2Periph_GPIOA

// 超声波模块3: PA9(Trig), PA8(Echo)
#define TRIG3_PORT        GPIOA
#define TRIG3_PIN         GPIO_Pin_9
#define TRIG3_RCC         RCC_APB2Periph_GPIOA
#define ECHO3_PORT        GPIOA
#define ECHO3_PIN         GPIO_Pin_8
#define ECHO3_RCC         RCC_APB2Periph_GPIOA

// 超声波模块4: PB7(Trig), PB6(Echo)
#define TRIG4_PORT        GPIOB
#define TRIG4_PIN         GPIO_Pin_7
#define TRIG4_RCC         RCC_APB2Periph_GPIOB
#define ECHO4_PORT        GPIOB
#define ECHO4_PIN         GPIO_Pin_6
#define ECHO4_RCC         RCC_APB2Periph_GPIOB

// 超声波结构体
typedef struct {
    GPIO_TypeDef* TrigPort;
    uint16_t TrigPin;
    GPIO_TypeDef* EchoPort;
    uint16_t EchoPin;
    uint32_t TimeValue;      // 存储测量时间
    float Distance;          // 存储距离值(cm)
} HCSR04_TypeDef;

// 全局超声波模块数组
extern HCSR04_TypeDef hcsr04[HCSR04_NUM];

// 函数声明
void HCSR04_Init(void);
void HCSR04_Start(uint8_t sensor_num);
float HCSR04_GetDistance(uint8_t sensor_num);
void HCSR04_GetAllDistances(float distances[HCSR04_NUM]);
void HCSR04_TriggerAll(void);

#endif

