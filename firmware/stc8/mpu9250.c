#include "mpu9250.h"



uchar MPU_Init(void)
{ 
	uchar res;
	MPU_Write_Byte(MPU_PWR_MGMT1_REG,0X80);	
    delayms(100);
	MPU_Write_Byte(MPU_PWR_MGMT1_REG,0X00);	

	MPU_Set_Gyro_Fsr(3);					

	MPU_Set_Accel_Fsr(0);					

	MPU_Set_Rate(50);						
	MPU_Write_Byte(MPU_INT_EN_REG,0X00);		MPU_Write_Byte(MPU_USER_CTRL_REG,0X00);		MPU_Write_Byte(MPU_FIFO_EN_REG,0X00);	
	MPU_Write_Byte(MPU_INTBP_CFG_REG,0X80);	

	res=MPU_Read_Byte(MPU_DEVICE_ID_REG);
	if(res==MPU_ADDR)
	{
		MPU_Write_Byte(MPU_PWR_MGMT1_REG,0X01);			MPU_Write_Byte(MPU_PWR_MGMT2_REG,0X00);	
		MPU_Set_Rate(50);					
 	}else return 1;
	return 0;
}

uchar MPU_Set_Gyro_Fsr(uchar fsr)
{
	return MPU_Write_Byte(MPU_GYRO_CFG_REG,fsr<<3);   
}

uchar MPU_Set_Accel_Fsr(uchar fsr)
{
	return MPU_Write_Byte(MPU_ACCEL_CFG_REG,fsr<<3);   
}

uchar MPU_Set_LPF(u16 lpf)
{
	uchar dat=0;
	if(lpf>=188)dat=1;
	else if(lpf>=98)dat=2;
	else if(lpf>=42)dat=3;
	else if(lpf>=20)dat=4;
	else if(lpf>=10)dat=5;
	else dat=6; 
	return MPU_Write_Byte(MPU_CFG_REG,dat);  
}

uchar MPU_Set_Rate(u16 rate)
{
	uchar dat;
	if(rate>1000)rate=1000;
	if(rate<4)rate=4;
	dat=1000/rate-1;
	dat=MPU_Write_Byte(MPU_SAMPLE_RATE_REG,dat);
 	return MPU_Set_LPF(rate/2);	                    
}


uchar MPU_Write_Byte(uchar reg,uchar dat) 				 
{ 
    i2c_start(); 
	SendByte((MPU_ADDR<<1)|0);	
	if(I2c_wait_ack())	     
	{
		i2c_stop();		 
		return 1;		
	}
    SendByte(reg);	   
    I2c_wait_ack();		
	SendByte(dat);      
	if(I2c_wait_ack())	
	{
		i2c_stop();	 
		return 1;		 
	}		 
    i2c_stop();	 
	return 0;
}

uchar MPU_Read_Byte(uchar reg)
{
	uchar res;
    i2c_start(); 
	SendByte((MPU_ADDR<<1)|0);		
	I2c_wait_ack();		     
    SendByte(reg);	        
    I2c_wait_ack();		     
    i2c_start();
	SendByte((MPU_ADDR<<1)|1);	
    I2c_wait_ack();		      
	res=RcvByte(0);          
   i2c_stop();	 		     
	return res;		
}

u16 Get_Accel(u16 MPU_ACCEL_REG)
{
	uchar  H,L;
	H=MPU_Read_Byte(MPU_ACCEL_REG);
	L=MPU_Read_Byte(MPU_ACCEL_REG+1);
	return (H<<8)+L;   
}

void mpu6050_rd_xyz(short *x,short *y,short *z)
{
	*x=(short)Get_Accel(MPU_ACCEL_XOUTH_REG);
	*y=(short)Get_Accel(MPU_ACCEL_YOUTH_REG);
	*z=(short)Get_Accel(MPU_ACCEL_ZOUTH_REG); 
}  

void MPU6050_Read_Average(float *x,float *y,float *z,uchar times)
{
	uchar i;
	short tx,ty,tz;
	*x=0;
	*y=0;
	*z=0;
	if(times)
	{
		for(i=0;i<times;i++)
		{
			mpu6050_rd_xyz(&tx,&ty,&tz);
			*x+=tx;
			*y+=ty;
			*z+=tz;
			delayms(5);
		}
		*x/=times;
		*y/=times;
		*z/=times;
	}
} 
short MPU6050_Get_Angle(float x,float y,float z,uchar dir)
{
	float temp;
 	float res=0;
	switch(dir)
	{
		case 0:
 			temp=sqrt((x*x+y*y))/z;
 			res=atan(temp);
 			break;
		case 1:
 			temp=x/sqrt((y*y+z*z));
 			res=atan(temp);
 			break;
 		case 2:
 			temp=y/sqrt((x*x+z*z));
 			res=atan(temp);
 			break;
 	}
	return res*1800/3.14;
}
