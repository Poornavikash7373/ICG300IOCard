/*******************************************************************************
 *                      INCLUDE
*******************************************************************************/
#include "I2C.h"
/*******************************************************************************
 *                      FUNCTION DEFINITION
*******************************************************************************/
/* Function WriteI2C - Writes a byte to the selected device and address */
// DeviceAddress: 8 bit Device Specific Address
// Addr: 16 bit Address to write. For some devices the address is only 8 bit.
// db: Byte to write
// Return: 0-Failure, 1-Sucess
unsigned char WriteI2C1(unsigned char DeviceAddress, unsigned int Addr, unsigned char db)
{	unsigned char WriteState, I2CFlag;
	unsigned int I2CTimer;
	I2CTimer = WriteState = 0;
	IFS1 &= ~0x0002;
	I2CFlag = 1;
	I2C1CON |= 0x01;															// SEN = 1
	while(I2CFlag){
		if(++I2CTimer > C_I2CTimeout){											// Exit routine
			return 0;															// Timeout failure
		}
		if(IFS1 & 0x0002){
			IFS1 &= ~0x0002;													// SSPIF = 0
			I2CTimer = 0;
			if(!WriteState){
				I2C1TRN = (DeviceAddress & 0xfe);								// Device Address + Write 0
				if((DeviceAddress == 0xd0) || (DeviceAddress == 0xde) || (DeviceAddress == 0xd4))WriteState = 1;	// Skip for RTC
			}
			else if(WriteState == 1)I2C1TRN = *((unsigned char *)&Addr+1);		// MSB Send Address
			else if(WriteState == 2)I2C1TRN = *((unsigned char *)&Addr);		// LSB of Address
			else if(WriteState == 3)I2C1TRN = db;								// Write data
			else if(WriteState == 4)I2C1CON |= 0x04;							// PEN = 1, Stop enable
			else{WriteState = 98; I2CFlag = 0;}									// end of process
			WriteState++;														// Next state
		}
	}
	return 1;
}
/* End Function WriteI2C */

/* Function PageWrite() - Saves a Page to the selected device and address */
BYTE PageWrite1(unsigned char DeviceAddress,unsigned int Addr,unsigned char *Ptr)
{   unsigned int i, WhileTime;
	unsigned char WriteState, T8, I2CFlag;
    unsigned int I2CTimer;
	I2CTimer = WriteState = 0;
	IFS1 &= ~0x0002;														// SSP2IF = 0
	I2CFlag = 1;
	I2C1CON |= 0x0001;														// SEN = 1
	while(I2CFlag){
		if(I2CTimer > C_I2CTimeout){										// Exit routine
			I2CFlag = 0;
		}
		if(IFS1 & 0x0002){
			IFS1 &= ~0x0002;												// SSPIF = 0
			I2CTimer = 0;
			if(!WriteState){
				I2C1TRN = (DeviceAddress & 0xfe);							// Device Address + Write 0
			}
			else if(WriteState == 1){
				T8 = (Addr >> 8) & 0x00ff;               							// MSB Send Address
				I2C1TRN = T8;
			}
			else if(WriteState == 2){               						// LSB of Address
				T8 = Addr & 0x00ff;
				I2C1TRN = T8;
			}
			else if(WriteState == 3){
				i = 0;
				do{
					I2C1TRN = Ptr[i];                        			// Write daffta
					WhileTime = 0;
					while(!(IFS1 & 0x0002)){
						if(++WhileTime > 10000000){
							I2CFlag = 0;
							return 0;
						}	
					}	
					if(i != 63){  
						IFS1 &= ~0x0002;
					}
                    I2CTimer = 0;
				}while(++i < 64);											// PEIE
			}
			else if(WriteState == 4)I2C1CON |= 0x04;						// PEN = 1, Stop enable
			else{WriteState = 98; I2CFlag = 0;}								// end of process
			WriteState++;                                          			// Next state
		}
	}
    return 1;
}
/* End Function PageWrite */