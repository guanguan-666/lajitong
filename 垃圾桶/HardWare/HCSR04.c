#include "HCSR04.h"

// 定义四个超声波模块结构体数组
HCSR04_TypeDef hcsr04[HCSR04_NUM];

// 超声波模块初始化
void HCSR04_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    
    // 开启所有GPIO时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);
    
    // 初始化结构体数组
    // 超声波1: PA1(Trig), PA0(Echo)
    hcsr04[0].TrigPort = TRIG1_PORT;
    hcsr04[0].TrigPin = TRIG1_PIN;
    hcsr04[0].EchoPort = ECHO1_PORT;
    hcsr04[0].EchoPin = ECHO1_PIN;
    hcsr04[0].TimeValue = 0;
    hcsr04[0].Distance = 0.0f;
    
    // 超声波2: PA5(Trig), PA4(Echo)
    hcsr04[1].TrigPort = TRIG2_PORT;
    hcsr04[1].TrigPin = TRIG2_PIN;
    hcsr04[1].EchoPort = ECHO2_PORT;
    hcsr04[1].EchoPin = ECHO2_PIN;
    hcsr04[1].TimeValue = 0;
    hcsr04[1].Distance = 0.0f;
    
    // 超声波3: PA9(Trig), PA8(Echo)
    hcsr04[2].TrigPort = TRIG3_PORT;
    hcsr04[2].TrigPin = TRIG3_PIN;
    hcsr04[2].EchoPort = ECHO3_PORT;
    hcsr04[2].EchoPin = ECHO3_PIN;
    hcsr04[2].TimeValue = 0;
    hcsr04[2].Distance = 0.0f;
    
    // 超声波4: PB7(Trig), PB6(Echo)
    hcsr04[3].TrigPort = TRIG4_PORT;
    hcsr04[3].TrigPin = TRIG4_PIN;
    hcsr04[3].EchoPort = ECHO4_PORT;
    hcsr04[3].EchoPin = ECHO4_PIN;
    hcsr04[3].TimeValue = 0;
    hcsr04[3].Distance = 0.0f;
    
    // 配置所有Trig引脚为推挽输出
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    
    // Trig1 - PA1
    GPIO_InitStruct.GPIO_Pin = TRIG1_PIN;
    GPIO_Init(TRIG1_PORT, &GPIO_InitStruct);
    GPIO_ResetBits(TRIG1_PORT, TRIG1_PIN);
    
    // Trig2 - PA5
    GPIO_InitStruct.GPIO_Pin = TRIG2_PIN;
    GPIO_Init(TRIG2_PORT, &GPIO_InitStruct);
    GPIO_ResetBits(TRIG2_PORT, TRIG2_PIN);
    
    // Trig3 - PA9
    GPIO_InitStruct.GPIO_Pin = TRIG3_PIN;
    GPIO_Init(TRIG3_PORT, &GPIO_InitStruct);
    GPIO_ResetBits(TRIG3_PORT, TRIG3_PIN);
    
    // Trig4 - PB7
    GPIO_InitStruct.GPIO_Pin = TRIG4_PIN;
    GPIO_Init(TRIG4_PORT, &GPIO_InitStruct);
    GPIO_ResetBits(TRIG4_PORT, TRIG4_PIN);
    
    // 配置所有Echo引脚为浮空输入
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    
    // Echo1 - PA0
    GPIO_InitStruct.GPIO_Pin = ECHO1_PIN;
    GPIO_Init(ECHO1_PORT, &GPIO_InitStruct);
    
    // Echo2 - PA4
    GPIO_InitStruct.GPIO_Pin = ECHO2_PIN;
    GPIO_Init(ECHO2_PORT, &GPIO_InitStruct);
    
    // Echo3 - PA8
    GPIO_InitStruct.GPIO_Pin = ECHO3_PIN;
    GPIO_Init(ECHO3_PORT, &GPIO_InitStruct);
    
    // Echo4 - PB6
    GPIO_InitStruct.GPIO_Pin = ECHO4_PIN;
    GPIO_Init(ECHO4_PORT, &GPIO_InitStruct);
    
    // 初始化定时器
    Timer_Init();
}

// 触发单个超声波模块
void HCSR04_Start(uint8_t sensor_num)
{
    if (sensor_num >= HCSR04_NUM) return;
    
    // 发送触发信号
    GPIO_SetBits(hcsr04[sensor_num].TrigPort, hcsr04[sensor_num].TrigPin);
    Delay_us(10);  // 10us高电平触发信号
    GPIO_ResetBits(hcsr04[sensor_num].TrigPort, hcsr04[sensor_num].TrigPin);
}

// 获取单个超声波距离
float HCSR04_GetDistance(uint8_t sensor_num)
{
    uint32_t echo_time = 0;
    float distance_cm = 0.0f;
    
    if (sensor_num >= HCSR04_NUM) return 0.0f;
    
    // 发送触发信号
    HCSR04_Start(sensor_num);
    
    // 等待Echo引脚变为高电平
    uint32_t timeout = 10000;  // 超时计数
    while (GPIO_ReadInputDataBit(hcsr04[sensor_num].EchoPort, hcsr04[sensor_num].EchoPin) == RESET)
    {
        // 超时保护，防止死循环
        if (timeout-- == 0) return 0.0f;
    }
    
    // 开始计时
    Timer_Start();
    
    // 等待Echo引脚变为低电平
    timeout = 60000;  // 最大测量时间60ms（对应约10米）
    while (GPIO_ReadInputDataBit(hcsr04[sensor_num].EchoPort, hcsr04[sensor_num].EchoPin) == SET)
    {
        // 超时保护
        if (timeout-- == 0)
        {
            Timer_Stop();
            return 0.0f;
        }
    }
    
    // 停止计时并获取时间
    echo_time = Timer_GetValue();
    Timer_Stop();
    
    // 计算距离（单位：cm）
    // 声速340m/s = 34000cm/s = 0.034cm/us
    // 距离 = (时间 * 0.034) / 2
    distance_cm = (echo_time * 0.034f) / 2.0f;
    
    // 保存到结构体中
    hcsr04[sensor_num].TimeValue = echo_time;
    hcsr04[sensor_num].Distance = distance_cm;
    
    // 距离范围限制（超声波有效范围2-400cm）
    if (distance_cm < 2.0f) distance_cm = 2.0f;
    if (distance_cm > 400.0f) distance_cm = 400.0f;
    
    return distance_cm;
}

// 获取所有超声波距离
void HCSR04_GetAllDistances(float distances[HCSR04_NUM])
{
    for (uint8_t i = 0; i < HCSR04_NUM; i++)
    {
        distances[i] = HCSR04_GetDistance(i);
        Delay_ms(30);  // 每个模块测量间隔，避免相互干扰
    }
}

// 同时触发所有超声波模块
void HCSR04_TriggerAll(void)
{
    // 同时给所有Trig引脚发送高电平
    GPIO_SetBits(TRIG1_PORT, TRIG1_PIN);
    GPIO_SetBits(TRIG2_PORT, TRIG2_PIN);
    GPIO_SetBits(TRIG3_PORT, TRIG3_PIN);
    GPIO_SetBits(TRIG4_PORT, TRIG4_PIN);
    
    Delay_us(10);  // 10us高电平
    
    // 同时拉低所有Trig引脚
    GPIO_ResetBits(TRIG1_PORT, TRIG1_PIN);
    GPIO_ResetBits(TRIG2_PORT, TRIG2_PIN);
    GPIO_ResetBits(TRIG3_PORT, TRIG3_PIN);
    GPIO_ResetBits(TRIG4_PORT, TRIG4_PIN);
}

