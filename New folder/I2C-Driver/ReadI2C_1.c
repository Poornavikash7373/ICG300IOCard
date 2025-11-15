/*******************************************************************************
 *                          INCLUDE
*******************************************************************************/
#include "I2C.h"
/*******************************************************************************
 *                          FUNCTION DEFINITION
*******************************************************************************/
/* Function ReadI2C - Reads a byte from one of the I2C devices specified by the device address */
// DeviceAddress: 8 bit Device Specific Address
// Addr: 16 bit Address to write. For some devices the address is only 8 bit.
// Return Value: I2CReadValue struct (.DataByte - Byte read from device, .ReturnCode - 0:Fail, 1:Sucess)
unsigned char ReadI2C1(unsigned char DeviceAddress, unsigned int Addr)
{	unsigned char db = 0, ReadState, I2CFlag;
	unsigned int I2CTimer;
	ReadState = 0;
	IFS1 &= ~0x02;																// SSP1IF = 0;
	I2CFlag = 1;
	I2C1CON |= 0x01;															// SEN = 1;
	I2CTimer = 0;
	while(I2CFlag){
		if(++I2CTimer > C_I2CTimeout){											// Exit routine
			I2CFlag = 0;
			ReadState = 0xff;
		}
		if(IFS1 & 0x02){														// SSP1IF
			IFS1 &= ~0x02;														// SSP1IF = 0
			I2CTimer = 0;
			if(!ReadState){
				I2C1TRN = (DeviceAddress & 0xfe);								// Send device address
				if((DeviceAddress == 0xd0) || (DeviceAddress == 0xde) || (DeviceAddress == 0xd4))ReadState = 1;	// Skip for RTC
			}
			else if(ReadState == 1)I2C1TRN = *((unsigned char *)&Addr+1);					// Send Internal MSB Address to read or write
			else if(ReadState == 2)I2C1TRN = *((unsigned char *)&Addr);				// LSB of address
			else if(ReadState == 3)I2C1CON |= 0x02;								// RSEN = 1, Restart
			else if(ReadState == 4)I2C1TRN = (DeviceAddress | 0x01);			// Device Address + Read 1
			else if(ReadState == 5){
                I2C1CON |= 0x08;								// RCEN = 1, Enable data receive
                db = I2C1RCV;												// RCEN = 1, Enable data receive
            }
			else if(ReadState == 6){
				db = I2C1RCV;													// Read Data
				I2C1CON |= 0x20;												// ACKDT = 1, Set Acknowledge bit (No Acknowledge)
				asm("NOP");
				I2C1CON |= 0x10;												// ACKEN = 1
			}
			else if(ReadState == 7)I2C1CON |= 0x04;								// PEN = 1, Stop enable bit for I2C
			else{ReadState = 98; I2CFlag = 0;}									// Exit from loop
			ReadState++;														// Next State
		}
	}
	// Return value
	if(ReadState != 99)return 0;												// Failure
	else return db;																// Sucess
}
/* End Function ReadI2C */


/* Function PageRead - Reads a Page from one of the I2C devices specified by the device address */
unsigned char PageRead1(unsigned char DeviceAddress, unsigned int Addr, unsigned char *Buffer)
{   // This routine does not handle any error conditions for now
	unsigned char db, ReadState, I2CFlag;
	unsigned int i, I2CTimer;
	ReadState = 0;
	IFS1 &= ~0x02;																// SSP1IF = 0;
	I2CFlag = 1;
	I2C1CON |= 0x01;															// SEN = 1;
	I2CTimer = 0;
	while(I2CFlag){
		if(++I2CTimer > C_I2CTimeout){                                          // Exit routine
			I2CFlag = 0;
			ReadState = 0XFF;                                                   // Reset the error bits
		}
		if(IFS1 & 0x02){														// SSP1IF
			IFS1 &= ~0x02;														// SSP1IF = 0
			I2CTimer = 0;
			if(!ReadState){
				I2C1TRN = (DeviceAddress & 0xfe);								// Send device address
				if((DeviceAddress == 0xd0) || (DeviceAddress == 0xde) || (DeviceAddress == 0xd4))ReadState = 1;	// Skip for RTC
			}
			else if(ReadState == 1)I2C1TRN = *((unsigned char *)&Addr+1);	    // Send Internal MSB Address to read or write
			else if(ReadState == 2)I2C1TRN = *((unsigned char *)&Addr);		    // LSB of address
			else if(ReadState == 3)I2C1CON |= 0x02;								// RSEN = 1, Restart
			else if(ReadState == 4)I2C1TRN = (DeviceAddress | 0x01);			// Device Address + Read 1
			else if(ReadState == 5){
                I2C1CON |= 0x08;                                    			// RCEN = 1, Enable data receive
            }
			else if(ReadState == 6){
				
				i = 0;
				do{
					Buffer[i] = I2C1RCV;                                        // Read Data
					I2C1CONbits.ACKDT = 0;                                      // ACKDT = 0, De Set Acknowledge bit (Acknowledge)
                    //SSP1CON2 &= ~0x20;                                        
					__delay_us(1);
					//SSP1CON2 |= 0x10;					 
                    I2C1CONbits.ACKEN = 1;                                      //Acknowledge Sequence Enable bit
					__delay_us(2000);
					//SSP1CON2 |= 0x08;		
                    I2C1CONbits.RCEN = 1;                                        
					__delay_us(2000);
				}while(++i < 64);
				//SSP1CON2 |= 0x20;                                             // ACKDT = 1, Set Acknowledge bit (Acknowledge)
				I2C1CONbits.ACKDT = 1;                                      
                __delay_us(2);
				I2C1CONbits.ACKEN = 1; 
                //SSP1CON2 |= 0x10;                                             // ACKEN = 1 	
				__delay_us(2);
				I2C1CONbits.RCEN = 0;
                //SSP1CON2 &= ~0x08; 
			}
			else if(ReadState == 7)I2C1CONbits.PEN = 1;                         // PEN = 1, Stop enable bit for I2C
			else{ReadState = 98; I2CFlag = 0;}                                  // Exit from loop
			ReadState++;                                                        // Next State
		}
	}
	// Return value
	if(ReadState != 99)db = 0;
	return db;
}
/* End Function PageRead */