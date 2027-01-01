#include "uart.h"
#include "timer.h"


void UARTInit(char UARTType,long baudRate)
{
	BaudInit(baudRate);
	switch(UARTType)
	{
		case 0: SM0=0;SM1=0;break;
		case 1: SM0=0;SM1=1;break;
		case 2: SM0=1;SM1=0;break;
		case 3: SM0=1;SM1=1;break;
	}
	REN=1;//Ê¹ÄÜ½ÓÊÕ,ÈôÒª½ûÖ¹£¬¿ÉÉèÖÃÎª0
	SM2=0;//ÓÃÓÚ¶à»úÍ¨ÐÅÄ£Ê½£¬Èç¹ûÐèÒª¶à»úÍ¨ÐÅ£¬¿ÉÖÃÎª1
}

void BaudInit(int baudRate)//²¨ÌØÂÊÉèÖÃ£¬Ðè×ÔÐÐÈ·¶¨×îºóµÄ¶¨Ê±Æ÷³õÖµ½á¹ûÊÇ·ñÎªÕûÊý£¬²»ÊÇÕûÊý¿ÉÄÜ»áÓÐÆ«²î£»¾§ÕñÆµÂÊÎª11.0592MÊ±£¬³£¼û²¨ÌØÂÊÎª600¡¢1200¡¢2400¡¢4800¡¢9600¡¢14400¡¢19200¡¢28800¡¢38400¡¢57600³õÖµ¾ùÎªÕûÊý
{
	Timer1Init(2, 0, 0, 10);//×îºóÒ»¸ö²ÎÊýÎªÈÎÒâ¸ø¶¨µÄ£¬ÒòÎª³õÖµ»¹»áÔÚÏÂÃæÖØÐÂÉèÖÃ
	PCON|=0x80;//²¨ÌØÂÊ±¶ÔöSMODÎ»ÖÃ1£¬¾§ÕñÆµÂÊÎª11.0592MÊ±£¬²¨ÌØÂÊ·¶Î§¿ÉÔÚ225-57600Ö®¼ä£¬×ã¹»³£ÓÃ²¨ÌØÂÊ·¶Î§Ê¹ÓÃ
	TH1=TL1=256-(long)F_CRYSTAL*1000000/12/16/baudRate;//F_CRYSTAL¿ÉÔÚtimer.hÖÐÐÞ¸Ä
	TR1=1;
}

void SendCharByPolling(char charToSend)
{
	SBUF=charToSend;
	while(TI==0);
	TI=0;
}

void SendStrByPolling(char* strToSend)
{
	while(*strToSend)
	{
		SBUF=*strToSend;
		while(TI==0);
		TI=0;
		strToSend++;
	}
}

char ReceiveCharByPolling(void)
{
	char charReceive;
	while(RI==0);
	RI=0;
	charReceive=SBUF;
	return charReceive;
}

void ReceiveStrByPolling(char* bufReceive, unsigned char numToReceive)
{
	unsigned char i;
	for(i=0;i<numToReceive;i++)
	{
		while(RI==0);
		RI=0;
		bufReceive[i]=SBUF;
	}
}
