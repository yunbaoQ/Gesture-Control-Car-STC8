#include "main.h"
#include"reg51.h"
#include"uart.h"
#include"stdio.h"
#include"timer.h"
#include "intrins.h"
#include <math.h>
#include"mpu9250.h"
#include"i2c.h"

char a[3]={0};
uchar t=0;
 float x = 0, y = 0, z = 0;
void ISP_Check(char str[3]) //?? 2 ????????
{
 int i;
 for(i=0;str[i];i++)
 {
 S2BUF=str[i]; 
 while(S2CON&S2TI==0); 
 S2CON&=~S2TI; 
 delayms(500);
 }
}
void main()
{
UARTInit(1,9600);
    S2CON = 0x10;
    T2L = TM;                               
    T2H = TM>>8;
    AUXR = 0x14;                                //?????
    IE2 = ES2;                                  //??????
    EA = 1;
 P_SW2 = 0x80;

    MPU_Init();

while(1)
{
 MPU6050_Read_Average(&x,&y,&z,3);
     x=MPU6050_Get_Angle(x,y,z,1);    
     y=MPU6050_Get_Angle(x,y,z,2);   
     z=MPU6050_Get_Angle(x,y,z,0);  
		if(x<-200)
		{
		sprintf(a,"ONB");
		}
		if(x>200)
		{
		sprintf(a,"ONA");
		}
		if(y<-300)
		{
		sprintf(a,"OND");
		}
		if(y>300)
		{
		sprintf(a,"ONC");
		}
		if(x>-200 && x<200 && y<300 && y>-300)
		{
		sprintf(a,"ONF");
		}
SendStrByPolling(a);
SendStrByPolling("\r\n");
ISP_Check(a);
delayms(500);
}
}

void UART2_Isr() interrupt 8
{
    if (S2CON & 0x02)
    {
        S2CON &= ~0x02;                         //?????
        P12 = !P12;                             //????
    }
    if (S2CON & 0x01)
    {
        S2CON &= ~0x01;                         //?????
        P13 = !P13;                             //????
    }
		t=0;
}
