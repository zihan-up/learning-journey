#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"


int main(void) {
    // 1. 开启GPIOA外设的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE); 

    // 2. 配置引脚工作模式PA10
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);
    // 3. 控制引脚输出电平
    GPIO_SetBits(GPIOA, GPIO_Pin_10); // 引脚输出高电平，灭

    while (1) {
        
        GPIO_ResetBits(GPIOA, GPIO_Pin_10);
        Delay_Ms(500);
        GPIO_SetBits(GPIOA, GPIO_Pin_10);
        Delay_Ms(500);
    }
}
