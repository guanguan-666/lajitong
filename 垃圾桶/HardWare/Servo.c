#include "servo.h"

// 舵机初始化：配置四个引脚为TIM3的四个通道输出PWM
void Servo_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;
    TIM_OCInitTypeDef TIM_OCInitStruct;

    // 1. 开启时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE); // 使能GPIOA和GPIOB时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);  // 使能TIM3时钟

    // 2. 配置PA6、PA7、PB0、PB1为复用推挽输出
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;     // 复用推挽输出
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;   // 输出速率50MHz
    
    // 配置PA6 (TIM3_CH1)
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
    GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    // 配置PA7 (TIM3_CH2)
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7;
    GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    // 配置PB0 (TIM3_CH3) - 注意PB0可能有重映射需求
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;
    GPIO_Init(GPIOB, &GPIO_InitStruct);
    
    // 配置PB1 (TIM3_CH4)
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;
    GPIO_Init(GPIOB, &GPIO_InitStruct);
    
    // 注意：如果PB0/PB1需要重映射功能，可能需要启用部分重映射
    // 取消注释以下代码如果需要重映射（根据具体芯片手册）
    // GPIO_PinRemapConfig(GPIO_PartialRemap_TIM3, ENABLE);

    // 3. 配置TIM3时基参数（生成50Hz PWM波）
    // 系统时钟72MHz，TIM3在APB1总线上（最大72MHz）
    TIM_TimeBaseStruct.TIM_Period = 20000 - 1;      // ARR = 19999（周期20ms）
    TIM_TimeBaseStruct.TIM_Prescaler = 72 - 1;      // PSC = 71（72MHz/72=1MHz）
    TIM_TimeBaseStruct.TIM_ClockDivision = TIM_CKD_DIV1; // 时钟不分频
    TIM_TimeBaseStruct.TIM_CounterMode = TIM_CounterMode_Up; // 向上计数
    TIM_TimeBaseStruct.TIM_RepetitionCounter = 0;   // 重复计数器
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStruct);

    // 4. 配置TIM3所有4个通道为PWM模式1
    TIM_OCStructInit(&TIM_OCInitStruct);             // 初始化默认参数
    TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;   // PWM模式1
    TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable; // 使能通道输出
    TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High; // 输出高电平有效
    TIM_OCInitStruct.TIM_Pulse = SERVO_90_DEG;       // 初始角度：90°

    // 通道1 - PA6
    TIM_OC1Init(TIM3, &TIM_OCInitStruct);
    TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);
    
    // 通道2 - PA7
    TIM_OC2Init(TIM3, &TIM_OCInitStruct);
    TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);
    
    // 通道3 - PB0
    TIM_OC3Init(TIM3, &TIM_OCInitStruct);
    TIM_OC3PreloadConfig(TIM3, TIM_OCPreload_Enable);
    
    // 通道4 - PB1
    TIM_OC4Init(TIM3, &TIM_OCInitStruct);
    TIM_OC4PreloadConfig(TIM3, TIM_OCPreload_Enable);

    // 5. 使能ARR预加载
    TIM_ARRPreloadConfig(TIM3, ENABLE);

    // 6. 启动TIM3定时器
    TIM_Cmd(TIM3, ENABLE);
}

// 设置舵机CCR值
void Servo_SetCCR(uint8_t servo_num, uint16_t ccr)
{
    // 限制CCR范围，防止舵机机械损坏
    if (ccr < SERVO_MIN_CCR) ccr = SERVO_MIN_CCR;
    if (ccr > SERVO_MAX_CCR) ccr = SERVO_MAX_CCR;
    
    switch(servo_num)
    {
        case 1: // 舵机1 - PA6
            TIM_SetCompare1(TIM3, ccr);
            break;
        case 2: // 舵机2 - PA7
            TIM_SetCompare2(TIM3, ccr);
            break;
        case 3: // 舵机3 - PB0
            TIM_SetCompare3(TIM3, ccr);
            break;
        case 4: // 舵机4 - PB1
            TIM_SetCompare4(TIM3, ccr);
            break;
        default:
            // 无效的舵机编号
            break;
    }
}

// 舵机角度控制（0°~180°）
void Servo_SetAngle(uint8_t servo_num, uint8_t angle)
{
    uint16_t ccr;
    
    // 限制角度范围
    if (angle > 180) angle = 180;
    
    // 角度→CCR线性映射
    ccr = SERVO_MIN_CCR + (angle * (SERVO_MAX_CCR - SERVO_MIN_CCR)) / 180;
    
    // 设置对应舵机
    Servo_SetCCR(servo_num, ccr);
}

// 批量设置多个舵机角度
void Servo_SetMultipleAngles(uint8_t angles[4])
{
    for(uint8_t i = 0; i < 4; i++)
    {
        Servo_SetAngle(i + 1, angles[i]);
    }
}
