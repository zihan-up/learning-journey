#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"


int main(void) {
    // 1. 开启GPIOB外设的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE); // 开启GPIOB的时钟

    // 2. 配置引脚工作模式(PB11设置为PP)
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOB, &GPIO_InitStruct);
    // 3. 控制引脚输出电平
    GPIO_ResetBits(GPIOB, GPIO_Pin_11); // 引脚输出低电平，灯灭

    while (1) {
        // 实现闪烁功能
		GPIO_SetBits(GPIOB, GPIO_Pin_11);
        Delay_Ms(500);
		GPIO_ResetBits(GPIOB, GPIO_Pin_11); 
        Delay_Ms(500);
    }
}
