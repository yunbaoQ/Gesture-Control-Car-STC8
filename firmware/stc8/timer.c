#include "timer.h"

void  delayms(int t)				//ºÁÃëÑÓÊ±º¯Êý
{
	unsigned char i;
	while(t--) 
	{
		for(i=0;i<125;i++);
	}
}

void Delay5us()		//@11.0592MHz
{
}
void Delay38us()		//@11.0592MHz
{
	unsigned char i;

	i = 15;
	while (--i);
}

void Timer0Init(unsigned char T0Type, unsigned char T0Mode, unsigned char T0Gate, unsigned long T0Time_us,unsigned int T0Time_us_Type3TH0)//Ö÷Òª¶ÔTMODºÍ¶¨Ê±Æ÷³õÖµ½øÐÐ³õÊ¼»¯£»TMOD(D7~D0):GATE		C/T*	M1	M0	GATE	C/T*	M1	M0	(¸ßËÄÎ»T1¡¢µÚËÄÎ»T0)£¬²¢¶¨Ê±Æ÷³õÖµºÍÆô¶¯
{//T0Type, T0Mode, T0Gate, T0Time_us, Time_us_Type3TH0, ·Ö±ðÎªT0µÄ¹¤×÷·½Ê½(0~3)£¬¹¤×÷Ä£Ê½(0¶¨Ê±£¬1¼ÆÊý)£¬ÃÅ¿ØÊ¹ÄÜ(1Ê¹ÄÜ£¬0½ûÖ¹)£¬¶¨Ê±Ê±¼ä(usµ¥Î»),·½Ê½3²ð·ÖÎªµÚ¶þµÄ¶¨Ê±Æ÷µÄ¶¨Ê±Ê±¼ä(usµ¥Î»)
	unsigned int timerTemp;
	Timer0Type(T0Type);
	Timer0Mode(T0Mode);
	Timer0Gate(T0Gate);
	switch(T0Type)//¼ÆÊý³õÖµÐèÒª¼ì²éÊÇ·ñ³¬³öÔÊÐí·¶Î§£¬·ñÔò¿ÉÄÜ½á¹û²»Âú×ã¶¨Ê±ÒªÇó
	{
		case 0: timerTemp=8192-T0Time_us*F_CRYSTAL/12;TH0=timerTemp/32;TL0=timerTemp%32; break;//13Î»¶¨Ê±³õÖµ£¬F_CRYSTALÔÚÍ·ÎÄ¼þÖÐ¶¨Òå
		case 1: timerTemp=65536-T0Time_us*F_CRYSTAL/12;TH0=timerTemp/256;TL0=timerTemp%256;break;//16Î»¶¨Ê±³õÖµ£¬F_CRYSTALÔÚÍ·ÎÄ¼þÖÐ¶¨Òå
		case 2: timerTemp=256-T0Time_us*F_CRYSTAL/12;TH0=timerTemp;TL0=timerTemp;break;//8Î»¶¨Ê±³õÖµ£¬F_CRYSTALÔÚÍ·ÎÄ¼þÖÐ¶¨Òå
		case 3: timerTemp=256-T0Time_us*F_CRYSTAL/12;TL0=timerTemp;timerTemp=256-T0Time_us_Type3TH0*F_CRYSTAL/12;TH0=timerTemp;break;//²ð½âÎªÁ½¸ö8Î»¶¨Ê±Æ÷£¬¸³³õÖµ£¬F_CRYSTALÔÚÍ·ÎÄ¼þÖÐ¶¨Òå
	}
	TR0=1;//ÖÃ1Æô¶¯T0
}

void Timer1Init(unsigned char T1Type, unsigned char T1Mode, unsigned char T1Gate, unsigned long T1Time_us)//Ö÷Òª¶ÔTMODºÍ¶¨Ê±Æ÷³õÖµ½øÐÐ³õÊ¼»¯£»TMOD(D7~D0):GATE		C/T*	M1	M0	GATE	C/T*	M1	M0	(¸ßËÄÎ»T1¡¢µÚËÄÎ»T0)£¬²¢¶¨Ê±Æ÷³õÖµºÍÆô¶¯
{//T1Type, T1Mode, T1Gate, T1Time_us, ·Ö±ðÎªT1µÄ¹¤×÷·½Ê½(0~3)£¬¹¤×÷Ä£Ê½(0¶¨Ê±£¬1¼ÆÊý)£¬ÃÅ¿ØÊ¹ÄÜ(1Ê¹ÄÜ£¬0½ûÖ¹)£¬¶¨Ê±Ê±¼ä(usµ¥Î»)
	unsigned int timerTemp;
	Timer1Type(T1Type);
	Timer1Mode(T1Mode);
	Timer1Gate(T1Gate);
	switch(T1Type)//¼ÆÊý³õÖµÐèÒª¼ì²éÊÇ·ñ³¬³öÔÊÐí·¶Î§£¬·ñÔò¿ÉÄÜ½á¹û²»Âú×ã¶¨Ê±ÒªÇó
	{
		case 0: timerTemp=8192-T1Time_us*F_CRYSTAL/12;TH1=timerTemp/32;TL1=timerTemp%32; break;//13Î»¶¨Ê±³õÖµ£¬F_CRYSTALÔÚÍ·ÎÄ¼þÖÐ¶¨Òå
		case 1: timerTemp=65536-T1Time_us*F_CRYSTAL/12;TH1=timerTemp/256;TL1=timerTemp%256;break;//16Î»¶¨Ê±³õÖµ£¬F_CRYSTALÔÚÍ·ÎÄ¼þÖÐ¶¨Òå
		case 2: timerTemp=256-T1Time_us*F_CRYSTAL/12;TH1=timerTemp;TL1=timerTemp;break;//8Î»¶¨Ê±³õÖµ£¬F_CRYSTALÔÚÍ·ÎÄ¼þÖÐ¶¨Òå
		case 3: break;//·½Ê½3£¬T1Í£Ö¹
	}
	TR1=0;//ÖÃ1Æô¶¯T1	
}

void Timer0Type(unsigned char i)//ÉèÖÃT0¹¤×÷·½Ê½,0(13Î»),1(16Î»),2(8Î»×Ô¶¯ÖØ×°),3(T0²ð³ÉÁ½¸ö8Î»£¬Ê¹ÓÃTL0£»Ô­T1Í£Ö¹£¬TH0×÷ÎªÐÂµÄ8Î»¶¨Ê±Æ÷£¬Ê¹ÓÃTR1ºÍTF1)
{
	switch(i)
	{
		case 0: TMOD&=0xfc;break;//M1,M0ÇåÁã
		case 1: TMOD&=0xfc;TMOD|=0x01;break;//M1,M0ÇåÁãºó£¬½«M0ÖÃ1
		case 2: TMOD&=0xfc;TMOD|=0x02;break;//M1,M0ÇåÁãºó£¬½«M1ÖÃ1
		case 3: TMOD|=0x03;break;//M1,M0ÖÃ1
	}
}

void Timer1Type(unsigned char i)//ÉèÖÃT1¹¤×÷·½Ê½ÉèÖÃT0¹¤×÷·½Ê½,0(13Î»),1(16Î»),2(8Î»×Ô¶¯ÖØ×°),3(T1Í£Ö¹)
{
	switch(i)
	{
		case 0: TMOD&=0xcf;break;//M1,M0ÇåÁã
		case 1: TMOD&=0xcf;TMOD|=0x10;break;//M1,M0ÇåÁãºó£¬½«M0ÖÃ1
		case 2: TMOD&=0xcf;TMOD|=0x20;break;//M1,M0ÇåÁãºó£¬½«M1ÖÃ1
		case 3: TMOD|=0x30;break;//M1,M0ÖÃ1
	}
}

void Timer0Mode(unsigned char i)//ÉèÖÃT0¹¤×÷Ä£Ê½£º0¶¨Ê±£¬1¼ÆÊý
{
	if(i==1)
	{
		TMOD|=0x04;//C/T*ÖÃ1
	}
	else
	{
		TMOD&=0xfb;//C/T*ÇåÁã
	}
}

void Timer1Mode(unsigned char i)//ÉèÖÃT1¹¤×÷Ä£Ê½£º0¶¨Ê±£¬1¼ÆÊý
{
	if(i==1)
	{
		TMOD|=0x40;//C/T*ÖÃ1
	}
	else
	{
		TMOD&=0xbf;//C/T*ÇåÁã
	}
}

void Timer0Gate(unsigned char i)//ÉèÖÃT0ÃÅ¿Ø£º0·ÇÃÅ¿Ø£¬1ÃÅ¿Ø
{
	if(i==1)
	{
		TMOD|=0x08;//GATEÖÃ1
	}
	else
	{
		TMOD&=0xf7;//GATEÇåÁã
	}
}

void Timer1Gate(unsigned char i)//ÉèÖÃT1ÃÅ¿Ø£º0·ÇÃÅ¿Ø£¬1ÃÅ¿Ø
{
	if(i==1)
	{
		TMOD|=0x80;//GATEÖÃ1
	}
	else
	{
		TMOD&=0x7f;//GATEÇåÁã
	}
}
