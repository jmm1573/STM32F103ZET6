#include "stm32f10x.h"                  // Device header

void LED_Init()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOG,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitSructure;
	GPIO_InitSructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitSructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitSructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOG, &GPIO_InitSructure);
}

void LED1_ON()
{
	GPIO_ResetBits(GPIOG, GPIO_Pin_6);
}

void LED1_OFF()
{
	GPIO_SetBits(GPIOG, GPIO_Pin_6);
}

void LED1_TURN()
{
	if( GPIO_ReadOutputDataBit(GPIOG, GPIO_Pin_7) == 0)
	{
		GPIO_SetBits(GPIOG, GPIO_Pin_7);
	}else
		GPIO_ResetBits(GPIOG, GPIO_Pin_7);
}
void LED2_ON()
{
	GPIO_ResetBits(GPIOG, GPIO_Pin_7);
}

void LED2_OFF()
{
	GPIO_SetBits(GPIOG, GPIO_Pin_7);
}
