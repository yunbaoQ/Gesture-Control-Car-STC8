#ifndef __I2C_H__
#define __I2C_H__

#include"timer.h"
#include <reg51.h>
#include"main.h"
#include<intrins.h>
#include "mpu9250.h"




void i2c_delay();
void i2c_start();
void i2c_stop();
void i2c_write(uchar dat);
uchar i2c_read_ack();
uchar i2c_read_nack();
void i2c_write_reg(uchar reg, uchar dat);
uchar i2c_read_reg(uchar reg);
void  SendByte(uchar  c);
uchar I2c_wait_ack(void);
void I2C_Ack(void);
void I2C_NAck(void);
uchar RcvByte(uchar ack);

#endif
