#include "stm32f10x.h"                  // Device header
 
 
void LED_Config(void)
 {
	 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	 
	 GPIO_InitTypeDef GPIO_InitStructure;
	 GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	 GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
	 GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	 
	 GPIO_Init(GPIOA,&GPIO_InitStructure);
	 
 }

void LED_ON(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_7);
}

void LED_OFF(void)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_7);
}
void JDQ_ON(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_7);
}

void JDQ_OFF(void)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_7);
}
void BEEP_ON(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_7);
}

void BEEP_OFF(void)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_7);
}


void LED_Turn(void)
{
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_7)==0)
	{
		GPIO_SetBits(GPIOA,GPIO_Pin_7);
	}
	else
	{
		GPIO_ResetBits(GPIOA,GPIO_Pin_7);
	}
}

