#ifndef I2C_H
#define	I2C_H
/*******************************************************************************
 *                      INCLUDE
*******************************************************************************/
#include <xc.h>
#include "../ICG100V2.h"

/*******************************************************************************
 *                      FUNCTION DECLARATION
*******************************************************************************/

// Constants used in I2C program
#define C_I2CTimeout 50000 // This should be a function of clock speed

// Functions
unsigned char WriteI2C1(unsigned char DeviceAddress, unsigned int Addr, unsigned char db);
unsigned char ReadI2C1(unsigned char DeviceAddress, unsigned int Addr);
unsigned char PageRead1(unsigned char DeviceAddress, unsigned int Addr, unsigned char *Buffer);

unsigned char WriteI2C2(unsigned char DeviceAddress, unsigned int Addr, unsigned char db);
unsigned char ReadI2C2(unsigned char DeviceAddress, unsigned int Addr);
BYTE PageWrite1(unsigned char DeviceAddress,unsigned int Addr,unsigned char *Ptr);
#endif
