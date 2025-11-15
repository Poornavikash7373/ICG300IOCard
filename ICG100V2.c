/****************************************************************************************************************************************/
/* General Purpose PLC																													*/
/* Designed by  - A.Ganesh Raja & Dinesh																								*/
/* Hardware     - 24FJ128GA308                                                                                                           */
/* Display      - 2 Line LCD Display, 16 LED's          																				*/
/* Version      - 1.0																													*/
/* Date Created - 27/09/2021																												*/
/* Last Updated - 27/09/2021		        		   																						*/
/* Features			 			  																										*/
/****************************************************************************************************************************************/



// PIC24FJ128GA308 Configuration Bit Settings

// CONFIG4
#pragma config DSWDTPS = DSWDTPS1F      // Deep Sleep Watchdog Timer Postscale Select bits (1:68719476736 (25.7 Days))
#pragma config DSWDTOSC = LPRC          // DSWDT Reference Clock Select (DSWDT uses LPRC as reference clock)
#pragma config DSBOREN = OFF            // Deep Sleep BOR Enable bit (DSBOR Disabled)
#pragma config DSWDTEN = OFF            // Deep Sleep Watchdog Timer Enable (DSWDT Disabled)
#pragma config DSSWEN = OFF             // DSEN Bit Enable (Deep Sleep operation is always disabled)

// CONFIG3
#pragma config WPFP = WPFP63            // Write Protection Flash Page Segment Boundary (Page 63 (0xFC00))
#pragma config VBTBOR = OFF             // VBAT BOR enable bit (VBAT BOR disabled)
#pragma config SOSCSEL = OFF            // SOSC Selection bits (Digital (SCLKI) mode)
#pragma config WDTWIN = PS25_0          // Watch Dog Timer Window Width (Watch Dog Timer Window Width is 25 percent)
#pragma config BOREN = OFF              // Brown-out Reset Enable (Brown-out Reset Disabled)
#pragma config WPDIS = WPDIS            // Segment Write Protection Disable (Disabled)
#pragma config WPCFG = WPCFGDIS         // Write Protect Configuration Page Select (Disabled)
#pragma config WPEND = WPENDMEM         // Segment Write Protection End Page Select (Write Protect from WPFP to the last page of memory)

// CONFIG2
#pragma config POSCMD = NONE            // Primary Oscillator Select (Primary Oscillator Disabled)
#pragma config BOREN1 = DIS             // BOR Override bit (BOR Disabled [When BOREN=0])
#pragma config IOL1WAY = OFF            // IOLOCK One-Way Set Enable bit (The IOLOCK bit can be set and cleared using the unlock sequence)
#pragma config OSCIOFCN = ON            // OSCO Pin Configuration (OSCO/CLKO/RC15 functions as port I/O (RC15))
#pragma config FCKSM = CSDCMD           // Clock Switching and Fail-Safe Clock Monitor Configuration bits (Clock switching and Fail-Safe Clock Monitor are disabled)
#pragma config FNOSC = FRCPLL           // Initial Oscillator Select (Fast RC Oscillator with PLL module (FRCPLL))
#pragma config ALTVREF = DLT_AV_DLT_CV  // Alternate VREF/CVREF Pins Selection bit (Voltage reference input, ADC =RA9/RA10 Comparator =RA9,RA10)
#pragma config IESO = OFF               // Internal External Switchover (Disabled)

// CONFIG1
#pragma config WDTPS = PS16384          // Watchdog Timer Postscaler Select (1:16,384)
#pragma config FWPSA = PR128            // WDT Prescaler Ratio Select (1:128)
#pragma config FWDTEN = WDT_SW          // Watchdog Timer Enable (WDT controlled with the SWDTEN bit)
#pragma config WINDIS = OFF             // Windowed WDT Disable (Standard Watchdog Timer)
#pragma config ICS = PGx1               // Emulator Pin Placement Select bits (Emulator functions are shared with PGEC1/PGED1)
#pragma config LPCFG = OFF              // Low power regulator control (Disabled)
#pragma config GWRP = OFF               // General Segment Write Protect (Disabled)
#pragma config GCP = OFF                // General Segment Code Protect (Code protection is disabled)
#pragma config JTAGEN = OFF             // JTAG Port Enable (Disabled)


#include "ICG100V2.h"

/* EEPROM data layout Begins*/

/* EEPROM data layout Ends*/

/* Variables in RAM */

/* Variables that can be read by a RS485 master*/
RS485SlaveVariables SlaveVar;
//UINT16 Analog[16],DI,Outputs,ADCVal[16],Inputs;           

UINT16 RS485RcvCounter, RS485RcvCount;
BYTE R485MsgStatus, RS485RcvBuf[700];

UINT16 ADCCounter, TempInputs, PrevInputs, InputChangeCounter[16],IntChangeCntr;
/* End Variables read by external RS485 master */


void Initialize_Processor(void);
void UpdateDigital(void);
void CalculateValues(void);
void SetOutputs(void);
void HandleRS485Msg(void);
void EnableADC(void) ;
void EnableRS485(void);
void EnableInterrupts(void); 
void UpdateAnalog(void);

/* End of the Function Declaration */
BYTE const ADCChannel[16] = {15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,0};

int main(void) {
    Initialize_Processor();
    while(1){
        #if (C_IOCard == 0)
        CalculateValues();
        #elif (C_IOCard == 1)
        UpdateDigital();
        #else
        SetOutputs();
        #endif
//        HandleRS485Msg();
        HandleRS485MsgGSVProtocol();
    }
    return 0;
}

/* Function SetOutputs() - Sets output relays and triggers a change response to server */
void SetOutputs(void) 
{
    // code here to output relays
    if (Bit_test(SlaveVar.Outputs, 0))PORTB |= 0x0001;
    else PORTB &= ~0x0001;
    if (Bit_test(SlaveVar.Outputs, 1))PORTB |= 0x0002;
    else PORTB &= ~0x0002;
    if (Bit_test(SlaveVar.Outputs, 2))PORTB |= 0x0004;
    else PORTB &= ~0x0004;
    if (Bit_test(SlaveVar.Outputs, 3))PORTB |= 0x0008;
    else PORTB &= ~0x0008;
    if (Bit_test(SlaveVar.Outputs, 4))PORTB |= 0x0010;
    else PORTB &= ~0x0010;
    if (Bit_test(SlaveVar.Outputs, 5))PORTB |= 0x0020;
    else PORTB &= ~0x0020;
    if (Bit_test(SlaveVar.Outputs, 6))PORTB |= 0x0040;
    else PORTB &= ~0x0040;
    if (Bit_test(SlaveVar.Outputs, 7))PORTB |= 0x0080;
    else PORTB &= ~0x0080;
    if (Bit_test(SlaveVar.Outputs, 8))PORTB |= 0x0100;
    else PORTB &= ~0x0100;
    if (Bit_test(SlaveVar.Outputs, 9))PORTB |= 0x0200;
    else PORTB &= ~0x0200;
    if (Bit_test(SlaveVar.Outputs, 10))PORTB |= 0x0400;
    else PORTB &= ~0x0400;
    if (Bit_test(SlaveVar.Outputs, 11))PORTB |= 0x0800;
    else PORTB &= ~0x0800;
    if (Bit_test(SlaveVar.Outputs, 12))PORTB |= 0x1000;
    else PORTB &= ~0x1000;
    if (Bit_test(SlaveVar.Outputs, 13))PORTB |= 0x2000;
    else PORTB &= ~0x2000;
    if (Bit_test(SlaveVar.Outputs, 14))PORTB |= 0x4000;
    else PORTB &= ~0x4000;
    if (Bit_test(SlaveVar.Outputs, 15))PORTB |= 0x8000;
    else PORTB &= ~0x8000;
}
/* End Function SetOutputs() */

void CalculateValues(void)
{
    BYTE i;
    i = 0;
    do{
        SlaveVar.Analog[i] = (float)SlaveVar.ADCVal[i]; 
    }while(++i < 16);
}

void UpdateDigital(void)
{
    SlaveVar.DI = SlaveVar.Inputs;    
}

/* Initialize_Processor() - Config the Controller */
void Initialize_Processor() 
{
    // Clock Configurations
    CLKDIV = 0b0000000000000000;                                                // Setting Fosc = 8*4(PLL)	- 32MHz
    // Analog Channels
    ANSA = 0b0000000000000000;
    #if (C_IOCard == 0)
    ANSB = 0b1111111111111111;
    #else
    ANSB = 0b0000000000000000;
    #endif
    ANSD = 0b0000000000000000;                                                  // All Digital
    ANSE = 0b0000000000000000;                                                  // All Digital
    ANSG = 0b0000000000000000;                                                  // All Digital
    // Configure Input Output Ports		
    TRISA = 0b0000000000000000;
    #if (C_IOCard == 2)
    TRISB = 0b0000000000000000;                                                 // Analog i/p and PGEC and PGED
    #else
    TRISB = 0b1111111111111111;                                                 // Analog i/p and PGEC and PGED
    #endif
    TRISC = 0b0000000000000000;
    TRISD = 0b0000000000001000;                                                 // Digital i/p
    TRISE = 0b0000000000000000;                                                 // Relay output
    TRISF = 0b0000000000000000;
    TRISG = 0b0000000000000000;                                                 //Rx pin for UART and RS485
    PORTA = PORTB = PORTC = PORTD = PORTE = PORTF = PORTG = 0X0000;
    LATA  = LATB  = LATC  = LATD  = LATE  = LATF  = LATG  = 0X0000;

    RPINR19 = 0x0016;                                                           // UART 2 - RS485
    RPOR12  = 0x0005;
    
    RS485_Enable    = 0;
    // Configure Timers
    TMR1            = CLEAR;                                                    // 1ms once interrupt @ 2
    T1CONbits.TON   = SET;
    T1CONbits.TCKPS = SET;                                                      //Prescalar 1:8
    PR1             = 2000;
    EnableADC();                                                                // Configure ADC
    EnableRS485();
    EnableInterrupts();
}
/* End Function Initialize_Processor() */

/* Function EnableADC() - Enable the ADC Function*/
void EnableADC(void) 
{
    AD1CON1 = 0b1000010001110000;                                               // A/D enabled, Manual Sampling
    AD1CON2 = 0b0000100000000000;                                               // Straight Samples
    AD1CON3 = 0b0000111100011111;                                               // Sampling and Conversion speeds
    AD1CON4 = 0x0000;                                                           // One word buffer
    AD1CON5 = 0b0000000000000000;                                               // Legacy Mode - Enough for us in this product
    AD1CHS  = 0x0000;                                                            // Points to AN0
    ANCFG   = 0x0000;                                                             // Bandgap not selected
}
/* End Function EnableADC() */

/* Function EnableRS485() - Initializes the port bits and uart for rs485 communication */
void EnableRS485(void)
{
    //Serial Communication
    U2MODE = 0b1000100000000000;                                                // BRGH=0,No Parity
    U2STA  = 0b0000010000000000;                                                 // Normal Receive - TX Enable
    U2BRG  = 103;                                                                //FOsc=32Mhz, FCY=FOSC / 2, 9600 baud    
}
/* End function EnableRS485()*/

/* Function EnableInterrupt() - Enable Interrupt */
void EnableInterrupts(void) 
{
    IEC1bits.U2RXIE = SET;                                                      // UART 2 RX Interrupt Enable
    IEC0bits.T1IE   = SET;                                                        // Timer 1 Interrupt Enable
    INTCON1         = 0x0000;                                                           // PEIE
}
/* End Function EnableInterrupt() */

/* Function _T1Interrupt() - Handles Timer Interrupt */
void _ISR _T1Interrupt(void)                                                    // 16M/2/1/8000 = 1000 Interrupts per second
{
    UINT16 i;
    IFS0bits.T1IF = CLEAR;
	// Find Flow from pulse inputs
	TempInputs = PORTB & 0xFFFF;                                                    // 1 to 0 transition
    
    #if(C_DIType == 1)
    i = 0;
    do{  
        if(Bit_test(TempInputs, i) != Bit_test(PrevInputs, i)){
            InputChangeCounter[i] = 0;
        }
    }while(++i < 16);
    
    PrevInputs = TempInputs;
    #else
    SlaveVar.Inputs = TempInputs;
    #endif
	UpdateAnalog();                                                             // All analog parameters

    
    if(++RS485RcvCounter > C_Rcv35Time){
        RS485RcvCounter = C_Rcv35Time+1;
//        U2MODEbits.UARTEN = 1;
    }
    
    if(++IntChangeCntr > 999){
        #if(C_DIType == 1)
        SlaveVar.Inputs = 0xffff;
        i = 0;
        do{
            if(++InputChangeCounter[i] > 4){
                Bit_Clear(&SlaveVar.Inputs,i);
                InputChangeCounter[i] = 4;
            }
        }while(++i < 16);
        #endif
        IntChangeCntr = 0;
    }
    
//    if(RS485RcvCounter == C_Rcv35Time){
//        U2MODEbits.UARTEN = 0;
//    }
}
/* END Function _T1Interrupt() */

/* Function _U2RXInterrupt() - Handles UART1 Interrupt( GSM modem ) */
void _ISR _U2RXInterrupt(void)
{
    UINT16 T16;    
    IFS1bits.U2RXIF = CLEAR;                                                    // Interrupt Cleared
    T16 = U2STA;                                                                // Read Status bits                                                          // Have to read to clear flags
	if(T16 & 0x0006){
        T16 = U2RXREG;
        U2STA &= ~0x0002; 
    }                         // If FERR bit or OERR bit is set
	else{
        T16 = U2RXREG;
        if(RS485RcvCounter > C_Rcv35Time){                                      // 3.5 char message space present
            R485MsgStatus = SET;                                                // Receive message
            RS485RcvCount = CLEAR;                                              // Initialize buffer pointer
        }
        if(R485MsgStatus == SET){                                               // Message receive in progress
			if(RS485RcvCount < 500){                                            // Message can be accomodated in buffer
				RS485RcvBuf[RS485RcvCount++] = T16;                             // Store byte in message array
			}
			else R485MsgStatus = CLEAR;                                         // Message overflow
		}
        RS485RcvCounter = CLEAR;
    }
}
/* END Function _U2RXInterrupt() */




/* Function UpdateAnalog() - Updates all analog values */
void UpdateAnalog(void)
{	
    UINT16 T16;
    BYTE i;
	i    = ADCChannel[ADCCounter];
    T16  = ADC(i);                                        		   
    SlaveVar.ADCVal[ADCCounter]     = (UINT16)T16;
    
	if(++ADCCounter > 15)ADCCounter = 0;
}
/* End Function UpdateAnalog() */

void HandleRS485MsgGSVProtocol(void){
    /* 1 2 3 - AI card
     * 11 12 13 - DI card
     * 21 22 23 - AO card
     * 31 32 33 - DO card
     * */
    BYTE LengthToSend = 0;
    UINT16_VAL CRC;
    UINT16 T16;
    
    if(R485MsgStatus == 1){
        if(RS485RcvCount > 1){
            if(RS485RcvBuf[0] == C_SlaveID){
                if(RS485RcvBuf[0] < 3){                                                 //AI cards
                    memcpy(RS485RcvBuf, &SlaveVar.Analog, 64);
                    LengthToSend = 64;
                }

                else if(RS485RcvBuf[0] == 3){
                    memcpy(RS485RcvBuf, &SlaveVar.Analog, 64);
                    LengthToSend = 64;
                }

                else if(RS485RcvBuf[0] < 13){                                           //DI cards
                    memcpy(RS485RcvBuf, &SlaveVar.DI, 2);
                    RS485RcvBuf[2] = 0;
                    LengthToSend = 3;
                }

                else if(RS485RcvBuf[0] == 13){
                    memcpy(RS485RcvBuf, &SlaveVar.DI, 2);
                    LengthToSend = 2;
                }

                else if(RS485RcvBuf[0] < 23){                                           //AO cards

                }

                else if(RS485RcvBuf[0] == 23){

                }

                else if(RS485RcvBuf[0] <= 33){                                           //DO cards
                    CRC.byte.LB = RS485RcvBuf[4];
                    CRC.byte.HB = RS485RcvBuf[5];
                    T16 = CalcCRC(&RS485RcvBuf[0],4);
                    if(CRC.Val == T16){                                         // CRC check
                        memcpy(&SlaveVar.Outputs, &RS485RcvBuf[1], 3);
                        RS485RcvBuf[0] = C_SlaveID;
                        LengthToSend = 1;    
                    }
                }

    //            else if(RS485RcvBuf[0] == 33){
    //                CRC.byte.LB = RS485RcvBuf[4];
    //                CRC.byte.HB = RS485RcvBuf[5];
    //                T16 = CalcCRC(RS485RcvBuf,6);
    //                if(CRC.Val == T16){                                         // CRC check
    //                    memcpy(SlaveVar.Outputs, &RS485RcvBuf[1], 3);
    //                    RS485RcvBuf[0] = C_SlaveID;
    //                    LengthToSend = 1;    
    //                }
    //            }

                else{

                }
                
            }
            R485MsgStatus = 0;
        }
        
        CRC.Val = CLEAR;
        CRC.Val = CalcCRC(RS485RcvBuf,LengthToSend);
        RS485RcvBuf[LengthToSend++] = CRC.byte.LB; 
        RS485RcvBuf[LengthToSend++] = CRC.byte.HB; 
        
//        RS485_Enable = 1;
//        SendData_UART2_24Series(RS485RcvBuf,LengthToSend);                             // RS485 Data Send 
//        RS485_Enable = 0;
        
    }
}



/* Function HandleRS485Msg() - Handle the msg from the master device */
void HandleRS485Msg(void)
{
    BYTE i;
    UINT16 T16, StAddress, Length;
    UINT16_VAL CRC, Addr, Len, ParamData;
    BYTE *fPtr;
    
    if((R485MsgStatus == 1)){
        if(RS485RcvBuf[0] == C_SlaveID){                                                // Check the Device Salve ID
            if(RS485RcvCount > 7){
                if((RS485RcvBuf[1] == 0x03)||(RS485RcvBuf[1] == 0x06)){         // Check Read and Write Function is Rcved
                    CRC.byte.LB = RS485RcvBuf[6];
                    CRC.byte.HB = RS485RcvBuf[7];
                    T16 = CalcCRC(RS485RcvBuf,6);
                    if(CRC.Val == T16){                                         // CRC check
                        R485MsgStatus = C_MsgRcved;
                    }
                    else {
                        R485MsgStatus = CLEAR;
                    }
                }
                else{
                    R485MsgStatus = RS485RcvCount = CLEAR;
                }
            }
        }
        else{
            R485MsgStatus = RS485RcvCount = CLEAR;
        }
    }
    if(R485MsgStatus == C_MsgRcved){
        Addr.byte.HB = RS485RcvBuf[2];
        Addr.byte.LB = RS485RcvBuf[3];
        StAddress = Addr.Val;
        Len.byte.HB = RS485RcvBuf[4];
        Len.byte.LB = RS485RcvBuf[5];
        Length = Len.Val;
        if(RS485RcvBuf[1] == 0x03){         
            RS485RcvBuf[2] = Length * 2;
            i = 3;
            if(StAddress < 0x1000){                                             // RAM Variables
                fPtr = (BYTE *)&SlaveVar.Analog[0];
				StAddress*=2;
                fPtr += StAddress;
                do{
                    RS485RcvBuf[i++] = fPtr[1]; 
                    RS485RcvBuf[i++] = fPtr[0];  
                    fPtr++;
                    fPtr++;
                }while(--Length);
            }
            else if(StAddress >= 0x1000){                                       // ROM Variables
				
            }
            CRC.Val = CLEAR;
            CRC.Val = CalcCRC(RS485RcvBuf,i);
            RS485RcvBuf[i++] = CRC.byte.LB; 
            RS485RcvBuf[i++] = CRC.byte.HB; 
            RS485_Enable = 1;
            SendData_UART2_24Series(RS485RcvBuf,i);                             // RS485 Data Send 
            RS485_Enable = 0;
        }
        else if(RS485RcvBuf[1] == 0x06){
            if(StAddress < 0x1000){
                fPtr = (BYTE *)&SlaveVar.Analog[0];
                StAddress *= 2;
                fPtr += StAddress;
                ParamData.byte.HB = RS485RcvBuf[4];
                ParamData.byte.LB = RS485RcvBuf[5];
                fPtr[0] = ParamData.byte.LB;
                fPtr[1] = ParamData.byte.HB;
                CRC.Val = CalcCRC(RS485RcvBuf,6);
                RS485RcvBuf[6] = CRC.byte.LB; 
                RS485RcvBuf[7] = CRC.byte.HB; 
                RS485_Enable = 1;
                SendData_UART2_24Series(RS485RcvBuf,8);                         // RS485 Data Send 
                RS485_Enable = 0;
                
            }
            else if(StAddress >= 0x1000){
                
            }
        }
        R485MsgStatus = RS485RcvCount = CLEAR;
    }
}
/* End Function HandleRS485Msg() */


