#include<AT89x51.H> 
#define Left_moto_go {P1_0=1,P1_1=0,P1_2=1,P1_3=0;} 
#define Left_moto_back {P1_0=0,P1_1=1,P1_2=0,P1_3=1;} 
#define Left_moto_Stop {P1_0=0,P1_1=0,P1_2=0,P1_3=0;} 
#define Right_moto_go {P1_4=1,P1_5=0,P1_6=1,P1_7=0;} 
#define Right_moto_back {P1_4=0,P1_5=1,P1_6=0,P1_7=1;} 
#define Right_moto_Stop {P1_4=0,P1_5=0,P1_6=0,P1_7=0;} 
void stoprun(void) 
{ 
Left_moto_Stop ; //左电机停止 
Right_moto_Stop ; //右电机停止 
} 
void main() 
{ 
while(1) 
{ 
stoprun(); 
} 
}
