#ifndef __UART_DRV__
#define __UART_DRV__
#define BAUDRATE 9600 

#include <reg51.h>

void UARTInit(char UARTType,long baudRate);
void BaudInit(int baudRate);
void SendCharByPolling(char charToSend);
void SendStrByPolling(char* strToSend);
char ReceiveCharByPolling(void);
void ReceiveStrByPolling(char* bufReceive, unsigned char numToReceive);
#endif
