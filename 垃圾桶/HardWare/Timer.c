#include "stm32f10x.h"
#include "Timer.h"

// 定时器初始化（用于测量Echo高电平时间）
void Timer_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    
    // 开启TIM2时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    
    // 配置TIM2
    // 系统时钟72MHz，预分频72-1，计数频率=1MHz（1us计数一次）
    TIM_TimeBaseStructure.TIM_Period = 0xFFFF;        // 最大计数值65535
    TIM_TimeBaseStructure.TIM_Prescaler = 72 - 1;     // 预分频72，计数频率=1MHz
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;      // 时钟分频
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up; // 向上计数
    TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;  // 重复计数器（高级定时器用）
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
    
    // 清除定时器标志
    TIM_ClearFlag(TIM2, TIM_FLAG_Update);
    
    // 先不使能定时器，等待测量时再开启
    TIM_Cmd(TIM2, DISABLE);
}

// 启动计时器
void Timer_Start(void)
{
    TIM_SetCounter(TIM2, 0);  // 计数器清零
    TIM_Cmd(TIM2, ENABLE);    // 使能定时器
}

// 停止计时器
void Timer_Stop(void)
{
    TIM_Cmd(TIM2, DISABLE);   // 禁用定时器
}

// 获取计时器值（单位：us）
uint32_t Timer_GetValue(void)
{
    return TIM_GetCounter(TIM2);
}

