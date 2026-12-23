#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"


int main(void) {
    // 1. 开启GPIOC外设的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE); // 开启GPIOC的时钟

    // 2. 配置引脚工作模式(PC13是典型的开漏接法，设置为OD)
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_13;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOC, &GPIO_InitStruct);
    // 3. 控制引脚输出电平
    GPIO_SetBits(GPIOC, GPIO_Pin_13); // 引脚输出高阻抗，灯灭

    while (1) {
        // 实现闪烁功能
        GPIO_ResetBits(GPIOC, GPIO_Pin_13); // 引脚输出低电平，灯亮
        Delay_Ms(500);
        GPIO_SetBits(GPIOC, GPIO_Pin_13); // 引脚输出高阻抗，灯灭
        Delay_Ms(500);
    }
}
