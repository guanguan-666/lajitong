#include "stm32f10x.h"
#include "Delay.h"
#include "math.h"
#include "oled.h"
#include "key.h"
#include "esp8266.h"
#include "servo.h"
#include "HCSR04.h"
#include "hw.h"
#include "USART2.h"

char buffer[10];   			 //定义数组，存储数
int q = 0 ;					 // 
uint8_t flag=0,dj;				 //标志位，判断是否接收数据
int mode=0;
uint8_t buff[512]={0};
uint16_t i,lj1=0,lj2=0,lj3=0,lj4=0;                     //i页面标志位
uint16_t T_Med,T_Med_flag;
uint8_t KeyNum=0;   //按键标志位
extern uint8_t dat[4];

float distances[HCSR04_NUM];

void ShowData(void);            //数据页面
void GetData(void);             //获取数据
void Alarm(void);               //自动控制函数
void Menu_key_set(void);        //按键扫描
void Key_Mune(void);            //按键切换页面操作
void WIFI_USE(void);
void ProcessCommand(const char* command);//声明语音处理函数 
void USART2_SendChar(char c);
void USART2_IRQHandler(void);			      // USART1 接收到数据时会被调用
void Trash_On(int dj);
void Trash_Off(int dj);

int main(void)
{   
    SystemInit();  
    Delay_Init();               //滴答定时器初始化
    OLED_Init();                //OLED屏初始化
    Key_Init();                 //按键初始化
	Servo_Init();
	HCSR04_Init();
	USART2_Init();
	hw_Config();
	distances[0]=20;
	distances[1]=20;
	distances[2]=20;
	distances[3]=20;
//	ESP8266_Config();
//	Delay_ms(500);
//	//连接网络
//	ConnectToHotspot();
//	//连接巴法云
//	ConnectToBaffServer();

	Servo_SetAngle(1, 0);  // 舵机1 - PA6
    Servo_SetAngle(2, 0);  // 舵机2 - PA7
    Servo_SetAngle(3, 0); // 舵机3 - PB0
    Servo_SetAngle(4, 0);   // 舵机4 - PB1
    while(1)
    {      
        if(timekey[0]>=timekey[1])          //滴答定时器10ms扫描一次按键
        {
            Menu_key_set();                 //获取按键数据
            timekey[0] = 0;                 //滴答定时器计数清零
        }
        
        if(timedi[0]>=timedi[1])            //1S执行一次
        {
//			WIFI_USE();
            GetData();                      //获取传感器数据
//			timedi[0] = 0;
        }
        
        Alarm();    
        Key_Mune();                         //页面显示
        OLED_Update();                      //数据更新
    }
}

void GetData(void)          //读取数据
{
	HCSR04_GetAllDistances(distances);
	if(flag == 1)			   //标志位为1，处理函数运行
	{
		timedc[0] = 0;
		ProcessCommand(buffer);//处理数据		
		flag = 0;			   //重置标志位
		q = 0;
	}
}

void Menu_key_set(void)         //按键扫描
{
    KeyNum = Get_Key();             //按键1调节页面
    
    if(KeyNum == 1)   {i++;}          //按键1按下页面更新
    if(i >= 2)      {i = 0;}      //有几个页面 i >= j，j就改为多少
    
    
    // 按键3用于调试，显示原始值
}

void Key_Mune(void)         //按键页面切换
{
    if(i == 0)          {OLED_Clear();  ShowData();}
    else if(i == 1)     {OLED_Clear();  ShowData();}
    else if(i == 2)     {OLED_Clear();  ShowData();}
    else if(i == 3)     {OLED_Clear();  ShowData();}
}

void Alarm(void)            //数据处理，判断数据是否异常，异常后执行的操作
{

	if(hw1()==1)lj1=1;
	else lj1=0;	
	if(hw2()==1)lj2=1;
	else lj2=0;	
	if(hw3()==1)lj3=1;
	else lj3=0;	
	if(hw4()==1)lj4=1;
	else lj4=0;
	if(dj==1)	
	{
		Servo_SetAngle(1, 90);// 舵机1 - PA6
		if(timedc[0]>=timedc[1])            //1S执行一次
        {
			Servo_SetAngle(1, 0);
			dj=0;			
			timedc[0] = 0;
        }

	} 	
	else if(dj==2)	
	{
		Servo_SetAngle(2, 90);// 舵机1 - PA6
		if(timedc[0]>=timedc[1])            //1S执行一次
        {
			Servo_SetAngle(2, 0);
			dj=0;
			timedc[0] = 0;
        }
	}  
	else if(dj==3)	
	{
		Servo_SetAngle(3, 90);// 舵机1 - PA6
		if(timedc[0]>=timedc[1])            //1S执行一次
        {
			Servo_SetAngle(3, 0);
			dj=0;
			timedc[0] = 0;
        }
	}  
	else if(dj==4)	
	{
		Servo_SetAngle(4, 90);// 舵机1 - PA6
		if(timedc[0]>=timedc[1])            //1S执行一次
        {
			Servo_SetAngle(4, 0);
			dj=0;
			timedc[0] = 0;
        }
	}  
	if(dj==0)Servo_SetAngle(1, 0),Servo_SetAngle(2, 0),Servo_SetAngle(3, 0),Servo_SetAngle(4, 0);
	if(mode==0)
	{
		if(distances[3]<5&&distances[3]!=0)//厨余垃圾
		{timedc[0] = 0;
			if(hw1()==0)dj=1;
		}
		if(distances[0]<5&&distances[0]!=0)//有害
		{timedc[0] = 0;
			if(hw2()==0)dj=2;
		}
		if(distances[1]<5&&distances[1]!=0)//可回收
		{timedc[0] = 0;
			if(hw4()==0)dj=3;
		}
		if(distances[2]<5&&distances[2]!=0)//其他
		{timedc[0] = 0;
			if(hw3()==0)dj=4;
		}
	}
	else 
	{
		timedc[0] = 0;
		if(KeyNum==2)dj++;
		if(dj>=5)dj=0;
	}


}
//void Trash_On(int dj)
//{
//	if(dj==1)	
//	{
//		timedc[0] = 0;
//		Servo_SetAngle(dj, 90);// 舵机1 - PA6
//		if(timedc[0]>=timedc[1])            //1S执行一次
//        {
//			Servo_SetAngle(dj, 0);
//			dj=0;
//			timedc[0] = 0;
//        }
//	}  
//}
//void Trash_Off(int dj)
//{
//	for(int j=0;j<=4;j++)
//	{
//		Servo_SetAngle(j, dj);// 舵机1 - PA6
//	}
//	
//}

void ShowData(void)         //数据页面显示
{
    if(i==0)       
    {
		if(lj1==1)OLED_Printf(85,0,OLED_8X16,"Full");
			else OLED_Printf(85,0,OLED_8X16,"     ");
		if(lj2==1)OLED_Printf(85,16,OLED_8X16,"Full");
			else OLED_Printf(85,16,OLED_8X16,"     ");
		if(lj3==1)OLED_Printf(85,32,OLED_8X16,"Full");
			else OLED_Printf(85,32,OLED_8X16,"     ");
		if(lj4==1)OLED_Printf(85,48,OLED_8X16,"Full");
			else OLED_Printf(85,48,OLED_8X16,"     ");
			
		OLED_Printf(0,0,OLED_8X16,"Kitchen");
		OLED_Printf(0,16,OLED_8X16,"Harmful");
		OLED_Printf(0,32,OLED_8X16,"Others");
		OLED_Printf(0,48,OLED_8X16,"Recyclable");
    }
    else if(i==1)       // 调试页面，显示原始值
    {
		if(KeyNum==3)mode=!mode,dj=0;
		OLED_Printf(0,0,OLED_8X16,"key3:mode");
		OLED_Printf(0,16,OLED_8X16,"key2:open");
		if(mode==0)	OLED_Printf(0,32,OLED_8X16,"mode:Automatic");
		else OLED_Printf(0,32,OLED_8X16,"mode:Manual     ");
		if(dj==0)	OLED_Printf(0,48,OLED_8X16,"Kitchen    ");
		if(dj==1)	OLED_Printf(0,48,OLED_8X16,"Harmful    ");
		if(dj==2)	OLED_Printf(0,48,OLED_8X16,"Recyclable ");
		if(dj==3)	OLED_Printf(0,48,OLED_8X16,"Others ");
		if(dj==4)	OLED_Printf(0,48,OLED_8X16,"Close      ");


    }
    else if(i==2)       // 校准页面
    {
		
    }
    else if(i==3)
	{
		
	}
		
}
void ProcessCommand(const char* command) 	   // 处理接收到的语音命令
	{
        if (strcmp(command, "A\r\n") == 0) 	   // 执行与 "A" 相关的程序
		{ 
			if(hw1()==0)dj=1;
			
        } 
		else if (strcmp(command, "B\r\n") == 0)// 执行与 "B" 相关的程序
		{      
			if(hw2()==0)dj=2;
		}
		else if (strcmp(command, "C\r\n") == 0)// 执行与 "C" 相关的程序
		{       
			if(hw4()==0)dj=3;
		}
		else if (strcmp(command, "D\r\n") == 0)// 执行与 "C" 相关的程序
		{       
			if(hw3()==0)dj=4;
		}

}
   
void USART2_IRQHandler(void)					      // USART2 接收到数据时会被调用
{
	uint8_t data =0;							      //声明 data 用于存储接收到的数据
	if(USART_GetITStatus(USART2,USART_IT_RXNE))       //检查是否发生了接收数据寄存器非空（RXNE）中断。
	{
		USART_ClearITPendingBit(USART2,USART_IT_RXNE);//清除 RXNE 中断挂起位，以便可以接收新的数据。
		data = USART_ReceiveData(USART2); 			  //从 USART2 接收数据寄存器读取数据。
		buffer[q++] = data; 						  //将接收到的数据存入 buffer 数组中，并递增索引 q
		flag = 1;									  //将标志位 flag 为 1
	}
}

char USART2_ReceiveChar(void)
{
    while (USART_GetFlagStatus(USART2, USART_FLAG_RXNE) == RESET);
    return (char)USART_ReceiveData(USART2);
 }

 
//void WIFI_USE(void)
//{
//	sprintf((char*)buff,"cmd=1&uid=%s&topic=%s,%s\r\n",PRODUCTID,"DATA","switch");//订阅主题
//	WifiSendStr((char*)buff);	
//	sprintf((char*)buff,
//	"cmd=2&uid=%s&topic=%s&msg=#%d#%d#%.0f#%.0f#\r\n",
//	PRODUCTID,"DATA",dat[2],dat[0],Temp_H,Hum);
//	WifiSendStr((char*)buff);

//}

