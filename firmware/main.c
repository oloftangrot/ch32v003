#include "ch32v00x.h"
#include <stdint.h>
#include <stddef.h>
extern size_t modbus_frame(const uint8_t *,size_t,uint8_t *);
extern uint16_t input[16];
static void uart_init(void) {
 GPIO_InitTypeDef g={0}; USART_InitTypeDef u={0};
 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD|RCC_APB2Periph_USART1,ENABLE);
 g.GPIO_Pin=GPIO_Pin_5;g.GPIO_Speed=GPIO_Speed_30MHz;g.GPIO_Mode=GPIO_Mode_AF_PP;GPIO_Init(GPIOD,&g);
 g.GPIO_Pin=GPIO_Pin_6;g.GPIO_Mode=GPIO_Mode_IN_FLOATING;GPIO_Init(GPIOD,&g);
 u.USART_BaudRate=115200;u.USART_WordLength=USART_WordLength_8b;u.USART_StopBits=USART_StopBits_1;u.USART_Parity=USART_Parity_No;u.USART_HardwareFlowControl=USART_HardwareFlowControl_None;u.USART_Mode=USART_Mode_Rx|USART_Mode_Tx;USART_Init(USART1,&u);USART_Cmd(USART1,ENABLE);
}
/* TIM2 free running at 1 MHz; unsigned subtraction handles wrap. */
static void timer_init(void){TIM_TimeBaseInitTypeDef t={0};RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);t.TIM_Prescaler=SystemCoreClock/1000000-1;t.TIM_CounterMode=TIM_CounterMode_Up;t.TIM_Period=65535;TIM_TimeBaseInit(TIM2,&t);TIM_Cmd(TIM2,ENABLE);}
int main(void){
 SystemInit();SystemCoreClockUpdate();uart_init();timer_init();
 uint8_t rx[256],tx[256];size_t n=0;uint16_t last=TIM_GetCounter(TIM2);int overflow=0;
 for(;;){
 uint16_t now=TIM_GetCounter(TIM2);
 if((n||overflow)&&(uint16_t)(now-last)>=1750){if(!overflow){input[0]++;size_t m=modbus_frame(rx,n,tx);for(size_t i=0;i<m;i++){while(USART_GetFlagStatus(USART1,USART_FLAG_TXE)==RESET);USART_SendData(USART1,tx[i]);}if(m)while(USART_GetFlagStatus(USART1,USART_FLAG_TC)==RESET);}n=0;overflow=0;}
 if(USART_GetFlagStatus(USART1,USART_FLAG_RXNE)!=RESET){uint8_t b=USART_ReceiveData(USART1);last=TIM_GetCounter(TIM2);if(n<256)rx[n++]=b;else overflow=1;}
 if(USART_GetFlagStatus(USART1,USART_FLAG_ORE)!=RESET){(void)USART_ReceiveData(USART1);overflow=1;last=TIM_GetCounter(TIM2);}
 }
}
