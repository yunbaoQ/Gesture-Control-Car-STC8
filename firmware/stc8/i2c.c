#include"i2c.h"



void IO_SDA(uchar m)
{
 if(m==1)
 {
  P1M1=0X10;				  P1M0=0X00;
 }
 else
 {
  P1M1=0X00;				
  P1M0=0X00; 
 }
}

void i2c_delay() {
    	_nop_();
	_nop_();
}

void i2c_start() { 
    SDA = 1;
    SCL = 1;
    i2c_delay();
    SDA = 0;
    i2c_delay();
    SCL = 0;
}

void i2c_stop() { 
    SDA = 0;
    SCL = 1;
    i2c_delay();
    SDA = 1;
    i2c_delay();
}
uchar I2c_wait_ack(void)
{
	uchar Time=0; 
    IO_SDA(1);			  
	Delay5us();
    SDA=1;                
   Delay5us(); 
    SCL=1;
   Delay5us();		 
	while(SDA)			   
	{
		Time++;
		if(Time>250)
		{
			i2c_stop();
            IO_SDA(0);	 
			return 1;	
		}
	}
	SCL=0;//Ê±ÖÓÊä³ö0 
	
    IO_SDA(0);  		 
	return 0;  			 
} 

void  SendByte(uchar  c)
{
 uchar  BitCnt;
 								 
 for(BitCnt=0;BitCnt<8;BitCnt++) 
    {
     if((c<<BitCnt)&0x80)SDA=1;  
       else  SDA=0;                
   	_nop_();
	_nop_();
     SCL=1;              
    	_nop_();
	_nop_();       
     SCL=0;
	_nop_();
	_nop_();	  	   	  
    }
    
}

void i2c_write(uchar dat) { 
    uchar i;
    for (i = 0; i < 8; i++) {
        SDA = dat & 0x80;
        dat <<= 1;
        SCL = 1;
        i2c_delay();
        SCL = 0;
        i2c_delay();
    }
    SDA = 1;
    SCL = 1;
    i2c_delay();
    SCL = 0;
}

uchar i2c_read_ack() { 
    uchar i, dat = 0;
    SDA = 1;
    for (i = 0; i < 8; i++) {
        SCL = 1;
        i2c_delay();
        dat = (dat << 1) | SDA;
        SCL = 0;
        i2c_delay();
    }
    SDA = 0;
    SCL = 1;
    i2c_delay();
    SCL = 0;
    return dat;
}

uchar i2c_read_nack() { 
    uchar i, dat = 0;
    SDA = 1;
    for (i = 0; i < 8; i++) {
        SCL = 1;
        i2c_delay();
        dat = (dat << 1) | SDA;
        SCL = 0;
        i2c_delay();
    }
    SDA = 1;
    SCL = 1;
    i2c_delay();
    SCL = 0;
    return dat;
}

void i2c_write_reg(uchar reg, uchar dat) { 
    i2c_start();
    i2c_write(MPU_ADDR);
    i2c_write(reg);
    i2c_write(dat);
    i2c_stop();
}

uchar i2c_read_reg(uchar reg) {
    uchar dat;
    i2c_start();
    i2c_write(MPU_ADDR);
    i2c_write(reg);
    i2c_start();
    i2c_write(MPU_ADDR + 1);
    dat = i2c_read_nack();
    i2c_stop();
    return dat;
}
uchar RcvByte(uchar ack)
{
  uchar retc=0,
     i;
  IO_SDA(1);					
  SDA=1;
  Delay38us();

  for(i=0;i<8;i++)
   {         
        SCL=0;                  
        Delay5us();
        SCL=1;                 
			_nop_();
	_nop_();
        retc<<=1;
        if(SDA)retc++;       
			_nop_();
	_nop_();
   }
  IO_SDA(0);					
    if (!ack)
        I2C_NAck();
    else
        I2C_Ack();    

  return retc;					
}
void I2C_Ack(void)
{
	SCL=0;
	Delay5us();		  
	SDA=1;
	Delay5us();
	SDA=0;
	Delay5us();
	SCL=1;
	Delay5us();
	SCL=0;
	Delay5us();
	SDA=1;
	Delay5us();
}
		    
void I2C_NAck(void)
{
	SCL=0;
	Delay5us();
	SDA=1;
	Delay5us();
	SCL=1;
	Delay5us();
	SCL=0;
	Delay5us();
	SDA=0;
	Delay5us();
}
