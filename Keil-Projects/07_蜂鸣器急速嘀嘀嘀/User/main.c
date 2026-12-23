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
	
	// 延时时间初始设定为500ms，后面会慢慢减少
    uint16_t DelayTime = 500; 
    // 每次缩短的时间间隔，设定为10ms
    uint16_t Step = 10;      
    // 最小的延时时间，设定为10ms
    uint16_t MinDelay = 10;

    while (1) {
        // 如果已经达到最小延时时长,那么让蜂鸣器持续发声
        if (DelayTime == MinDelay) {
            GPIO_ResetBits(GPIOA, GPIO_Pin_10);
            continue;
        }
        // 在蜂鸣器工作与关闭之间插入延时，即可实现"滴..滴..滴"的效果
        GPIO_ResetBits(GPIOA, GPIO_Pin_10);
        Delay_Ms(DelayTime);
        GPIO_SetBits(GPIOA, GPIO_Pin_10);
        Delay_Ms(DelayTime);
        // 减少延时时间，让滴滴声更急促
        DelayTime -= Step;
    }
}
