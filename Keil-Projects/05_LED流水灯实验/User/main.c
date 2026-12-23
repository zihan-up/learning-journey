#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"


int main(void) {
    // 1. 开启GPIOB、A外设的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE); 

    // 2. 配置引脚工作模式
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);
	
    // 3. 控制引脚输出电平
	GPIO_ResetBits(GPIOA, GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2);

    while (1) {
        // 实现闪烁功能
		GPIO_Write(GPIOA, 0x0001);
        Delay_Ms(500);
		GPIO_Write(GPIOA, 0x0002);
        Delay_Ms(500);
		GPIO_Write(GPIOA, 0x0004);
		Delay_Ms(500);
    }
}
