#ifndef __Timer_DRV__
#define __Timer_DRV__
#include <reg51.h>
#define F_CRYSTAL  12	//´ú±í12M¾§ÕñÆµÂÊ£¬¶ÔÓ¦»úÆ÷ÖÜÆÚ1us£¬ÆäËü¾§Õñ¿É¶ÔÓ¦ÐÞ¸Ä
void Timer0Init(unsigned char T0Type, unsigned char T0Mode, unsigned char T0Gate, unsigned long T0Time_us,unsigned int T0Time_us_Type3TH0);
void Timer1Init(unsigned char T1Type, unsigned char T1Mode, unsigned char T1Gate, unsigned long T1Time_us);
void Timer0Type(unsigned char);
void Timer0Mode(unsigned char);
void Timer0Gate(unsigned char);
void Timer1Type(unsigned char);
void Timer1Mode(unsigned char);
void Timer1Gate(unsigned char);
void  delayms(int t);
void Delay5us();
void Delay38us();
#endif
