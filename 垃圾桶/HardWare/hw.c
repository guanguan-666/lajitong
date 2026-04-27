#include "stm32f10x.h"                  // Device header
 
 
void hw_Config(void)
 {
	 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	 
	 GPIO_InitTypeDef GPIO_InitStructure;
	 GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; 
	 GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15;
	 GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	 
	 GPIO_Init(GPIOB,&GPIO_InitStructure);
	 
 }

uint8_t hw1(void)
{
    // 如果PA7为低电平，返回1（表示有信号/触发）
    if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0)
    {
        return 1;  // 有信号
    }
    else
    {
        return 0;  // 无信号
    }
}
uint8_t hw2(void)
{
    // 如果PA7为低电平，返回1（表示有信号/触发）
    if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0)
    {
        return 1;  // 有信号
    }
    else
    {
        return 0;  // 无信号
    }
}
uint8_t hw3(void)
{
    // 如果PA7为低电平，返回1（表示有信号/触发）
    if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0)
    {
        return 1;  // 有信号
    }
    else
    {
        return 0;  // 无信号
    }
}
uint8_t hw4(void)
{
    // 如果PA7为低电平，返回1（表示有信号/触发）
    if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0)
    {
        return 1;  // 有信号
    }
    else
    {
        return 0;  // 无信号
    }
}

