/****************************************************************************************************************************************/
/* General Purpose PLC																													*/
/* Designed by  - A.Ganesh Raja & Dinesh																								*/
/* Hardware     - 24FJ64GA308                                                                                                           */
/* Display      - 2 Line LCD Display, 16 LED's          																				*/
/* Version      - 2.0																													*/
/* Date Created - 29/6/2018																												*/
/* Last Updated - 22/4/2019		        		   																						*/
/* Features			 			  																										*/
/*	1. Analog: 4-20mA input 4 nos																										*/
/*	2. Digital Inputs/Outputs: 8 nos each																								*/
/*	3. RTC, EEPROM, Additional flash																									*/
/*  4. Isolated RS485/MODBUS for interfacing additional devices - 100 Words Maximum														*/
/*  5. 2 Line 16 Chr LCD display																										*/
/*  6. GSM/GPRS Modem for communication to server and cell phones																		*/
/*  7. Remote monitoring of Analog and Digital Inputs/Outputs - Outputs can be remotely turned ON										*/
/****************************************************************************************************************************************/
/****************************************************************************************************************************************/
/* APPLICATION ID - 1 (Sump Automation)                                                                                                 */
/* Version        - 2.2	                                                                                                            */
/* Date Created   - 27/12/2019																											*/
/* Last Updated   - 27/12/2019		        		   																					*/
/* Input/Outputs                                                                                                                        */                                                                                                                                      
/*  1. Analog Inputs   : 8 - 3 in use ( Level , Battery Voltage, AC Voltage )                                                           */
/*                         - 5 Spare                                                                                                    */ 
/*                                                                                                                                      */                                                                                                                                                                                      
/*  2. Digital Inputs  : 8 - 7 in use ( Level Low Channel, Level High Channel,Pump#1 Feedback, Pump#2 Feedback,                         */
/*                                      Valve Open Feedback, Valve Close Feedback, Auto/Manual Switch )                                 */                                                                                                                                                                                      
/*                         - 1 Spare                                                                                                    */
/*                                                                                                                                      */                                                                                                                                                                                      
/*  3. Digital Outputs : 8 - 5 in use ( Hooter, Pump#1, Pump#2, Valve ON, Valve OFF )                                                   */
/*                         - 3 Spare                                                                                                    */
/*                                                                                                                                      */   
/*  Note : All I/O's are configurable using Programming parameters                                                                      */  
/*                                                                                                                                      */
/*  Objectives:                                                                                                                         */
/*  1.	Measure Level and volume in sump.                                                                                               */ 
/*  2.	Measure AC Voltage and Battery voltage to find power status of site                                                             */
/*  3.	Run Pump automatically with a set target of Pump Run Hours / day accounting for any power failure                               */
/*  4.	Remote monitor / control the pumps. Configure site remotely for style of operation                                              */
/*  5.	Manual mode for local control overriding the auto features                                                                      */
/*                                                                                                                                      */
/*  Working Logic:                                                                                                                      */                                                                                            
/*  There are 4 preset time windows which can be used to run the pumps. This means the pumps can be switched on / off in the morning,   */
/*  evening, night or as per the user choice. Further user can program a total run time for a day.                                      */ 
/*  Pumps are switched ON if they fall within the time window,                                                                          */ 
/*  AC power is available and there is enough water in the sump (Level > Low Level).                                                    */ 
/*  There are a set of alarms and errors defined which can be used to switch off the pumps if desired.                                  */ 
/*  The pumps run for the programmed run hours per day and then stop.                                                                   */
/*  The pump run hours are reset at mid night for the next day operation.                                                               */
/*                                                                                                                                      */
/*  The inlet to the sumps are controlled by a motorized ON/Off valve.                                                                  */
/*  This valve is shutoff when the high level is reached to prevent overflow of the sump.                                               */ 
/*  This valve is opened again after a preset level (below the high level is reached) to prevent repeated ON/OFF condition.             */
/*                                                                                                                                      */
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

// Normal ICG100 Layout Begins 

/* EEPROM data layout */
// Timers / Setpoints
// (0)0x00:Analog0 SPL, 			(1)0x02:Analog0 SPH,			(2)0x04:Analog0 SPLL,			(3)0x06:Analog0 SPHH,
// (4)0x08:Analog1 SPL,	 			(5)0x0a:Analog1 SPH 			(6)0x0c:Analog1 SPLL	 		(7)0x0e:Analog1 SPHH,
// (8)0x10:Analog2 SPL, 			(9)0x12:Analog2 SPH,			(10)0x14:Analog2 SPLL, 			(11)0x16:Analog2 SPHH,
// (12)0x18:Analog3 SPL,	 		(13)0x1a:Analog3 SPH, 			(14)0x1c:Analog3 SPLL, 			(15)0x1e:Analog3 SPHH,
// (16)0x20:Analog4 SPL,	 		(17)0x22:Analog4 SPH, 			(18)0x24:Analog4 SPLL, 			(19)0x26:Analog4 SPHH,
// (20)0x28:Analog5 SPL,	 		(21)0x2a:Analog5 SPH, 			(22)0x2c:Analog5 SPLL, 			(23)0x2e:Analog5 SPHH,
// (24)0x30:Analog6 SPL,	 		(25)0x32:Analog6 SPH, 			(26)0x34:Analog6 SPLL, 			(27)0x36:Analog6 SPHH,
// (28)0x38:Analog7 SPL,	 		(29)0x3a:Analog7 SPH, 			(30)0x3c:Analog7 SPLL, 			(31)0x3e:Analog7 SPHH,
// (32)0x40:An#0 SPOut/Mode,		(33)0x42:An#1 SPOut/Mode,		(34)0x44:An#2 SPOut/Mode,		(35)0x46:An#3 SPOut/Mode
// (36)0x48:An#4 SPOut/Mode,		(37)0x4a:An#5 SPOut/Mode,		(38)0x4c:An#6 SPOut/Mode,		(39)0x4e:An#7 SPOut/Mode
// (40)0x50:An#0 AlmOut/Mode,		(41)0x52:An#1 AlmOut/Mode, 		(42)0x54:An#2 AlmOut/Mode,		(43)0x56:An#3 AlmOut/Mode,
// (44)0x58:An#4 AlmOut/Mode,		(45)0x5a:An#5 AlmOut/Mode, 		(46)0x5c:An#6 AlmOut/Mode,		(47)0x5e:An#7 AlmOut/Mode,
// (48)0x60:RF#0 SPL, 				(49)0x62:RF#0 SPH,		 		(50)0x64:RF#1 SPL,				(51)0x66:RF#1 SPH,
// (52)0x68:RF#2 SPL,				(53)0x6a:RF#2 SPH,				(54)0x6c:RF#3 SPL,				(55)0x6e:RF#3 SPH,
// (56)0x70:RF#4 SPL,				(57)0x72:RF#4 SPH,		 		(58)0x74:RF#5 SPL,				(59)0x76:RF#5 SPH,
// (60)0x78:RF#6 SPL,				(61)0x7a:RF#6 SPH,				(62)0x7c:RF#7 SPL,				(63)0x7e:RF#7 SPH,
// (64)0x80:RFSPMode#0/Relay		(65)0x82:RFSPMode#1/Relay		(66)0x84:RFSPMode#2/Relay		(67)0x86:RFSPMode#3/Relay
// (68)0x88:RFSPMode#4/Relay		(69)0x8a:RFSPMode#5/Relay		(70)0x8c:RFSPMode#6/Relay		(71)0x8e:RFSPMode#7/Relay
// (72)0x90:AnalogChannels          (73)0x92:ConfFlowChan(DigMSB/An)(74)0x94:SystemSettings			(75)0x96:Log Interval
// (76)0x98:Com.Interval			(77)0x9a:SMS Interval	    	(78)0x9c:RS485 SlaveID	        (79)0x9e:Brightness

// System Settings: .0:RS485 Master,         .1:Reserved,                      .2:Reserved,         .3: TimeUpdateFrmServer, .4: TimeUpdateFrmModem,
//					.5-AlternateGPRSSetting, .6:Enable the diagnostic screen,  .7-15:Reserved

// User Parameters Setting
// (80)0xa0:AN#0 4mA Value			(81)0xa2:AN#0 20mA Value		(82)0xa4:AN#1 4mA Value			(83)0xa6:AN#1 20mA Value
// (84)0xa8:AN#2 4mA Value			(85)0xaa:AN#2 20mA Value		(86)0xac:AN#3 4mA Value			(87)0xae:AN#3 20mA Value
// (88)0xb0:AN#4 4mA Value			(89)0xb2:AN#4 20mA Value		(90)0xb4:AN#5 4mA Value			(91)0xb6:AN#5 20mA Value
// (92)0xb8:AN#6 4mA Value			(93)0xba:AN#6 20mA Value		(94)0xbc:AN#7 4mA Value			(95)0xbe:AN#7 20mA Value
// (96)0xc0:Fl.K#0					(97)0xc2:Fl.K#1					(98)0xc4:Fl.K#2					(99)0xc6:Fl.K#3
// (100)0xc8:Fl.K#4					(101)0xca:Fl.K#5				(102)0xcc:Fl.K#6				(103)0xce:Fl.K#7
// (104)0xd0:Dig.Fl.KUnits(l/p or p/Lt) 2bits per channel (00:P/m3, 01:P/Lt, 10:L/p, 11:m3/p)
// (105)0xd2:AnalogDP(2bits each)	(106)0xd4:RFDP(2 bits each)	    (107)0xd6:TFDP(2 bits each)
// (108)0xd8:AnalogFlowKUnits 2 bits per channel (00:/Hr, 01:/min, 1X:/sec)
// (109)0xda:Reserved        		(110)0xdc:RemoteRelayControl	(111)0xde:VERSION DETAILS

// Analog Calibration
// (112)0xe0:AN#0 Clb 4mA			(113)0xe2:AN#0 Clb 20mA			(114)0xe4:AN#1 Clb 4mA			(115)0xe6:AN#1 Clb 20mA
// (116)0xe8:AN#2 Clb 4mA			(117)0xea:AN#2 Clb 20mA			(118)0xec:AN#3 Clb 4mA			(119)0xee:AN#3 Clb 20mA
// (120)0xf0:AN#4 Clb 4mA			(121)0xf2:AN#4 Clb 20mA			(122)0xf4:AN#5 Clb 4mA			(123)0xf6:AN#5 Clb 20mA
// (124)0xf8:AN#6 Clb 4mA			(125)0xfa:AN#6 Clb 20mA			(126)0xfc:AN#7 Clb 4mA			(127)0xfe:AN#7 Clb 20mA

// User Title and Units Settings
// (128)0x100-103:Title#0			(129)0x104-107:Units#0			(130)0x108-10b:Title#1			(131)0x10c-10f:Units#1
// (132)0x110-113:Title#2			(133)0x114-117:Units#2			(134)0x118-11b:Title#3			(135)0x11c-11f:Units#3
// (136)0x120-123:Title#4			(137)0x124-127:Units#4			(138)0x128-12b:Title#5			(139)0x12c-12f:Units#5
// (140)0x130-133:Title#6			(141)0x134-137:Units#6			(142)0x138-13b:Title#7			(143)0x13c-13f:Units#7
// (144)0x140-143:Fl.Title#0		(145)0x144-147:Fl.Units#0		(146)0x148-14b:Fl.Title#1		(147)0x14c-14f:Fl.Units#1
// (148)0x150-153:Fl.Title#2		(149)0x154-157:Fl.Units#2		(150)0x158-15b:Fl.Title#3		(151)0x15c-15f:Fl.Units#3
// (152)0x160-163:Fl.Title#4		(153)0x164-167:Fl.Units#4		(154)0x168-16b:Fl.Title#5		(155)0x16c-16f:Fl.Units#5
// (156)0x170-173:Fl.Title#6		(157)0x174-177:Fl.Units#6		(158)0x178-17b:Fl.Title#7		(159)0x17c-17f:Fl.Units#7
// (160)0x180-183:RS485.Title#0		(161)0x184-187:RS485.Units#0	(162)0x188-18b:RS485.Title#1	(163)0x18c-18f:RS485.Units#1
//	...
// (356)0x490-493:RS485.Title#98	(357)0x494-497:RS485.Units#98	(358)0x498-49b:RS485.Title#99	(359)0x49c-49f:RS485.Units#99

// Analog Sensor ID's
// (360)0x4a0-4a3:An#0 SID			(361)0x4a4-4a7:An#1 SID			(362)0x4a8-4ab:An#2 SID			(363)0x4ac-4af:An#3 SID
// (364)0x4b0-4b3:An#4 SID			(365)0x4b4-4b7:An#5 SID			(366)0x4b8-4bb:An#6 SID			(367)0x4bc-4bf:An#7 SID
// Flow Sensor ID's
// (368)0x4c0-4c3:Fl#0 SID			(369)0x4c4-4c7:Fl#1 SID			(370)0x4c8-4cb:Fl#2 SID			(371)0x4cc-4cf:Fl#3 SID
// (372)0x4d0-4d3:Fl#4 SID			(373)0x4d4-4d7:Fl#5 SID			(374)0x4d8-4db:Fl#6 SID			(375)0x4dc-4df:Fl#7 SID
// RS 485 Sensor ID's (100 Parameters Max)
// (376)0x4e0-4e3:RS.#0 SID			(377)0x4e4-4e7:RS.#1 SID		(378)0x4e8-4eb:RS.#2 SID		(379)0x4ec-4ef:RS.#3 SID
// ...
// (472)0x660-663:RS.#96 SID		(473)0x664-667:RS.#97 SID		(474)0x668-66b:RS.#98 SID		(475)0x66e-66f:RS.#99 SID

// Metrics
// Analog// 35.167.187.17 1883
// (476)0x670-671:An#0 Metric		(477)0x672-673:An#1 Metric		(478)0x674-675:An#2 Metric		(479)0x676-677:An#3 Metric
// (480)0x678-679:An#4 Metric		(481)0x67a-67b:An#5 Metric		(482)0x67c-67d:An#6 Metric		(483)0x67e-67f:An#7 Metric
// Flow
// (484)0x680-681:Fl#0 Metric		(485)0x682-683:Fl#1 Metric		(486)0x684-685:Fl#2 Metric		(487)0x686-687:Fl#3 Metric
// (488)0x688-689:Fl#4 Metric		(489)0x68a-68b:Fl#5 Metric		(490)0x68c-68d:Fl#6 Metric		(491)0x68e-68f:Fl#7 Metric
// RS485
// (492)0x690-691:RS#0 Metric		(493)0x692-693:RS#1 Metric		(494)0x694-695:RS#2 Metric		(495)0x696-697:RS#3 Metric
// ...
// (588)0x750-751:RS#96 Metric		(589)0x752-753:RS#97 Metric		(590)0x754-755:RS#98 Metric		(591)0x756-757:RS#99 Metric


// RS 485 Queries - 20 Max
// (592)0x758-75b: Query#0:	SlaveID#0(1byte) St.Address#0(2Bytes), Length#0(1 Byte)
// (593)0x75c-75f: Query#1:	SlaveID#1(1byte) St.Address#1(2Bytes), Length#1(1 Byte)
// ...
// (611)0x7a4-7a7: Query#19:SlaveID#19(1Byte) St.Address#19(2Bytes), Length#19(1 Byte)

// RS485 Input Datatype/DP: .0-.1:DP(2bits), .2-.7:Input Data Type (6bits)
// Input Data Type: 0:UINT16(MSB LSB), 1:SINT16(MSB LSB), 2:UINT32(MSB LSB), 3:SINT32(MSB LSB), 4:float(MSB LSB,
//					5:UINT16(LSB MSB), 6:SINT16(LSB MSB), 7:UINT32(LSB MSB), 8:SINT32(LSB MSB), 9:float(LSB MSB)
//					10:Double float(MSB LSB), 11:Double float(LSB MSB)
// (612)0x7a8-7a9:InDataType/DP#0(LSB),#1(MSB), (613)0x7aa-7ab:InDataType/DP#2(LSB),#3(MSB)
// ...
// (660)0x808-809:InDataType/DP#96,#97			(661)0x80a-80b:InDataType/DP#98,#99
// 662 - 711: 0x80c-0x86f: Reserved...

// Communication Parameters
// (712)0x870-873:UnitID			(713)0x874-877:IPAddr#0			(714)0x878-87b:IPAddr#1			(715)0x87c-87f:Port#0
// (716)0x880-883:Port#1			(717)0x884-887:SIM#1,SIM#0		(718)0x888-88b:PeriodicSMSConfig(719)0x88c-88f:RTU Mode
// Phone
// (720)0x890-89F:Phone#0			(721)0x8a0-8aF:Phone#1			(722)0x8b0-8bF:Phone#2			(723)0x8c0-8cF:Phone#3
// (724)0x8d0-8dF:Phone#4			(725)0x8e0-8eF:Phone#5			(726)0x8f0-8fF:Phone#6			(727)0x900-90F:Phone#7
// (728)0x910-91F:Phone#8			(729)0x920-92F:Phone#9
// APN
// (730)930-93F:APN#0
// (731)940-94F:APN#1
//Domain
// (732)950-95F: Domain#1
// (733)960-96F: Domain#2
// Site Details
// (734)970-97F:Site Details
//// MQTT Topic
// (735)980-98F: Topic#1
// (736)990-99F: Topic#2
// (737)9a0-9aF: Topic#3
// (738)9b0-9bF: Topic#4
// (739)9c0-9cF: Topic#5
// (740)9d0-9dF: Mqtt Username
// (741)9e0-9eF: Mqtt Password
// Alarm messages Configuration
// (742)9f0-9f3: Alarm Enabled for SMS. To compare Alarms[0] to Alarms[3]
// (743)9f4-9f7: Alarm Enabled for SMS. To compare Alarms[4] to Alarms[7]
// (744)9f8-9fb: Periodic Snap shot metric activation config 1     
// (745)9fc-9fF: Periodic Snap shot metric activation config 2
// (746)a00-a0F: Alarm Msg#1
// (747)a10-a1F: Alarm Msg#2
// (748)a20-a2F: Alarm Msg#3
// .
// .
// .
// (809)df0-dff: Alarm Msg#64
// (810)e00-e03: Alarm that need to be sent to server Alarms[0] to Alarms[3]
// (811)e04-e07: Alarm that need to be sent to server Alarms[4] to Alarms[7]
// (812)e08-e0b: Periodic SMS Config#1 for RS485 Metrics
// (813)e0c-e0f: Periodic SMS Config#2 for RS485 Metrics
// (814) SetRTC
// (815) EraseRecord
// (816) Set TF#1
// (817) Set TF#2
// (818) Set TF#3
// (819) Set TF#4
// (820) Set TF#5
// (821) Set TF#6
// (822) Set TF#7
// (823) Set TF#8
// (824) Enter Modem Cmds
// Power Fail
// 0xF00:Power
/* End EEPROM layout */

/* Analog Inputs */
// AN0:Reserved...,			AN1:Reserved...             AN2:Reserved...,			AN3:Reserved...,
// AN4:Reserved...,			AN5:Not Available,			AN6:Reserved...,			AN7:Analog#7,
// AN8:Analog#6,			AN9:Analog#5...,			AN10:Analog#4..,			AN11:Analog#3...,
// AN12:Analog#2...,		AN13:Analog#1...,			AN14:Analog#0,

/* LED Positions */
// Switched by RE4
// 0:Relay8, 		1:Relay7,		2:Relay6, 		3:Relay5
// 4:Relay4,		5:Relay3,		6:Relay2,		7:Relay1
// Switched by RE5
// 0:Timer,			1:Warning,		2:Alarm,		3:Power ON
// 4:Modem Error,	5:ModemOn,		6:Network,		7:Signal

/* Input and Output Definitions */
// Inputs	 Function
//  0: RD15 - I/p#0
//  1: RD14 - I/p#1
//  2. RD13 - I/p#2
//  3. RD12 - I/p#3
//  4. RD8  - I/p#4
//  5. RD9  - I/p#5
//  6. RD10 - I/p#6
//  7. RD11 - I/p#7

/* PeriodicSMSConfig */
// 16 bit variable each bit is corresponding to the each channel. LSB Analog Channel and MSB Digital Channel

/* DefinedSMSAlarms - 64 bit number stored as 2 32 bit numbers. Each bit corresponds to a alarm that will trigger a SMS */
// 64 bit variable stored as 8 byte array each bit is corresponding to an alarm

/* DefinedServerAlarms - 64 bit number stored as 2 32 bit numbers. Each bit corresponds to a alarm that will be sent to the server */
// 64 bit variable stored as 8 byte array each bit is corresponding to an alarm

// Local Outputs (8 Nos)
//  0. RE8 - O/p#0
//  1. RE7 - O/p#1
//  2. RE6 - O/p#2
//  3. RE5 - O/p#3
//  4. RE4 - O/p#4
//  5. RE3 - O/p#5
//  6. RE2 - O/p#6
//  7. RE1 - O/p#7

/* Alarm Flags Position

// General Alarms / Messages
// 0 - AN0 Alarm	(0.0)
// 1 - AN1 Alarm	(0.1)
// 2 - AN2 Alarm	(0.2)
// 3 - AN3 Alarm	(0.3)
// 4 - AN4 Alarm	(0.4)
// 5 - AN5 Alarm	(0.5)
// 6 - AN6 Alarm	(0.6)
// 7 - AN7 Alarm	(0.7)

// 8 -  Fl#0 Alarm	(1.0)
// 9 -  Fl#1 Alarm 	(1.1)
// 10 - Fl#2 Alarm 	(1.2)
// 11 - Fl#3 Alarm 	(1.3)
// 12 - Fl#4 Alarm	(1.4)
// 13 - Fl#5 Alarm 	(1.5)
// 14 - Fl#6 Alarm	(1.6)
// 15 - Fl#7 Alarm	(1.7)
// 16 - 32:Reserved . . . 
 
  
// Errors
// 1 - Slave#0 Fail	(0.0)
// 2 - Slave#1 Fail	(0.1)
// 3 - Slave#2 Fail	(0.2)
// 4 - Slave#3 Fail	(0.3)
// 5 - Slave#4 Fail	(0.4)
// 6 - Slave#5 Fail	(0.5)
// 7 - Slave#6 Fail	(0.6)
// 8 - Slave#7 Fail	(0.7)

// 9  - Slave#8 Fail	(1.0)
// 10 - Slave#9 Fail	(1.1)
// 11 - Slave#10 Fail	(1.2)
// 12 - Slave#11 Fail	(1.3)
// 13 - Slave#12 Fail	(1.4)
// 14 - Slave#13 Fail	(1.5)
// 15 - Slave#14 Fail	(1.6)
// 16 - Slave#15 Fail	(1.7)

// 17 - Slave#16 Fail	(2.0)
// 18 - Slave#17 Fail	(2.1)
// 19 - Slave#18 Fail	(2.2)
// 20 - Slave#19 Fail	(2.3)
// 21 - RS485BufLenExced(2.4)
// 22 - 24:Reserved . . . 
// 25 -	CRC Error in Read/Write Command          (3.0)
// 26 - Invalid On/Off Status                    (3.1)
// 27 - Invalid Parameter                        (3.2)
// 28 - Invalid Relay Operation                  (3.3)
// 29 - Invalid Server Cmd                       (3.4)
// 30 - Cannot execute due to mode               (3.5)
// 31 - Cannot execute due to Process violation  (3.6)
// 32 - Internal Failure (RTC/Memory)            (3.7)

 * Record Configured (Configured According To the User Settings)
 * (Max. User input)
 * TF Record Storage
 * ------------------------
 * Start Address: 0x1000
 * No.Of Record Stored: 60 record 
 * Date Time ( 4 Bytes ) , TF (8 Bytes )( x no of Channel Set by user) , CRC (2 Bytes)
 * 
 * Day Record Storage
 * ------------------------
 * No.Of Record Stored: 6 record
 * Date Time ( 4 Bytes ) , TF (8 Bytes )( x no of Channel Set by user) , CRC (2 Bytes)
 * 
 * Alarms Record Storage
 * ----------------------- 
 * No.Of Record Stored: 100
 * Date Time ( 4 Bytes ) ,  Event Nature (1 Byte), Event ID (2 Bytes),  DATA (4 Bytes) DATA Metric number(1 Bytes), CRC (2 Bytes)
 * 
 * Periodic Record Storage
 * ------------------------
 * No.Of Record Stored: xxxx
 * Date Time( 4 Bytes), Analog(selected Selected by the user)(4 bytes), RF and TF (Flow Meters)(Channel Set by user)(4+8 bytes), CRC(2 Bytes) 
 * 
 * 
 * End Definitions */

// Normal ICG100 Layout Ends



// SUMP AUTOMATION Application Layouts

/* EEPROM data layout */
// Timers / Setpoints
// (0)0x00:Analog0 SPL, 			(1)0x02:Analog0 SPH,			(2)0x04:Analog0 SPLL,			(3)0x06:Analog0 SPHH,
// (4)0x08:Pump On Delay, 			(5)0x0a:Valve Open FBTimeout 	(6)0x0c:Valve Close FBTimeout	(7)0x0e:Pump On FBTimeout,
// (8)0x10:Pump Off FBTimeout, 		(9)0x12:AC Low Set Point,		(10)0x14:Pump Start Level, 		(11)0x16:TestMode,
// (12)0x18:Valve Open Level,	 	(13)0x1a:ACSPhasePreventerIPNum,(14)0x1c:Radius of Sump,   		(15)0x1e:Sump Length,
// (16)0x20:Sump Breadth,       	(17)0x22:Valve Close Time, 		(18)0x24:ACNominalPoint, 		(19)0x26:BatLowSetPoint,
// (20)0x28:BatLNominalPoint,	 	(21)0x2a:BatHighSetPoint, 		(22)0x2c:BatHNominalPoint, 		(23)0x2e:Analog5 SPHH,
// (24)0x30:Analog6 SPL,	 		(25)0x32:Analog6 SPH, 			(26)0x34:Analog6 SPLL, 			(27)0x36:Analog6 SPHH,
// (28)0x38:Analog7 SPL,	 		(29)0x3a:Analog7 SPH, 			(30)0x3c:Analog7 SPLL, 			(31)0x3e:Analog7 SPHH,
// (32)0x40:An#0 SPOut/Mode,		(33)0x42:An#1 SPOut/Mode,		(34)0x44:An#2 SPOut/Mode,		(35)0x46:An#3 SPOut/Mode
// (36)0x48:An#4 SPOut/Mode,		(37)0x4a:An#5 SPOut/Mode,		(38)0x4c:An#6 SPOut/Mode,		(39)0x4e:An#7 SPOut/Mode
// (40)0x50:An#0 AlmOut/Mode,		(41)0x52:An#1 AlmOut/Mode, 		(42)0x54:An#2 AlmOut/Mode,		(43)0x56:An#3 AlmOut/Mode,
// (44)0x58:An#4 AlmOut/Mode,		(45)0x5a:An#5 AlmOut/Mode, 		(46)0x5c:An#6 AlmOut/Mode,		(47)0x5e:An#7 AlmOut/Mode,
// (48)0x60:PumpStartTime#0, 		(49)0x62:PumpStopTime#0,		(50)0x64:PumpStartTime#1,		(51)0x66:PumpStopTime#1,
// (52)0x68:PumpStartTime#2,		(53)0x6a:PumpStopTime#2,		(54)0x6c:PumpStartTime#3,		(55)0x6e:PumpStopTime#3,
// (56)0x70:PumpTotalRunTime,		(57)0x72:LevelChannelNum,		(58)0x74:BatteryVoltageChNum,	(59)0x76:ACVoltageChannelNum,
// (60)0x78:LevelLowSwitchNum,  	(61)0x7a:LevelHighSwitchNum,    (62)0x7c:Pump#1FeedbackNum,		(63)0x7e:Pump#2FeedbackNum,
// (64)0x80:ValveOpenFeedbackNum,   (65)0x82:ValveCloseFeedbackNum,	(66)0x84:Auto/ManualSwitchNum,	(67)0x86:HooterNum,
// (68)0x88:Pump#1Num,      		(69)0x8a:Pump#2Num,     		(70)0x8c:ValveONNum,      		(71)0x8e:ValveOFFNum,
// (72)0x90:AnalogChannels          (73)0x92:ConfFlowChan(DigMSB/An)(74)0x94:SystemSettings			(75)0x96:Log Interval
// (76)0x98:Com.Interval			(77)0x9a:SMS Interval	    	(78)0x9c:RS485 SlaveID	        (79)0x9e:Brightness

// System Settings: .0:RS485 Master       ,  .1-.2:Scheme Selection,          .3: TimeUpdateFrmServer, .4: TimeUpdateFrmModem,
//					.5:AlternateGPRSSetting, .6:Enable the diagnostic screen, .7:Periodic Datalen,     .8:DayRec Datalen,       .9:RS485 Query type,     
//                  .10:LevelMode ,          .11:SumpType,                    .12:P1Status,         .13:P2Status, 
//                  .14:PumpFeedBackCheck,   .15:ValveFeedBackCheck

// User Parameters Setting
// (80)0xa0:AN#0 4mA Value			(81)0xa2:AN#0 20mA Value		(82)0xa4:AN#1 4mA Value			(83)0xa6:AN#1 20mA Value
// (84)0xa8:AN#2 4mA Value			(85)0xaa:AN#2 20mA Value		(86)0xac:AN#3 4mA Value			(87)0xae:AN#3 20mA Value
// (88)0xb0:AN#4 4mA Value			(89)0xb2:AN#4 20mA Value		(90)0xb4:AN#5 4mA Value			(91)0xb6:AN#5 20mA Value
// (92)0xb8:AN#6 4mA Value			(93)0xba:AN#6 20mA Value		(94)0xbc:AN#7 4mA Value			(95)0xbe:AN#7 20mA Value
// (96)0xc0:Fl.K#0					(97)0xc2:Fl.K#1					(98)0xc4:Fl.K#2					(99)0xc6:Fl.K#3
// (100)0xc8:Fl.K#4					(101)0xca:Fl.K#5				(102)0xcc:Fl.K#6				(103)0xce:Fl.K#7
// (104)0xd0:Dig.Fl.KUnits(l/p or p/Lt) 2bits per channel (00:P/m3, 01:P/Lt, 10:L/p, 11:m3/p)
// (105)0xd2:AnalogDP(2bits each)	(106)0xd4:RFDP(2 bits each)	    (107)0xd6:TFDP(2 bits each)
// (108)0xd8:AnalogFlowKUnits 2 bits per channel (00:/Hr, 01:/min, 1X:/sec)
// (109)0xda:ValveControlMode 		(110)0xdc:RemoteRelayControl	(111)0xde:Hw/Sw Version

// Analog Calibration
// (112)0xe0:AN#0 Clb 4mA			(113)0xe2:AN#0 Clb 20mA			(114)0xe4:AN#1 Clb 4mA			(115)0xe6:AN#1 Clb 20mA
// (116)0xe8:AN#2 Clb 4mA			(117)0xea:AN#2 Clb 20mA			(118)0xec:AN#3 Clb 4mA			(119)0xee:AN#3 Clb 20mA
// (120)0xf0:AN#4 Clb 4mA			(121)0xf2:AN#4 Clb 20mA			(122)0xf4:AN#5 Clb 4mA			(123)0xf6:AN#5 Clb 20mA
// (124)0xf8:AN#6 Clb 4mA			(125)0xfa:AN#6 Clb 20mA			(126)0xfc:AN#7 Clb 4mA			(127)0xfe:AN#7 Clb 20mA

// User Title and Units Settings
// (128)0x100-103:Title#0			(129)0x104-107:Units#0			(130)0x108-10b:Title#1			(131)0x10c-10f:Units#1
// (132)0x110-113:Title#2			(133)0x114-117:Units#2			(134)0x118-11b:Title#3			(135)0x11c-11f:Units#3
// (136)0x120-123:Title#4			(137)0x124-127:Units#4			(138)0x128-12b:Title#5			(139)0x12c-12f:Units#5
// (140)0x130-133:Title#6			(141)0x134-137:Units#6			(142)0x138-13b:Title#7			(143)0x13c-13f:Units#7
// (144)0x140-143:Fl.Title#0		(145)0x144-147:Fl.Units#0		(146)0x148-14b:Fl.Title#1		(147)0x14c-14f:Fl.Units#1
// (148)0x150-153:Fl.Title#2		(149)0x154-157:Fl.Units#2		(150)0x158-15b:Fl.Title#3		(151)0x15c-15f:Fl.Units#3
// (152)0x160-163:Fl.Title#4		(153)0x164-167:Fl.Units#4		(154)0x168-16b:Fl.Title#5		(155)0x16c-16f:Fl.Units#5
// (156)0x170-173:Fl.Title#6		(157)0x174-177:Fl.Units#6		(158)0x178-17b:Fl.Title#7		(159)0x17c-17f:Fl.Units#7
// (160)0x180-183:RS485.Title#0		(161)0x184-187:RS485.Units#0	(162)0x188-18b:RS485.Title#1	(163)0x18c-18f:RS485.Units#1
//	...
// (356)0x490-493:RS485.Title#98	(357)0x494-497:RS485.Units#98	(358)0x498-49b:RS485.Title#99	(359)0x49c-49f:RS485.Units#99

// Analog Sensor ID's
// (360)0x4a0-4a3:An#0 SID			(361)0x4a4-4a7:An#1 SID			(362)0x4a8-4ab:An#2 SID			(363)0x4ac-4af:An#3 SID
// (364)0x4b0-4b3:An#4 SID			(365)0x4b4-4b7:An#5 SID			(366)0x4b8-4bb:An#6 SID			(367)0x4bc-4bf:An#7 SID
// Flow Sensor ID's
// (368)0x4c0-4c3:Fl#0 SID			(369)0x4c4-4c7:Fl#1 SID			(370)0x4c8-4cb:Fl#2 SID			(371)0x4cc-4cf:Fl#3 SID
// (372)0x4d0-4d3:Fl#4 SID			(373)0x4d4-4d7:Fl#5 SID			(374)0x4d8-4db:Fl#6 SID			(375)0x4dc-4df:Fl#7 SID
// RS 485 Sensor ID's (100 Parameters Max)
// (376)0x4e0-4e3:RS.#0 SID			(377)0x4e4-4e7:RS.#1 SID		(378)0x4e8-4eb:RS.#2 SID		(379)0x4ec-4ef:RS.#3 SID
// ...
// (472)0x660-663:RS.#96 SID		(473)0x664-667:RS.#97 SID		(474)0x668-66b:RS.#98 SID		(475)0x66e-66f:RS.#99 SID

// Metrics
// Analog// 35.167.187.17 1883
// (476)0x670-671:An#0 Metric		(477)0x672-673:An#1 Metric		(478)0x674-675:An#2 Metric		(479)0x676-677:An#3 Metric
// (480)0x678-679:An#4 Metric		(481)0x67a-67b:An#5 Metric		(482)0x67c-67d:An#6 Metric		(483)0x67e-67f:An#7 Metric
// Flow
// (484)0x680-681:Fl#0 Metric		(485)0x682-683:Fl#1 Metric		(486)0x684-685:Fl#2 Metric		(487)0x686-687:Fl#3 Metric
// (488)0x688-689:Fl#4 Metric		(489)0x68a-68b:Fl#5 Metric		(490)0x68c-68d:Fl#6 Metric		(491)0x68e-68f:Fl#7 Metric
// RS485
// (492)0x690-691:RS#0 Metric		(493)0x692-693:RS#1 Metric		(494)0x694-695:RS#2 Metric		(495)0x696-697:RS#3 Metric
// ...
// (588)0x750-751:RS#96 Metric		(589)0x752-753:RS#97 Metric		(590)0x754-755:RS#98 Metric		(591)0x756-757:RS#99 Metric


// RS 485 Queries - 20 Max
// (592)0x758-75b: Query#0:	SlaveID#0(1byte) St.Address#0(2Bytes), Length#0(1 Byte)
// (593)0x75c-75f: Query#1:	SlaveID#1(1byte) St.Address#1(2Bytes), Length#1(1 Byte)
// ...
// (611)0x7a4-7a7: Query#19:SlaveID#19(1Byte) St.Address#19(2Bytes), Length#19(1 Byte)

// RS485 Input Datatype/DP: .0-.1:DP(2bits), .2-.7:Input Data Type (6bits)
// Input Data Type: 0:UINT16(MSB LSB), 1:SINT16(MSB LSB), 2:UINT32(MSB LSB), 3:SINT32(MSB LSB), 4:float(MSB LSB,
//					5:UINT16(LSB MSB), 6:SINT16(LSB MSB), 7:UINT32(LSB MSB), 8:SINT32(LSB MSB), 9:float(LSB MSB)
//					10:Double float(MSB LSB), 11:Double float(LSB MSB)
// (612)0x7a8-7a9:InDataType/DP#0(LSB),#1(MSB), (613)0x7aa-7ab:InDataType/DP#2(LSB),#3(MSB)
// ...
// (660)0x808-809:InDataType/DP#96,#97			(661)0x80a-80b:InDataType/DP#98,#99
// 662 - 711: 0x80c-0x86f: Reserved...

// Communication Parameters
// (712)0x870-873:UnitID			(713)0x874-877:IPAddr#0			(714)0x878-87b:IPAddr#1			(715)0x87c-87f:Port#0
// (716)0x880-883:Port#1			(717)0x884-887:SIM#1,SIM#0		(718)0x888-88b:PeriodicSMSConfig(719)0x88c-88f:RTU Mode
// Phone
// (720)0x890-89F:Phone#0			(721)0x8a0-8aF:Phone#1			(722)0x8b0-8bF:Phone#2			(723)0x8c0-8cF:Phone#3
// (724)0x8d0-8dF:Phone#4			(725)0x8e0-8eF:Phone#5			(726)0x8f0-8fF:Phone#6			(727)0x900-90F:Phone#7
// (728)0x910-91F:Phone#8			(729)0x920-92F:Phone#9
// APN
// (730)930-93F:APN#0
// (731)940-94F:APN#1
//Domain
// (732)950-95F: Domain#1
// (733)960-96F: Domain#2
// Site Details
// (734)970-97F:Site Details
//// MQTT Topic
// (735)980-98F: Topic#1
// (736)990-99F: Topic#2
// (737)9a0-9aF: Topic#3
// (738)9b0-9bF: Topic#4
// (739)9c0-9cF: Topic#5
// (740)9d0-9dF: Mqtt Username
// (741)9e0-9eF: Mqtt Password
// Alarm messages Configuration
// (742)9f0-9f3: Alarm Enabled for SMS. To compare Alarms[0] to Alarms[3]
// (743)9f4-9f7: Alarm Enabled for SMS. To compare Alarms[4] to Alarms[7]
// (744)9f8-9fb: Periodic Snap shot metric activation config 1     
// (745)9fc-9fF: Periodic Snap shot metric activation config 2
// (746)a00-a0F: Alarm Msg#1
// (747)a10-a1F: Alarm Msg#2
// (748)a20-a2F: Alarm Msg#3
// .
// .
// .
// (809)df0-dff: Alarm Msg#64
// (810)e00-e03: Alarm that need to be sent to server Alarms[0] to Alarms[3]
// (811)e04-e07: Alarm that need to be sent to server Alarms[4] to Alarms[7]
// (812)e08-e0b: Periodic SMS Config#1 for RS485 Metrics
// (813)e0c-e0f: Periodic SMS Config#2 for RS485 Metrics
// (814) SetRTC
// (815) EraseRecord
// (816) Set TF#1
// (817) Set TF#2
// (818) Set TF#3
// (819) Set TF#4
// (820) Set TF#5
// (821) Set TF#6
// (822) Set TF#7
// (823) Set TF#8
// (824) Enter Modem Cmds
// (825) TestingZig
// Power Fail
// 0xF00:Power
/* End EEPROM layout */


// Alarm 
// 0.0: Level low Alarm
// 0.1: Level High Alarm
// 0.2: Alarm Low Alarm
// 0.3: Alarm High Alarm
// 0.4: Valve Open SP Reached
// 0.5: Pump Restart SP reached
// 0.6: AC Voltage Fail
// 0.7: Pump Run after completing Daily quota
// 1.0: Pump run during outside time window
// 1.1: Battery Voltage Low
// 1.2: Battery Voltage High
// 1.3: Valve Close
// 1.4: 3-Phase input Fail

// Errors
// 1 - Pump 1 failure Error                      (0.0)
// 2 - Pump 2 failure Error                      (0.1)
// 3 - Valve Open Fail                           (0.2)
// 4 - Valve Close Fail                          (0.3)
// 5 - 24 : Reserved
// 25 -	CRC Error in Read/Write Command          (3.0)
// 26 - Invalid On/Off Status                    (3.1)
// 27 - Invalid Parameter                        (3.2)
// 28 - Invalid Relay Operation                  (3.3)
// 29 - Invalid Server Cmd                       (3.4)
// 30 - Cannot execute due to mode               (3.5)
// 31 - Cannot execute due to Process violation  (3.6)
// 32 - Internal Failure (RTC/Memory)            (3.7)



/* Variables in RAM */

/* Variables that can be read by a RS485 master*/
float Analog[8], RF[8];
UINT32 TF[8],TFDec[8];                                                  
DateTimeStruct DateTime;                                                
BYTE Alarms[8], Outputs, Inputs, OutputStatus;
UINT16 TFAdp[8];                                                
/* End Variables read by external RS485 master */

/* Variables for input parameters (Analog) and (Digital) */
BYTE NoOfAnalogChannelEnabled, NoOfDigitalChannelEnabled, NoOfDigFlow, NoOfAnFlow, ADCTimer, ADCCounter,ANDP[8], RFDP[16], TFDP[8];
BYTE RFTFInLt, ConfiguredANChannels, SMSAlarms[6], SENDAlmSMS[6];
UINT16 FBufCounter[8], FlowPulseBuff[8][C_FlowBufferCount], PrevFlowIp, FlowChannels, ConfiguredFlowChannels;
INT32 Norm4mA[8], Norm20mA[8], ADCVal[8], PREVADCVal[8];
float UserAnalog4mA[8], UserAnalog20mA[8];
UINT32 TFCount[8], RFCount[8], FlowK[8], AnKfactor[8];  
/* End Variables of input parameters */

/* Variables For Display and Key Parameters*/
BYTE KState, ScanVal, Screen, BCDValue[16], Sign, ScreenTmp, LCDData, Index, MaxScrn;
UINT16 KeyPressCounter, KeyPressed, Menu;
BYTE RS485DisplayIndex[100], RS485DisplayType[100];
/* End of the Display and Key Parameters*/

/* Variables For Alarm Parameters*/
BYTE  AlarmChangeByte[6], PrevAlarms[6], AlarmsON[6], AlarmsOFF[6], PrevAlAlarm[6], PrevMinutes, TimeTempBuffer[50], HealthCounter, Errors[4] ,PrevErrors[32],ErrorsONSMSFlag[4],ErrorsOFFSMSFlag[4], PrevSMSErrors[4];
BYTE Alm1, AlmFlag1, AlmFlag2, AlmFlag3, CurAlarm;
BYTE AlAlarmON, AlAlarmOFF, OutputsON, OutputsOFF;
BYTE DefinedSMSAlarms[8], AlarmsONSMSFlag[8], AlarmsOFFSMSFlag[8], PrevSMSAlarms[8];
BYTE DefinedServerAlarms[8],DefinedServerErrors[8], AlarmsONServerFlag[8], AlarmsOFFServerFlag[8], PrevServerAlarms[8];
float ALANVal, OPANVal ;
UINT32 ALDate, OPDate;
UINT16 ServerSeqNums[4][8];
/* End of the Alarm Parameters*/

/* Variables For SetPoint and Output Parameters */
BYTE PrevOutputs, ChangeByte, OutputsON, OutputsOFF, TotalSetPointRelay, SnapshotDef[8];
BYTE ANSPMode[8], ANAlmMode[8], ANWarningFlags, RFSPMode[8], ANSPRelay[8], ANAlmRelay[8], RFSPRelay[8];
float ANSPL[8], ANSPH[8], ANSPLL[8], ANSPHH[8], RFSPL[8], RFSPH[8], ANCapturedValue[8], FLCapturedValue[8];
/* End of the Setpoint and Output Parameters */

/* Variables For RTC Parameters */
BYTE PrevDate, PrevHour, PrevSMSMin, PreSMSHr, PrevLogMin, PreSMSDay, PrevLogMin, PrevLogHr, PrevComMin, PrevComHr, DateIncrement;
UINT16 SMS_Log_Min, SMS_Log_StHr, SMSLogIntervalCounter, SMS_DAY, SMS_MIN;
/* End of the RTC Parameters */

/* Variables For Record Parameters */
UINT16 LogInterval, LogIntervalCounter;
/* End of the Record Parameters */

/* Variables For GPRS Parameters*/
BYTE GSMEntryState, GPRSTimeOutFlag, HandlerState, SMSTimeOutFlag, PhoneNo[10][16], RstCntr, MaxPhNos, PhNo, GSMResetCounter;
BYTE GsmTxBuff[C_TransmitingBufferLength], PowerWaitingState;                                                            
UINT16 TimeTakenForLastCom, GPRSConnTime, GSMCommunicateCounter, GSMConnTime, CommunicationInterval, SMSCommInterval, ComTime;
UINT32 GSMStatusFlags;
BYTE WaitForGsmRecTimeout, GSMRecTimer;
UINT16 HEADcnt;
/* End of the GPRS Parameters */

/* Variables For MQTT Parameters */
BYTE SubscriptionDone, SubscriptionIndex, SubscriptionFlag[C_MaxNumOfSubTopics], SubTimeout;
BYTE HeaderByte, MqttRcvBuff[700], PublishTopic[12], SubTopic[12], NoOfRecords;
UINT32 Read_SeqNo;
UINT16 ServerModeSeqNum; 
UINT32 RecordSequenceNumber; 
/* End of the MQTT Parameters */

/* Variables For RS485 Parameters */
BYTE RS485Param[400], RS485InputDataType[100], R485MsgStatus;                   // Maximum 100 Parameters - worst case float format
volatile BYTE RS485RawDataBuf[C_RS485DataBufLength], RS485RcvCount, RS485RcvCounter;   // To Store value read from slaves
BYTE RS485LenIndex[20], RS485QueryCount, RS485TxBuf[8], RS485MsgReceived, RS485RcvBuf[C_RS485DataBufLength], MaxQueryCount,RS485RecErrorCounter[C_RS485DataBufLength];
BYTE MaxRS485Metrics, RS485SlaveID ;   
UINT16 RSMetric[100];
UINT16 RS485WordsExpected, RS485BufPos, RS485MetricDataLength; 
UINT32 UnitID, RTUStatusChangeDateTime;
UINT16 RTUStatusChangeSeqId;
BYTE PrevOperationalStatus;

BYTE AnFlowINDEX[8], DigFlowINDEX[8], AnCount, DigCount, PulseNature[8];
/* End of the RS485 Parameters */

/* Variables For Application Parameters */
BYTE  RunSlot, Anode, LEDBuf[2], CurStat, MQTTCurStat, ModemStatus1, CommRetryCounter, GsmPowerONOFFTimer, SystemMode;
UINT16 SystemSettings, InterruptCounter, HalfASecondCounter, PeriodicSMSConfig, EventSMSConfig, SnapShotMetricCount;
/* End of the Application Parameters */

UINT16 AnFlowCount, DigFlowCount;
UINT32 AnalogFlowK[8], DigitalFlowK[8],OutputChangeDate;

// scan
UINT16 SingleKeyCounter, MultipleKeyCounter;
BYTE MutiKeyDebouncer, SingleKeyPressed, MultipleKeyPressed;

// Check timings
UINT16 LogCounter, GPRSCounter, SMSCounter, RemoteRelayCtrl,RemoteRelayStatus;
BYTE CheckRTCTime, FiveSecondCounter, RError, PrevSecond;
BYTE CODETYPE;

//SMS 
BYTE PrevState, PeriodicSMSRS485Config[4];
UINT32 AlarmSMSSetting[2], AlarmSMSFlag[2];


/* Variables Allocating For Bool */
volatile bool SendOutputStatusFlag, SendAlarmStatusFlag, SendAllParamToServer, SendHealthStatusToServerFlag, SendDayRecToServerFlag, SendPerRecToServerFlag;
volatile bool NewSubscription, PerfectInterval, FlowCalcFlag, ModeChg, SuccessFullSub, UpdateTimefromModem, HalfASecondFlag;
volatile bool UpdateTimefromServer, GSMCommunicateFlag, ConnectionFlag, SMSFlag, ModemNetwork, AlwaysConnection, PrevSMSState, ModemOnFLAG;
volatile bool DayRecFlag, PerRecFlag, TFRecFlag, AlrmRecFlag, Refresh_1sFlag, AlarmStatus, OutputStat;
volatile bool ExtendedKey, KeyIn, LCDAccess,LCDCmd, BCDCarry, RFZ, ChannelDisp, LCDCommand;
volatile bool UpdateTimeServerParam, PeriodicSMSFlag, SendModeOfOperationFlag, SendSMSAlertsFlag, SendServerAlertsFlag;
/* End of the Bool variables */

/* Structure Declaration */
// RS485
RS485ParamStruct                RS485Query[20];
// Record Handling
RECORD_VARIABLES                PerRecStruct, DayRecStruct, AlarmErrorServerfailRespRecStruct;
TF_RECORD_VARIABLES             TFRecStruct;
BUFFER_STATUS                   BuffStatus;
// Modem Structure
MODEM_INIT_CREDENTIALS          ModemIntVar;
MODEM_RETURNABLES               ModemReturn;
MODEM_STACK_CREDENTIALS         GPRS_Credentials;
OPEN_GPRS_CREDENTIALS           OpenGprsCredential;
//MQTT Structure
MQTT_STACK_CREDENTIALS          MqttStackcredentials;
MQTT_CONNECT_CREDENTIALS        MQTTConnect;
MQTT_PUBLISH_CREDENTIALS        MQTT_TxParameters;
MQTT_SUBSCRIBE_CREDENTIALS      MQTT_SubParameters;
MQTT_RETURNABLES                Mqtt_Returns;
TestZigStatus                   TSZStatus;

/* End of the Structure Declaration */

#if (C_ApplicationID == 1)                                                      // Sump Automation ram variables

BYTE SumpLevelCHIndex, ACVoltageCHIndex, BatVoltageCHIndex, VolumeChIndex;
BYTE LevelLowIPNum, LevelHighIPNum, Pump1FdBkIPNum, Pump2FdBkIPNum, ValveOpenFdBkIPNum, ValveCloseFdBkIPNum, AutoManualSWIPNum, ACSinglePhasePreventerIPNum;
BYTE HooterOPNum, Pump1OPNum, Pump2OPNum, ValveOpenOPNum, ValveCloseOPNum;

BYTE ActivePumpNumber, ServerMode, PrevRunMinute, ValveMODE, PrevServerOPStat, ServerOPStat; 

BYTE ServerValveTrigger, ServerValveState, TestMode, PrevResetDay, ACTIVEPumps, PrevMode, AutomationSchemeSelection;
BYTE ServerPumpTriggerFlag,ServerSetCounter,ServerON,PrevPump1ServerStat,PrevPump2ServerStat;
                                

UINT16 PumpTotalRunMinutes, PumpRunningMinutes, PumpStartWindow[4], PumpStopWindow[4];
UINT16 ValveOpenCloseCounter, PumpOnDelayCounter, PumpOnDelay, ValveCloseTime;
UINT16 ValveOpenFeedBackCounter, ValveOpenFeedBackTimeout, ValveCloseFeedBackCounter, ValveCloseFeedBackTimeout;
UINT16 PumpOnFeedBackCounter, PumpOnFeedBackTimeout, PumpOffFeedBackCounter, PumpOffFeedBackTimeout;
UINT16 ServerValveOperateCounter, ServerModeTimeoutCounter;

float SumpLevel, ACVoltage, BatteryVoltage, WaterVolume, LowLevelSetPoint, HighLevelSetPoint;
float PumpStartLevel, PumpStopLevel, ValveOpenLevel, ValveCloseLevel;
float SumpPiRadius2, SumpLengthBreadth;
float ACLowSetPoint, ACNominalPoint, BatLowSetPoint, BatLNominalPoint, BatHighSetPoint, BatHNominalPoint;

volatile bool LevelSwitchLowIP, LevelSwitchHighIP, ValveOpenFeedbackIP, ValveCloseFeedbackIP, Pump1FeedBackIP, Pump2FeedBackIP, AutoManualIP;
volatile bool SumpType, LevelType, FirstTimePowerUp;
volatile bool HooterOP, Pump1OP, Pump2OP;
volatile bool CheckLevel, ValveHysteresisFlag, LevelHighHysteresisFlag, LevelLowHysteresisFlag, PumpHysteresisFlag, PumpON;
volatile bool LevelHighAlarmHysteresisFlag, LevelLowAlarmHysteresisFlag;
volatile bool LevelLow, LevelHigh, ACVoltageStatus, TimeSlotStatus, PumpRunTimeExceeds, ResetDailyTripParameters;
volatile bool LevelSwitchHysteresisFlag, LevelIsPakkaToOperatePump, LevelIsPakkaToCloseValve, LevelIsPakkaToOpenValve;
volatile bool ACVoltHysteresisFlag, BatVoltLowHysteresisFlag, BatVoltHighHysteresisFlag, FirstAfterPowerOn, ModeChangeParamReset;
volatile bool PumpOFFFeedBackHysteresisFlag, PumpONFeedBackHysteresisFlag, ValveOpenFeedBackHysteresisFlag, ValveCloseFeedBackHysteresisFlag;
volatile bool ManualModePumpStat, ManualModeValveStat, ValvePresentStat, ValveFeedBackCheck, PumpFeedBackCheck;

// Function Declarations
BYTE CheckPumpTiming(UINT16 PumpStartTime, UINT16 PumpEndTime);
void ApplicationLogic(void);
void UpdateDigital(void);
void TestZigMode(void);
void PrntPumpStatus(void);
void TwadSlaveDefaultScreen(void);
#endif


/* End of the RAM Variables */

/* Variables in ROM */

// Messages					****** 00 ******    ****** 01 ******    ****** 02 ******    ****** 03 ******
BYTE const Msg0[28][17] =  {" GSV MicroTech  ", "PLC-100   200394", "V2.3 MemChk Pass", "V2.3 MemChk Fail",    // 0-3
                            "D-Cnfrm P-Cancel", "Program Options ", "All Sys. Normal ", "Reset CPU?      ",     // 4-7
                            "Reading Inputs..", "Ack. Alarms?    ", "   Disabled     ", "     Enabled    ",     // 8-11
                            "Adj. Brightness ", "Time:  xx:xx:xx ", "Date:  xx:xx:xx ", "Event#:         ",     // 12-15
                            "Modem Status    ", "Please wait...  ", "Ent. Value below", "UPLOADING...    ",     // 16-19
                            "Invalid WORD!   ", "D-Canl   P-Cnfrm", "Enter Password! ", "Factory Reset?  ",     // 20-23				
                            "Invalid Password", "Resetting Memory", "Ch# XX?         ", "Parameter#      "};    // 24-27

// Screens				    ****** 00 ******    ****** 01 ******    ****** 02 ******    ****** 03 ******
BYTE const Msg1[21][17] =  {"AN# :           ", "FR# :           ", "TF#             ", "I/p:            ",     // 0-3
                            "O/p:            ", "Alarms...       ", "Date/Time:      ", "Modem:          ",     // 4-7
                            "Ent.ParamVal:   ", "Saving...       ", "ParamNo#        ", "xxxxx"           ,     // 8-11					   
                            "State:          ", "Status          ", "    .   .   .   ", "                ",     // 12-15
                            "   TESTZIG MODE ", "PS              ", "Valve Status OPN", "Valve Status CLS",     // 16-19 
                            "Valve Status DIS"};                                                                // 20

BYTE   const LineAddr[2]   = {0x80, 0xc0};
BYTE   const ADCChannel[8] = {14,13,12,11,10,9,8,7};
UINT16 const Pow10[4]      = {1, 10, 100, 1000};

/* End of the Variables in ROM */

/* Function Declaration */
void Initialize_Processor(void);
void ConfigureGlobalVariables(void);
void EnableADC(void);
void EnableI2C(void);
void EnableUART(void);
void EnableRS485(void);
void WelcomeMessage(void);
void ReadConstants(void);
void Init_Buffer_handling(void);
void InitGPRS(void);
void CheckTimings(BYTE Mode ,UINT16 TimeInterval);
void CalculateValues(void);
void CheckSP(void);
void LogRecords(void);
void DisplayLCD(void);
void SetLED(void);
void EnableInterrupts(void);
void SetOutputs(void);
void LogDayRecord(BYTE *LogBuffPtr);
void CreatePeriodicRecSnap(BYTE *LogBuffPtr);
void LogTFRecord(BYTE *LogBuffPtr);
void PrtSMsg(BYTE LineNo, UINT16 EEPROMAddr);
void ClearLine(BYTE LineNo);
void PrtChr(BYTE db);
void PrtCmd(BYTE Cmd);
void Init_LCD(void);
void DMsg(BYTE LineNo, BYTE MsgID, UINT16 MsgNo);
void DisplayValue(BYTE InputType, BYTE LineNo, float Value, BYTE dp);
void Bin2BCD(UINT32 BinVal);
void DspVal(BYTE i, BYTE j);
void DspSMSVal(BYTE i, BYTE j, BYTE *BuffPtr);
void SendRS485Query(void);                                                      
void ParseRS485Msg(void);
void CalcRecPointers(void);
void ConvertRS485Data(void);
void DisplayUnsigned(BYTE LineNo, UINT32 Value, BYTE dp);
void DisplaySigned(BYTE LineNo, INT32 Value, BYTE dp);
void SBin2BCD(INT32 BinVal);
void UpdateFlow(void);
void HandleKeyPress(void);
void HandleModemCommunication(void);
void LoadParamTitle(void);                                                          
void DispDateTime(unsigned char Line, DateTimeStruct *Dt);
void Load_MQTTParam(void);
void UpdateAnalog(void);
void CalibrateMenu(UINT16 ParamID);
void SetRTC(void);
void GetIPAddress(UINT16 ParamID);
void ShowIO(void);
void UpdateDigital(void);
void FindNextAlarm(void);
void DispAlarms(BYTE LineNo);
void PgmMode(void);
void PgmCx(BYTE DataTyp, UINT16 ParamAddr, BYTE MinVal, BYTE MaxVal);
void GetMeATopic(BYTE TopicFun);
void SetDefaultComParam(void);
void ProgramIP(UINT16 MenuNo);
void CreateSMSToSend(BYTE *UserSmsBuff);
void EraseRecord(void);
void HandleRS485Msg(void);
void DisplayModemResText(void);
void DisplayMQTTResText(void);
void GetText(UINT16 ParamID);
void GetUserNum32(UINT16 ParamID, BYTE DP);
void GetUserNum16(UINT16 ParamID, BYTE DP);
void Load_GPRSParam(void);
void HandleCommunication(void);
void LoadNISTServerParam(void);
void UpdateTotalFlow(BYTE RecordRtrn);
void ModemDiag(void);
void DisplayTF(BYTE LineNo, BYTE ChannelIndex);
void DisplayDouble(BYTE Line, BYTE *DataPtr);
void DisplayUnsigned32(BYTE Line, BYTE *DataPtr);
void DisplayUnsigned16(BYTE Line, BYTE *DataPtr);
void DisplayFloat(BYTE Line, BYTE *DataPtr);
void LogAsyncData(unsigned char Type, UINT16 EventNumber);
void CreateEventSnapshot(BYTE *Ptr);
void CheckRTC(void);
BYTE PowerOnModem(void);
BYTE PowerOFFModem(void);
BYTE Make8(UINT32 Data, BYTE Offset);
BYTE ConvertToPower(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr);
BYTE ConvertToFloat(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr);
BYTE ConvertToUINT16(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr);
BYTE ConvertToUINT32(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr);
BYTE HandleMQTTCommunication(void);
BYTE LoadPeriodicHeader(unsigned char *BufPtr, UINT32 SeqNo);
BYTE CreateAlarmMessage(AlarmCredit AlmCdts);
BYTE CreateHealthReport(BYTE *LogBuf);
BYTE CreateOutputMessage(OutPutCredits OUTPutsCrdts);
BYTE CreateCriticalParamSnap(BYTE *LogTempBuff, BYTE MetricNumber);
BYTE HardwarePulseAlignment(UINT16 Val);
BYTE HardwareIPAlignment(BYTE Val);
BYTE CheckMessageCount(void);
BYTE GetPassword(void);
BYTE SMSDouble(BYTE *DataPtr, BYTE *ResultBuffer);
BYTE SMSFloat(BYTE *DataPtr, BYTE *ResultBuffer);
BYTE SMSUnsigned32(BYTE *DataPtr, BYTE *ResultBuffer);
BYTE SMSUnsigned16(BYTE *DataPtr, BYTE *ResultBuffer);
BYTE PrepareResponseForCommand(BYTE *RawPtrBuf);
BYTE SetDigitVal(BYTE FunType, BYTE MaxVal, BYTE MinVal, BYTE CurVal);
BYTE GetDPFrmParamID(UINT16 Menu);
BYTE ConvertToFlow(BYTE *Ptr8, BYTE *InputDataTypePtr, BYTE *ResultPtr, BYTE Type);
BYTE ConvertInputDTtoMetricT(BYTE *RawDataPtr, BYTE *ConvertedDataPtr, BYTE InputDataType, BYTE DataType, BYTE DecimalPoint);
UINT16 LoadPerData(BYTE *BuffPtr , BYTE *TempCopyBuff, BYTE NoOfRecords);
UINT16 AnalyseTheData(MQTT_RETURNABLES *Returnables);
UINT16 ReplyToRead(BYTE *RawPtrBuf, BYTE *PayloadPtr);
UINT16 ReplyToWrite(BYTE *RawPtrBuf, BYTE *PayloadPtr, UINT16 TotalPayLen);
UINT16 PreparePacketise(BYTE HB, BYTE *DestinationBuffer, BYTE *SourceBuffer);
UINT16 PocketiseEventSnapshot(BYTE *SourcePtr,BYTE *DestPtr);
BYTE GetDateString(BYTE *Tbuffer, UINT32 RecDate);
void GetUSBData(BYTE *Logbuffer, BYTE *USBTxBuffer);
AppDataStruct GetAddressDataType(UINT16 ParamNo);

/* End of the Function Declaration */

int main(void) {
    BYTE LEDBlinkflag = 0,Status, EEPROMTestFlag, RTCStatus, GSMStatus, PrevSecond, RTCCheckCounter, i;
    UINT16 T16;
    UINT32 Address;
    Initialize_Processor();
    while(1){
        if(RS485SlaveID !=  C_TestModeID){                                          // Normal Working Mode
            if(Refresh_1sFlag){
                Refresh_1sFlag = CLEAR;
                ReadRTC_ISL1208(&DateTime);                                         // Update Time
                CheckTimings(0,LogInterval);                                        // Check the time for Log Records
                CheckTimings(1,CommunicationInterval);                              // Check the time for GPRS Comm Interval
                CheckTimings(2,SMSCommInterval);                                    // Check the time for SMS Interval
                CalculateValues();                                                  // Calculates the various analog and digital values 
                UpdateFlow();                                                       // Update RF
                LogRecords();
                #if (C_ApplicationID == 1)
                UpdateDigital();
                CheckSP();
                ApplicationLogic();
                #else
                CheckSP();
                #endif
                SetOutputs();                                                       // Relay outputs
                SetLED();                                                           // Set/Clear LED's
                DisplayLCD();
                if(Bit_test(SystemSettings,0)){                                     // RS485 Master Mode
                    ParseRS485Msg();                                                // Parse any existing response 
                    SendRS485Query();                                               // Send next RS485 Query
                }
                else{ HandleRS485Msg();}                                            // RS485 Slave Mode
            }GSMCommunicateFlag = 1;
        }
        else{                                                                       // TestZigMode
            if(Refresh_1sFlag){
                Refresh_1sFlag = CLEAR;
                // EEPROM Test case
                if(EEPROMTestFlag){
                    T16 = Read_Ext_EEPW(0);
                    Write_Ext_EEPW(0, 0x1234);
                    Write_Ext_EEPW(0x8000, 0x5678);
                    Write_Ext_EEPW(0x10000, 0x9abc);
                    Write_Ext_EEPW(0x18000, 0xdef0);
                    
                    Status = 1;
                    if(!(Read_Ext_EEPW(0) == 0x1234))Status = 0;
                    if(!(Read_Ext_EEPW(0x8000) == 0x5678))Status = 0;
                    if(!(Read_Ext_EEPW(0x10000) == 0x9abc))Status = 0;
                    if(!(Read_Ext_EEPW(0x18000) == 0xdef0))Status = 0;
                    
                    Write_Ext_EEPW(0, T16);
                    EEPROMTestFlag = CLEAR;
                    if(Status)Bit_Set(&TSZStatus.GSM_RTC_EEPROM_Status,0);
                }
                
                //RTC Test case
                if(RTCStatus){
                    if(PrevSecond != DateTime.Seconds){
                        if(++RTCCheckCounter >= 5){
                            Bit_Set(&TSZStatus.GSM_RTC_EEPROM_Status,1);
                            RTCStatus = CLEAR;
                        }
                        PrevSecond = DateTime.Seconds;
                    }
                }
                
                // GSM Test case
                if(GSMStatus){
                    if(!UpdateTimeServerParam){
                        if(DateTime.Year >= 20){
                            Bit_Set(&TSZStatus.GSM_RTC_EEPROM_Status,2);
                        }
                        GSMStatus = CLEAR;
                    }
                }
                
                // LED Test Case
                if(LEDBlinkflag){
                    LEDBuf[0] = LEDBuf[1] = 0XFF;
                    LEDBlinkflag = 0;
                }
                else{
                    LEDBuf[0] = LEDBuf[1] = 0X00;
                    LEDBlinkflag = 1;
                }
                
                // Calibrate 4-20Ma
                if(TSZStatus.CalibrateNOW){
                    if(!TSZStatus.Calibrate420MA){                              // 4ma calibration
                        Address = 0xe0;
                    }
                    else{                                                       // 20ma calibration
                        Address = 0xe2;
                    }
                    
                    i = 0;
                    do{
                        if(Bit_test(ConfiguredANChannels,i)){
                            Write_Ext_EEPW(Address,(UINT16)ADCVal[i]);
                        }
                        Address += 4;
                    }while(++i < 8);
                    
                    TSZStatus.CalibrateNOW = 0;
                }
                // Updating I/O Status
                TSZStatus.INPval = Inputs;
                Outputs = TSZStatus.OPVal;
                SetOutputs();
                
                ReadRTC_ISL1208(&DateTime);                                         // Update Time
                CalculateValues();                                                  // Calculates the various analog and digital values 
                
                // Updating ADC & Analog 
                i = 0;
                do{
                    TSZStatus.ADVal[i] = Analog[i];
                    TSZStatus.ANVal[i] = ADCVal[i];
                }while(++i < 8);
                DisplayLCD();
                UpdateTimeServerParam = 1;
            }
            HandleRS485Msg();                                                        // RS485 Slave Mode
        }GSMCommunicateFlag = 1;
        if(GSMCommunicateFlag || SMSFlag){                                      // Flag according to the User time interval
            if(HalfASecondFlag){
                HalfASecondFlag = 0;
                HandleCommunication();
            }
        }
        HandleKeyPress();
    }
    return 0;
}

#if (C_ApplicationID == 0)

/* Function SetOutputs() - Sets output relays and triggers a change response to server */
void SetOutputs(void) {
//    BYTE ChangeByte;
    unsigned char i, RelayOutputs;
	i = RelayOutputs = 0;
    // code here to output relays
    if (Bit_test(Outputs, 7))PORTE |= 0x080;
    else PORTE &= ~0x080;
    if (Bit_test(Outputs, 6))PORTE |= 0x040;
    else PORTE &= ~0x040;
    if (Bit_test(Outputs, 5))PORTE |= 0x020;
    else PORTE &= ~0x020;
    if (Bit_test(Outputs, 4))PORTE |= 0x010;
    else PORTE &= ~0x010;
    if (Bit_test(Outputs, 3))PORTE |= 0x08;
    else PORTE &= ~0x08;
    if (Bit_test(Outputs, 2))PORTE |= 0x04;
    else PORTE &= ~0x04;
    if (Bit_test(Outputs, 1))PORTE |= 0x02;
    else PORTE &= ~0x02;
    if (Bit_test(Outputs, 0))PORTE |= 0x01;
    else PORTE &= ~0x01;
}
/* End Function SetOutputs() */
#endif


/*Function CheckRTC() - To check and create the alarm when RTC is Fail */
void CheckRTC(void)
{
    
    if(!CheckRTCTime){
        PrevSecond = DateTime.Seconds; 
        CheckRTCTime = SET;
        FiveSecondCounter = 0;
    }
    
    if(!RError){
        if(++FiveSecondCounter >= 5){
            CheckRTCTime = CLEAR;
            if(PrevSecond == DateTime.Seconds)
            {
                Bit_Set(&Errors[3],7);
            }
            else{
                
            }
        }
        RError = SET;
    }
}
/*End Function CheckRTC() */


/* Initialize_Processor() - Config the Controller */
void Initialize_Processor() {

    // Clock Configurations
    CLKDIV = 0b0000000000000000;                                                // Setting Fosc = 8*4(PLL)	- 32MHz
    // Analog Channels
    ANSA = 0b0000000000000000;
    ANSB = 0b1111111111000000;
    ANSD = 0b0000000000000000;                                                  // All Digital
    ANSE = 0b0000000000000000;                                                  // All Digital
    ANSG = 0b0000000000000000;                                                  // All Digital
    // Configure Input Output Ports		
    TRISA = 0b1000000000000000;
    TRISB = 0b1111111111110011;                                                 // Analog i/p and PGEC and PGED
    TRISC = 0b0000000000000000;
    TRISD = 0b1111111100000000;                                                 // Digital i/p
    TRISE = 0b0000000000000000;                                                 // Relay output
    TRISF = 0b0000000000000000;
    TRISG = 0b0000000101000000;                                                 //Rx pin for UART and RS485
    PORTA = PORTB = PORTC = PORTD = PORTE = PORTF = PORTG = 0X0000;
    LATA = LATB = LATC = LATD = LATE = LATF = LATG = 0X0000;

    // Port Change Interrupt Pins Configure For Pulse Input
    CNPU2 = 0x003E;                                                             // RF4 ,RF5 (keys): RD15, RD14, RD13, RD12 (Pulse Input) are pulled up
    CNPU4 = 0x03E0;                                                             // Pulse Input RD8, RD9, RD10, RD11, RD12
    CNPU5 = 0x00C0;                                                             // RF3,RF2 are pulled up
    CNPU6 = 0x0018;                                                             // RF7, RF6 are pulled up
    // UART pins Set-up
    #if (OldBoard == 1)
    RPINR18 = 0x0015;                                                           // UART 1 - GSM and GPRS
    RPOR5 = 0x0300;
   
    RPINR19 = 0x0023;                                                           // UART 2 - RS485
    RPOR13 = 0x0005;
    
    #else
    
    RPINR18 = 0x0015;                                                           // UART 1 - GSM and GPRS
    RPOR13 = 0x0003;
   
    RPINR19 = 0x0023;                                                           // UART 2 - RS485
    RPOR5   = 0x0500;
    
    #endif
    RPOR6 = 0x1200;                                                             // Backlight PWM
    
    
    RS485_Enable = 0;
    // Configure Timers
    TMR1 = CLEAR;                                                               // 1ms once interrupt @ 2
    T1CONbits.TON = SET;
    T1CONbits.TCKPS = SET;                                                      //Prescalar 1:8
    PR1 = 2000;
    // Configure PWM
    T2CON = 0b1000000000010000;                                                 // Timer2 free running FOSC/8 for PWM
    PR2 = 1000;                                                                 // ~1Khz
    OC1CON1 =  0b0000000000001110;                                              // Timer2, Single PWM, TRIGMODE=1
    OC1CON2 =  0b0000000000001100;                                              // No sync, FLTOUT=1
    // Enable Modem
    ConfigureGlobalVariables();
    EnableADC();                                                                // Configure ADC
    EnableI2C();                                                                // Configure I2C 
    EnableUART();                                                               // Configure UART
    EnableRS485();
    EnableInterrupts();
    Init_Ext_EEPROM_Source((WriteI2C)WriteI2C1, (ReadI2C)ReadI2C1,(PageWriteI2C)PageWrite1 , (PageReadI2C)PageRead1 , 0xa0, 0xaa, 0xa4, 0xae);
    Init_LCD();
    Init_RTC_Stack((EWriteI2C)WriteI2C1, (EReadI2C)ReadI2C1);                                        // Configure RTC
    InitRTC_ISL1208();
    // Welcome message and first time power up
    WelcomeMessage();                                                           // First time power up and other startup variable init
    OC1R = Read_Ext_EEPW(0x9e);
    // Read all settings into memory
    ReadConstants();                                                            // Indicate configuration as well as system setup
    // Initialize Buffer - Above settings is required to calculate periodic and other buffer record length.
    if(RS485SlaveID !=  C_TestModeID){
        Init_Buffer_handling();
    }
    else{
        UpdateTimeServerParam = 1;
        // Updating Unit id
        TSZStatus.UID = UnitID;        
    }
    InitGPRS();
}
/* End Function Initialize_Processor() */

#if (C_ApplicationID == 0) 
/* Function CheckSP()- Checks Analog, Flow setpoints and sets alarm bits */
// Inputs: ANSPMode[8] - Setpoint analog warning, ANAlmMode[8] - Setpoint Analog Alarms, RFSPMode[8] - Flow Alarms
// SP: ANSPL[8]-Low Level Warning, ANSPH[8]-High level Warning, ANSPLL[8]-Low Level Alarm, ANSPHH[8]- High Level Alarm
// SP: RFSPL[8] - Low level FR Alarm, RFSPH[8] - High Level FR Alarm
// Outputs: ANWarningFlags for ANalog warnings (8 bits), Alarms[0] for Analog Alarms, Alarms[1] for Flow Alarms

void CheckSP(void) {
	BYTE i, j , RelaysON, T8;
//    float Val;
//    UINT16 MetNum;
    // SPMode: 0-Nop, 1-O/P Below SPL, 2-O/P Above SPH, 3-O/P Below SPH or above SPH, 4-O/p When between SPL and SPH
    // 5-O/p below SPL and OFF when above SPH, 6-O/p above SPH and OFF below SPL
    i = RelaysON = 0;															// 8 Analog Channels
    do {
        // Analog Warning Setpoints
		if(!ANSPMode[i])Bit_Clear(&ANWarningFlags, i);							// No Checks
		else if(ANSPMode[i] < 4){												// Condition 1,2,3
			Alm1 = 0;
			if(Bit_test(ANSPMode[i], 0)){										// Below SPL
				if (Analog[i] < ANSPL[i])Alm1 = 1;
			}
			if(Bit_test(ANSPMode[i], 1)){										// Above SPH
                    if (Analog[i] > ANSPH[i])Alm1 = 1;
			}
			if(Alm1)Bit_Set(&ANWarningFlags, i);									// <SPL or >SPH
			else Bit_Clear(&ANWarningFlags, i);
		}
		else if(ANSPMode[i] == 4){												// >SPL and <SPH
			if((Analog[i] > ANSPL[i]) && (Analog[i] < ANSPH[i]))Bit_Set(&ANWarningFlags, i);
			else Bit_Clear(&ANWarningFlags, i);
		}
		else if (ANSPMode[i] == 5){												// Normal Pump Action
			if(Bit_test(ANWarningFlags, i)){									// Pump Already ON - Make it OFF
				if(Analog[i] > ANSPH[i])Bit_Clear(&ANWarningFlags, i);
			}                                                               
			else{																// Pump Already OFF - Make it ON
				if(Analog[i] < ANSPL[i])Bit_Set(&ANWarningFlags, i);
			}                                                               
		}
		else if(ANSPMode[i] == 6){												// Inverse Pump Action
			if(Bit_test(ANWarningFlags, i)){									// Pump Already ON - Make it OFF
				if(Analog[i] < ANSPL[i])Bit_Clear(&ANWarningFlags, i);
			}
			else{																// Pump Already OFF - Make it ON
				if(Analog[i] > ANSPH[i])Bit_Set(&ANWarningFlags, i);
			}
		}
		else{																	// No Checks
			Bit_Clear(&ANWarningFlags, i);
		}
        // Relay Operation based on warnings
		if(ANSPRelay[i]){
			if(Bit_test(ANWarningFlags, i)){
                Bit_Set(&RelaysON, (ANSPRelay[i]-1));	// Relay ON
//                RF_ANMet[i] = 0;
            }
		}
        
        // Analog Alarm Setpoints
		if(!ANAlmMode[i])Bit_Clear(&Alarms[0], i);								// No Checks		
		else if(ANAlmMode[i] < 4){												// Condition 1,2,3
			Alm1 = 0;
			if(Bit_test(ANAlmMode[i], 0)){										// Below SPLL
				if (Analog[i] < ANSPLL[i])Alm1 = 1;
			}
			if(Bit_test(ANAlmMode[i], 1)){										// Above SPHH
				if (Analog[i] > ANSPHH[i])Alm1 = 1;
			}
			if(Alm1)Bit_Set(&Alarms[0], i);										// <SPLL or >SPHH
			else Bit_Clear(&Alarms[0], i);
		}
		else if(ANAlmMode[i] == 4){												// >SPLL and <SPHH
			if((Analog[i] > ANSPLL[i]) && (Analog[i] < ANSPHH[i]))Bit_Set(&Alarms[0], i);
			else Bit_Clear(&Alarms[0], i);
		}
		else if(ANAlmMode[i] == 5){												// Normal Pump Action
			if(Bit_test(Alarms[0], i)){											// Pump Already ON - Make it OFF
				if(Analog[i] > ANSPHH[i])Bit_Clear(&Alarms[0], i);
			}
			else{																// Pump Already OFF - Make it ON
				if(Analog[i] < ANSPLL[i])Bit_Set(&Alarms[0], i);
			}
		}
		else if(ANAlmMode[i] == 6){												// Inverse Pump Action
			if(Bit_test(Alarms[0], i)){											// Pump Already ON - Make it OFF
				if (Analog[i] < ANSPLL[i])Bit_Clear(&Alarms[0], i);
			}
			else{																// Pump Already OFF - Make it ON
				if (Analog[i] > ANSPHH[i])Bit_Set(&Alarms[0], i);
			}
        } 
		else{																	// No Checks - Safety code
            Bit_Clear(&Alarms[0], i);
		}
		// Relay Operation based on Alarms
		if(ANAlmRelay[i]){
			if(Bit_test(Alarms[0], i))Bit_Set(&RelaysON, (ANAlmRelay[i]-1));		// Relay ON
//            RF_ANMet[i] = 0;
		}

        // Flow Setpoints
		if(!RFSPMode[i])Bit_Clear(&Alarms[1], i);								// No Checks
		else if (RFSPMode[i] < 4){												// Condition 1,2,3
			Alm1 = 0;
			if(Bit_test(RFSPMode[i], 0)){										// Below RFL
				if(RF[i] < RFSPL[i])Alm1 = 1;
			}
			if(Bit_test(RFSPMode[i], 1)){										// Above SPH
				if(RF[i] > RFSPH[i])Alm1 = 1;
			}
			if(Alm1)Bit_Set(&Alarms[1], i);										// <RFL or >RFH
			else Bit_Clear(&Alarms[1], i);
		}
		else if(RFSPMode[i] == 4){												// >RFL and <RFH
			if((RF[i] > RFSPL[i]) && (RF[i] < RFSPH[i]))Bit_Set(&Alarms[1], i);
			else Bit_Clear(&Alarms[1], i);
		}
		else if(RFSPMode[i] == 5){												// Normal Pump Action
			if(Bit_test(Alarms[1], i)){											// Pump Already ON - Make it OFF
				if(RF[i] > RFSPH[i])Bit_Clear(&Alarms[1], i);
			}
			else{																// Pump Already OFF - Make it ON
				if (RF[i] < RFSPL[i])Bit_Set(&Alarms[1], i);
			}
		} else if(RFSPMode[i] == 6){											// Inverse Pump Action
			if(Bit_test(Alarms[1], i)){											// Pump Already ON - Make it OFF
				if (RF[i] < RFSPL[i])Bit_Clear(&Alarms[1], i);
			}
			else{																// Pump Already OFF - Make it ON
				if(RF[i] > RFSPH[i])Bit_Set(&Alarms[1], i);
			}
		}
        else{																	// Safety
            Bit_Clear(&Alarms[1], i);
        }
		// Relay Operation based on Flow Alarms
		if(RFSPRelay[i]){
			if(Bit_test(Alarms[1], i))Bit_Set(&RelaysON, (RFSPRelay[i]-1));		// Relay ON
//            RF_ANMet[i] = 1;
		}
	}while(++i < 8);

	// Set Output Flags
	i = 0;																		// Relays not configured for local can be used for remote ON/OFF
	do{																			// Set or clear only relays that are configured for local operation
		if(!Bit_test(RemoteRelayCtrl,i)){										// Relays Allocated for local operation
			if(Bit_test(RelaysON, i))Bit_Set(&Outputs, i);
			else Bit_Clear(&Outputs, i);
        }
		else{																	// Relays allocated for Remote operation
//			if(Bit_test(RemoteRelayStatus, i))Bit_Set(&Outputs, i);             // NOTE: Server relay operation handled in Command routine
//			else Bit_Clear(&Outputs, i);                                        //       due to sequence number mismatch 
		}
	}while(++i < 8);
	
    // Send ON/OFF changes to server: All changes are saved in memory
    
    T8 = Outputs ^ PrevOutputs;													// Find Changes
    if(T8){
        PrevOutputs = Outputs;
		OutputsON   = (T8 & Outputs) & (~RemoteRelayCtrl);						// All outputs that just turned ON
		OutputsOFF  = (T8 & (~Outputs)) & (~RemoteRelayCtrl);					// All outputs that just turned OFF
//		OutputsON  = (T8 & Outputs) & (RemoteRelayCtrl);						// All outputs that were forced ON
//		OutputsFOFF = (T8 & (~Outputs)) & (RemoteRelayCtrl);					// All outputs that were forced OFF
		i = 0;
		do{
			if(Bit_test(OutputsON, i))LogAsyncData(OutPutSet, (i + 1));				// Output turned ON - Device control
			if(Bit_test(OutputsOFF, i))LogAsyncData(OutPutReSet, (i + 1));			// Output turned OFF - Device control
//			if(Bit_Test(OutputsFON, i))LogAsyncData(OutPutForcedSet, i);		// Output Forced ON - Server control
//			if(Bit_Test(OutputsFOFF, i))LogAsyncData(OutPutForcedReset, i);	    // Output forced OFF - Server control ccmcamr user123
		}while(++i < 8);
	}

	// Save messages for Alarms
	i = 0;
	do{
//        PrevAlarms[i] = 255;
        T8 = Alarms[i] ^ PrevAlarms[i];											// Change in Alarm
		if(T8){
			PrevAlarms[i] = Alarms[i];
			j = 0;
			do{
                if(Bit_test(T8,j)){
                    if(Bit_test(Alarms[i], j)){										// Alarm found
                        LogAsyncData(AlarmSet, ((i*8+j) + 1));
                    }
                    else{
                        LogAsyncData(AlarmReSet, ((i*8+j) + 1));
                    }
                }
			}while(++j < 8);
		}
	}while(++i < 4);

	// Save messages for Errors
	i = 0;
	do{
        T8 = Errors[i] ^ PrevErrors[i];											// Change in Alarm
		if(T8){
			PrevErrors[i] = Errors[i];
			j = 0;
			do{
                if(Bit_test(T8,j)){
                    if(Bit_test(Errors[i], j)){										// Error found
                        LogAsyncData(AlarmSet, ((UINT16)((i*8) + j + 1) + 50000));
                    }
                    else{
                        LogAsyncData(AlarmReSet, ((UINT16)((i*8) + j + 1) + 50000));
                    }
                }
			}while(++j < 8);
		}
	}while(++i < 4);
	    
    if((!SMSFlag)&&(!SendSMSAlertsFlag)){														// Previous SMS sent - currently nothing to send
        i = 0;
		do{
            AlarmsONSMSFlag[i] = AlarmsOFFSMSFlag[i] = ErrorsONSMSFlag[i] = ErrorsOFFSMSFlag[i] = 0x00;
            // Alarms 
            if(DefinedSMSAlarms[i]){
                T8 = Alarms[i] ^ PrevSMSAlarms[i];
                j = 0;
                do{
                    if(Bit_test(DefinedSMSAlarms[i],j)){
                        if(Bit_test(T8,j)){
                            if(Bit_test(Alarms[i],j)){
                                Bit_Set(&AlarmsONSMSFlag[i],j);
                            }
                            else{
                                Bit_Set(&AlarmsOFFSMSFlag[i],j);
                            }
                        }
                    }
                }while(++j < 8);
                PrevSMSAlarms[i] = Alarms[i];
            }
            
            // Errors
            if(DefinedSMSAlarms[i + 4]){
                T8 = Errors[i] ^ PrevSMSErrors[i];
                j = 0;
                do{
                    if(Bit_test(DefinedSMSAlarms[i + 4],j)){
                        if(Bit_test(T8,j)){
                            if(Bit_test(Errors[i],j)){
                                Bit_Set(&ErrorsONSMSFlag[i],j);
                            }
                            else{
                                Bit_Set(&ErrorsOFFSMSFlag[i],j);
                            }
                        }
                    }
                }while(++j < 8);
                PrevSMSErrors[i] = Errors[i];
            }
            if(AlarmsONSMSFlag[i] || AlarmsOFFSMSFlag[i] || ErrorsONSMSFlag[i] || ErrorsOFFSMSFlag[i])
            {
                SendSMSAlertsFlag = 1;                                          // Atleast one transition present - need to send SMS
                SMSFlag = 1;
            }
        }while(++i < 4);
    }
        
    // Modes of Operation
    if(!SendModeOfOperationFlag){
        if(SystemMode != PrevOperationalStatus){
            PrevOperationalStatus   = SystemMode;
            RTUStatusChangeDateTime = MakeDate32(&DateTime);
            RTUStatusChangeSeqId    = ServerModeSeqNum;
            SendModeOfOperationFlag = SET;
        }
    }
}
/* End Function CheckSP() */
#endif

/* Function LogAsyncData() - Stores Output change data */
void LogAsyncData(unsigned char Type, UINT16 EventNumber)
{	// IOType: 0:O/PSet, 1:O/pReset, 2:O/p ForcedSet, 3:O/p ForcedReset, 4:Error/Alarm Set, 5:Error/Alarm Reset, 6:Error/Alarm ForcedSet, 7:Error/Alarm ForcedReset
	UINT16 T16;
	BYTE Tmp[528];																// Analog 8*4, Digital 12*8, MaxRS485 converted buffer 100 * 12
	Serialize32Bit(&Tmp[0], MakeDate32(&DateTime));							// Date/Time LSB first
	if((Type == AlarmSet)||(Type == AlarmReSet)||(Type == OutPutSet)||(Type == OutPutReSet))T16 = 0;														// Device Set, Reset
	else T16 = Read_SeqNo;														// Forced Set, Reset
	Serialize16BitMSB(&Tmp[4], T16);											// Sequence #
	Tmp[6] = Type;
    Serialize16BitMSB(&Tmp[7], EventNumber);                                    //  										
	CreateEventSnapshot(&Tmp[9]);												// Create defined snapshot
	// Buffer ready to store, T16 has total length
    SaveRecord(C_AlarmRecord, &AlarmErrorServerfailRespRecStruct, &TFRecStruct, &Tmp[0]);        //Save the record in EEPROM
}
/* End Function LogAsyncData() */

/* Function CreateEventSnapshot() - Creates the user defined snapshot of variables to be captured */
void CreateEventSnapshot(BYTE *Ptr)
{	BYTE i, j, *Ptr8, RS485DataType;/*, *PTR2;*/
    float F32;
//    double D32;
    SnapShotMetricCount = 0;
	if(SnapshotDef[0]){															// Analog Parameters
		i = 0;
		do{
			if(Bit_test(SnapshotDef[0], i)){									// Analog Channel was included
				Serialize32BitFloatMSB(Ptr, (BYTE *)&Analog[i]);
				Ptr += 4;SnapShotMetricCount += 4;
			}
		}while(++i < 8);
	}
	if(SnapshotDef[1]){															// Flow Parameters
		i = 0;
		do{
			if(Bit_test(SnapshotDef[1], i)){									// Analog Channel was included
				Serialize32BitFloatMSB(Ptr, (BYTE *)&RF[i]);
				Ptr += 4;
                F32 = (float)TF[i];
                Serialize32BitFloatMSB(Ptr, (BYTE *)&F32);
//                D32  = (double)TF[i];
//                D32 += (double)((double)TFAdp[i]/ (double)1000);
//                PTR2  = (BYTE *)&D32;
//              Serialize64BitDoubleMSB(PTR2,Ptr);
//				Ptr += 8;
//                SnapShotMetricCount += 12;
                Ptr += 4;
                SnapShotMetricCount += 8;
			}
		}while(++i < 8);
	}
	i = 0;																		// RS485 Parameters
	do{
		j = 0;
		do{
			if(Bit_test(SnapshotDef[i + 2], j)){									// Selected RS485 Parameter
                if(RS485DisplayIndex[(i * 8) + j] < 255){                       // 
                    Ptr8          = &RS485Param[RS485DisplayIndex[(i * 8) + j]];
                    RS485DataType = RS485DisplayType[(i * 8) + j];
                    if(RS485DataType == C_Uint16){
                        memcpy(Ptr,Ptr8,2);
                        Ptr += 2;SnapShotMetricCount += 2;
                    }
                    else if(RS485DataType == C_Uint32){
                        memcpy(Ptr,Ptr8,4);
                        Ptr += 4;SnapShotMetricCount += 4;
                    }
                    else if(RS485DataType == C_Float){
                        memcpy(Ptr,Ptr8,4);
                        Ptr += 4;SnapShotMetricCount += 4;
                    }
                    else{                                                       // Double
                        memcpy(Ptr,Ptr8,8);
                        Ptr += 8;SnapShotMetricCount += 8;
                    }
                }
                else{
                    break;
                }
			}			
		}while(++j < 8);
	}while(++i < 6);
}
/* End Function CreateEventSnapshot() */
//                            0,  1,  2, 3, 4, 5,  6, 7, 8,  9, 10, 11, 12, 13, 14,  15, 16, 17, 18, 19  20   21 22
UINT16 const Constval1[23] = {25,490,15,495,5,30, 30,30, 30,170,75,  0, 450, 6, 1500, 0, 0,  30, 180,105,110,300,280};
//                           48, 49,  50,  51,  52,  53,  54, 55, 56,57,58,59, 60,61,62,63,64,65,66, 67, 68,69, 70, 71,72,73,  74, 75,76,77,78
UINT16 const Constval2[31] = {0,1536,1536,3072,3072,4608,4608,0, 480,1,  6, 5, 8, 8, 2,  3, 4, 5, 1, 8,  1,  2, 3,  4,  0, 0, 61784,5,1,  0, 0};

/* Function WelcomeMessage() - Loads all defaults into EEPROM for first time power up and displays initial messages */

void WelcomeMessage(void) {
    BYTE i;
    #if (C_ApplicationID == 1)                                                  // TWAD Sump OHT
    BYTE TitleBuf[17];
    #endif
    UINT16 T16;
    UINT32 T32;
    ClearLine(0);
    ClearLine(1);
    DMsg(0, 0, 0);                                                              // GSV MicroTech
    DMsg(1, 0, 1);                                                              // ICG100V5.2 01043
    Delay_ms(1000);
    i = Read_Ext_EEPB(0xF00);                                                   // Dummy read to clear I2C Channel
    Delay_ms(1000);
    i = Read_Ext_EEPB(0xF00);
    if (i == 0x55)DMsg(1, 0, 2);                                                // OK
    else {
        DMsg(1, 0, 3);                                                          // Memory Check Failed
        // code here to Load Defaults, Zero out or maximize the rest
        T16 = 0;                                                                // Load Default values
        do {                                                                    // Analog SET Points
            Write_Ext_EEPW(T16, 400);
            T16 += 2;
            Write_Ext_EEPW(T16,2000);
            T16 += 2;
        } while (T16 < 0x40);
        
        T16 = 0x40;         
        do{
            Write_Ext_EEPW(T16,0);                                              // Digital SET Points & sp modes
            T16 += 2;
        }while(T16 < 0x90);
        
        Write_Ext_EEPW(0x90,1);                                                 // AnalogChannels
        Write_Ext_EEPW(0x92,256);                                               // ConfFlowChan
        Write_Ext_EEPW(0x94,472);                                               // SystemSettings
        Write_Ext_EEPW(0x96,5);                                                 // Log Interval
        Write_Ext_EEPW(0x98,5);                                                 // Comm.Interval
        Write_Ext_EEPW(0x9a,0);                                                 // SMS Interval
        Write_Ext_EEPW(0x9c,1);                                                 // RS485 SlaveID
        
        
        T16 = 0xa0;                                                             // Next Starting address
        do {
            ClrWdt();
            Write_Ext_EEPW(T16, 400);                                           // Process Min
            T16 += 2;
            Write_Ext_EEPW(T16, 2000);                                          // Process Min
            T16 += 2;
        } while (T16 < 0xC0);
        
        T16 = 0xc0;
        do {
            Write_Ext_EEPW(T16,1000);                                           // Flow Parameters
            T16 += 2;
        } while (T16 < 0xd0);
       
        // DP, FLOW FACTOR, RemoteRelayControl, AN FACTOR
        Write_Ext_EEPW(0xd0, 0);                                                // PULSE TYPE
        Write_Ext_EEPW(0xd2, 43690);                                            // Analog DP
        Write_Ext_EEPW(0xd4, 43690);                                            // RF DP
        Write_Ext_EEPW(0xd6, 43690);                                            // TF DP
        Write_Ext_EEPW(0xd8, 0);                                                // AnalogFlowKUnits
        Write_Ext_EEPW(0xdc, 0);                                                // RemoteRelayControl
       
//        Write_Ext_EEPW(0xe0, 1143);                                             // AN#0 Clb 4mA
//        Write_Ext_EEPW(0xe2, 4043);                                             // AN#0 Clb 20mA
//        Write_Ext_EEPW(0xe4, 752);                                              // AN#1 Clb 4mA
//        Write_Ext_EEPW(0xe6, 3679);                                             // AN#1 Clb 20mA
//        Write_Ext_EEPW(0xe8, 739);                                              // AN#2 Clb 4mA
//        Write_Ext_EEPW(0xea, 3671);                                             // AN#2 Clb 20mA
//        Write_Ext_EEPW(0xec, 720);                                              // AN#3 Clb 4mA
//        Write_Ext_EEPW(0xee, 3636);                                             // AN#3 Clb 20mA
//        Write_Ext_EEPW(0xf0, 772);                                              // AN#4 Clb 4mA
//        Write_Ext_EEPW(0xf2, 3715);                                             // AN#4 Clb 20mA
//        Write_Ext_EEPW(0xf4, 780);                                              // AN#5 Clb 4mA
//        Write_Ext_EEPW(0xf6, 3735);                                             // AN#5 Clb 20mA
//        Write_Ext_EEPW(0xf8, 780);                                              // AN#6 Clb 4mA
//        Write_Ext_EEPW(0xfa, 3735);                                             // AN#6 Clb 20mA
//        Write_Ext_EEPW(0xfc, 780);                                              // AN#7 Clb 4mA
//        Write_Ext_EEPW(0xfe, 3735);                                             // AN#7 Clb 20mA
        
        
        T32 = (UINT32)C_UnitID * (UINT32)10;
        T16 = 0x4a0;
        do{
            Write_Ext_EEPDW(T16, T32++);                                        // SID
            T16 += 4;
        }while(T16 < 0x670);
        
        T16 = 0x670;
        do{
            Write_Ext_EEPDW(T16, 14);                                           // Analog Metric
            T16 += 2;
        }while(T16 < 0x680);
        
        do{
            Write_Ext_EEPDW(T16, 2);                                            // Digital Metric
            T16 += 2;
        }while(T16 < 0x690);
        
        do{
            Write_Ext_EEPDW(T16, 0);                                            // RS485 Metric
            T16 += 2;
        }while(T16 < 0x758);
        
        T16 = 0x758;
        do{
            Write_Ext_EEPDW(T16, 0);                                            // RS 485 Queries
            T16 += 4;
        }while(T16 < 0x7a8);
        
        T16 = 0x7a8;
        do{
            Write_Ext_EEPDW(T16, 0);                                            // RS485 Input Datatype/DP
            T16 += 2;
        }while(T16 < 0x80a);
        
        Write_Ext_EEPDW(0x870,C_UnitID);                                        // Unit id
        SetDefaultComParam();                                                   // Write the default string value
        Write_Ext_EEPDW(0x888,0);                                               // PeriodicSMSConfig
        Write_Ext_EEPDW(0x88c,0);                                               // RTU MODE
        
        Write_Ext_EEPDW(0x09f0,0);                                              // Alarm Enabled for SMS1
        Write_Ext_EEPDW(0x09f4,0);                                              // Alarm Enabled for SMS2
        Write_Ext_EEPDW(0x09f8,177);                                              // Periodic Snap shot metric activation config 1 
        Write_Ext_EEPDW(0x09fc,1);                                              // Periodic Snap shot metric activation config 2
        
        Write_Ext_EEPDW(0x0e00,0);                                              // Alarm that need to be sent to server 1
        Write_Ext_EEPDW(0x0e04,0);                                              // Alarm that need to be sent to server 2
        Write_Ext_EEPDW(0x0e08,0);                                              // Periodic SMS Config#1 for RS485 Metrics 1
        Write_Ext_EEPDW(0x0e0c,0);                                              // Periodic SMS Config#1 for RS485 Metrics 2
        
        #if (C_ApplicationID == 1)                                                  // TWAD Sump OHT
        i = 0;
        do{
            Write_Ext_EEPW((i * 2) ,Constval1[i]);
        }while(++i < 23);
        
        i = 0;
        do{
            Write_Ext_EEPW((0x60 + (i * 2)) ,Constval2[i]);
        }while(++i < 31);
        
//        Write_Ext_EEPW(0x72,0);
//        Write_Ext_EEPW(0x76,2);
//        Write_Ext_EEPW(0x74,1);
//        Write_Ext_EEPW(0x78,5);
//        Write_Ext_EEPW(0x7a,6);
//        Write_Ext_EEPW(0x7c,1);
//        Write_Ext_EEPW(0x7e,2);
//        Write_Ext_EEPW(0x80,3);
//        Write_Ext_EEPW(0x82,4);
//        Write_Ext_EEPW(0x84,0);
//        Write_Ext_EEPW(0x86,0);
//        Write_Ext_EEPW(0x88,1);
//        Write_Ext_EEPW(0x8a,2);
//        Write_Ext_EEPW(0x8c,3);
//        Write_Ext_EEPW(0x8e,4);
//        Write_Ext_EEPDW(0x88c,0);
//        Write_Ext_EEPW(0x70,180);
//        Write_Ext_EEPW(0x60,0x0000);
//        Write_Ext_EEPW(0x62,0x0400);
//        Write_Ext_EEPW(0x64,0x0600);
//        Write_Ext_EEPW(0x66,0x0800);
//        Write_Ext_EEPW(0x68,0x0a00);
//        Write_Ext_EEPW(0x6a,0x0c00);
//        Write_Ext_EEPW(0x6c,0x0d00);
//        Write_Ext_EEPW(0x6e,0x0f00);
//        Write_Ext_EEPW(0x08,20);
//        Write_Ext_EEPW(0x0a,20);
//        Write_Ext_EEPW(0x0c,20);
//        Write_Ext_EEPW(0x0e,20);
//        Write_Ext_EEPW(0x10,20);
//        Write_Ext_EEPW(0x00,800);                                               // Pump Stop Level, ANSPL
//        Write_Ext_EEPW(0x02,1400);                                              // Valve Close Level, ANSPH
//        Write_Ext_EEPW(0x04,400);
//        Write_Ext_EEPW(0x06,1600);
//        Write_Ext_EEPW(0x12,15000);
//        Write_Ext_EEPW(0x14,1000);                                              // Pump Start Level
//        Write_Ext_EEPW(0x18,1200);                                              // Valve Open Level
//        Write_Ext_EEPW(0x1c,100);
//        Write_Ext_EEPW(0x1e,100);
//        Write_Ext_EEPW(0x20,100);
//        Write_Ext_EEPW(0x22,120);
//        Write_Ext_EEPW(0x24,20000);
//        Write_Ext_EEPW(0x26,800);
//        Write_Ext_EEPW(0x28,1000);
//        Write_Ext_EEPW(0x2a,3000);
//        Write_Ext_EEPW(0x2c,2500);
        Write_Ext_EEPW(0xd0,0);
        Write_Ext_EEPW(0xd2,1026);
        Write_Ext_EEPW(0xd4,2);
        Write_Ext_EEPW(0xd6,2);
        Write_Ext_EEPW(0xd8,0);
        Write_Ext_EEPW(0xda,C_ValveControlMode);
        Write_Ext_EEPW(0xdc,0);

        Write_Ext_EEPW(0x670,7);
        Write_Ext_EEPW(0x678,15);
        Write_Ext_EEPW(0x67a,14);
        Write_Ext_EEPW(0x67e,30);
        Write_Ext_EEPW(0x680,2);
        
        T32 = (UINT32)C_UnitID * (UINT32)10;
        Write_Ext_EEPDW(0x4a0,(T32 + 5));
        Write_Ext_EEPDW(0x4b0,(T32 + 6));
        Write_Ext_EEPDW(0x4b4,(T32 + 7));
        Write_Ext_EEPDW(0x4bc,(T32 + 5));
        Write_Ext_EEPDW(0x4c0,(T32 + 8));
        
        Write_Ext_EEPDW(0x09f0,0);                                              // Alarm that need to be sent via sms
        Write_Ext_EEPDW(0x09f4,0);                                              // Alarm that need to be sent via sms
        Write_Ext_EEPDW(0x09f8,0x001b1);                                         // Periodic Snap shot metric sent to server 
        Write_Ext_EEPDW(0x09fc,0x0000);                                         // Periodic Snap shot metric sent to server
        Write_Ext_EEPDW(0x0e00,0x17cc);                                         // Alarm that need to be sent to server 
        Write_Ext_EEPDW(0x0e04,0xff00000f);                                     // Error that need to be sent to server
        Write_Ext_EEPDW(0x0e08,0x0000);                                         // Periodic SMS Config#1 for RS485 Metrics
        Write_Ext_EEPDW(0x0e0c,0x0000);                                         // Periodic SMS Config#2 for RS485 Metrics
        
        Write_Ext_EEPW(0xa0,0);
        Write_Ext_EEPW(0xa2,1019);
        
        Write_Ext_EEPW(0xb0,0);
        Write_Ext_EEPW(0xb2,243);
        
        Write_Ext_EEPW(0xb4,0);
        Write_Ext_EEPW(0xb6,253);
        
        T16 = 0x100;
        TitleBuf[0] = 'L';
        TitleBuf[1] = 'V';
        TitleBuf[2] = 'L';
        TitleBuf[3] = ':';
        TitleBuf[4] = ' ';
        TitleBuf[5] = ' ';
        TitleBuf[6] = 'M';
        TitleBuf[7] = 0;

        i = 0;
        do{
            Write_Ext_EEPB(T16++,TitleBuf[i]);
        }while(++i < 8);
        T16 = 0x120;
        TitleBuf[0] = 'A';
        TitleBuf[1] = 'C';
        TitleBuf[2] = ' ';
        TitleBuf[3] = ':';
        TitleBuf[4] = ' ';
        TitleBuf[5] = ' ';
        TitleBuf[6] = 'V';
        TitleBuf[7] = 0;

        i = 0;
        do{
            Write_Ext_EEPB(T16++,TitleBuf[i]);
        }while(++i < 8);
        
        T16 = 0x128;
        TitleBuf[0] = 'B';
        TitleBuf[1] = 'A';
        TitleBuf[2] = 'T';
        TitleBuf[3] = ':';
        TitleBuf[4] = 'V';
        TitleBuf[5] = 'd';
        TitleBuf[6] = 'c';
        TitleBuf[7] = 0;

        i = 0;
        do{
            Write_Ext_EEPB(T16++,TitleBuf[i]);
        }while(++i < 8);
        
        T16 = 0x138;
        TitleBuf[0] = 'V';
        TitleBuf[1] = 'O';
        TitleBuf[2] = 'L';
        TitleBuf[3] = ':';
        TitleBuf[4] = ' ';
        TitleBuf[5] = 'M';
        TitleBuf[6] = '3';
        TitleBuf[7] = 0;

        i = 0;
        do{
            Write_Ext_EEPB(T16++,TitleBuf[i]);
        }while(++i < 8);
        
        
        
	#endif
        
        Delay_ms(1000);
        Write_Ext_EEPB(0xde,C_HW_VERSION);
        Write_Ext_EEPB(0xdf,C_SW_VERSION);
        Write_Ext_EEPB(0xF00, 0x55);
    }
    Delay_ms(500);   

}
/* End Function WelcomeMessage() */

/* Function Init_Buffer_handling() - To Store the record and initialize the record pointers*/
void Init_Buffer_handling() {

    BYTE RecordVal = 0;
    BUFFER_CREDENTIALS Buffer_Credential;

    CalcRecPointers();                                                          //Calculate the recored pointers i.e., calculate the start and end address of the record

    Buffer_Credential.WriteByte_Ptr = (WriteBytMemory)Write_Ext_EEPB;
    Buffer_Credential.WritePage_Ptr = (WritePageMem)EepromPageWrite;
    Buffer_Credential.ReadByte_Ptr = (ReadBytMemory)Read_Ext_EEPB;
    Buffer_Credential.ReadPage_Ptr = (ReadPageMem)Eeprom_Page_read;
    Buffer_Credential.Status = &BuffStatus;

    Init_BufferStack(&Buffer_Credential);                                       // Init Buffer Handling Stack
    // Initialize objects for TFRec, Periodic, Day, Alarm records
    if(TFRecStruct.StartAddr != TFRecStruct.EndAddr){
        RecordVal = InitRecPointers(C_TfRecord, &PerRecStruct, &TFRecStruct, GsmTxBuff);
        UpdateTotalFlow(RecordVal);
    }
    
    if(AlarmErrorServerfailRespRecStruct.StartAddr != AlarmErrorServerfailRespRecStruct.EndAddr){
        InitRecPointers(C_AlarmRecord, &AlarmErrorServerfailRespRecStruct, &TFRecStruct, GsmTxBuff);
    }
    
    if(PerRecStruct.StartAddr != PerRecStruct.EndAddr){
        InitRecPointers(C_PeriodicRecord, &PerRecStruct, &TFRecStruct, GsmTxBuff);
    }
//    if(DayRecStruct.StartAddr != DayRecStruct.EndAddr){
//        InitRecPointers(C_DayRecord, &DayRecStruct, &TFRecStruct, GsmTxBuff);
//    }
    
    

}
/* End Function Init_Buffer_handling() */

/* Function CalcRecPointer() - To calculate the TF/Periodic/Day/Alarm record pointer*/
void CalcRecPointers() {
    UINT16 T8, i;
    UINT16 T16;
    UINT32 T32; 

    /**
     * TF Record Storage for Power Fail
     */
    
    TFRecStruct.StartAddr = C_TFPFStorageStartAddress;
    
    T8 = AnFlowCount + DigFlowCount;
    if (T8){
        TFRecStruct.RecSize = (T8 * 8) /* TF(4)*/ + 4 /*Date & Time*/ + 2 /*CRC*/;
        T16 = TFRecStruct.RecSize * C_TFBufferRecSize;                          // 60 Records - Withstand upto 11.4 years
        TFRecStruct.EndAddr = T16 + TFRecStruct.StartAddr;                      // 61st record Start address
    
    } 
    else{
        TFRecStruct.EndAddr = TFRecStruct.StartAddr;
    }                                                                          //Start address of the Day Record
    /**
     * Day Record
     */
//    DayRecStruct.StartAddr = TFRecStruct.EndAddr;                               // Add this with TFStorage Last Address
//    if(T8){
//        DayRecStruct.RecSize = (T8 * 8) + 4 /*DD MM YY */ + 2 /* CRC */;
//    } 
//    else DayRecStruct.RecSize = 0;
//    T16 = DayRecStruct.RecSize * C_DAYBufferRecSize;                                            // 60 Records
//    DayRecStruct.EndAddr = T16 + DayRecStruct.StartAddr;                        // 61st record address
//    DayRecStruct.ReadbyteLoc = 3;//(T8 * 4) - 1;
//    /* CRC */
//    DayRecStruct.TotNumOfRecords = C_DAYBufferRecSize;
//    DayRecStruct.Readbit = 7;
//    DayRecStruct.BlockToSend = 1;
    
    // Alarms 
    AlarmErrorServerfailRespRecStruct.StartAddr       = C_AlarmRecStartAddress;
    AlarmErrorServerfailRespRecStruct.RecSize         = 4 /*DD MM YY */ +  SnapShotMetricCount /* Snap shot metrics */+ 9  + 2 /* CRC */;
//    T16 = AlarmErrorServerfailRespRecStruct.RecSize * C_AlarmErrorServerfailRespBufferRecSize;
    T32 = C_AlarmRecEndAddress - C_AlarmRecStartAddress;
    AlarmErrorServerfailRespRecStruct.TotNumOfRecords = (T32) / AlarmErrorServerfailRespRecStruct.RecSize;
    AlarmErrorServerfailRespRecStruct.EndAddr = C_AlarmRecEndAddress - (T32 % AlarmErrorServerfailRespRecStruct.RecSize);
    AlarmErrorServerfailRespRecStruct.Readbit     = 7;
    AlarmErrorServerfailRespRecStruct.ReadbyteLoc = 3;
    AlarmErrorServerfailRespRecStruct.BlockToSend = 1;
    
    /**
     * Periodic Record
     */
    // Calculate the No of channels selected for analog
    //Calculate PeriodicStorageStartaddress
    PerRecStruct.StartAddr = C_AlarmRecEndAddress;
    //Calculate PerRecord size
    // Flow Channels in Bytes(RF(4),TF(4))
    // Analog Channel Bytes(float variable))
    #if(C_ApplicationID == 0)
    T8 *= 12;
    #else
    T8 *= 8;
    #endif
    i = 0;
    do{
        if(Bit_test(ConfiguredANChannels, i)){
            T8 += 4;
        }
    }while(++i < 8);
    
    PerRecStruct.RecSize = 4/* Datetime*/ + T8 + RS485MetricDataLength  + 2 /*CRC*/; // Calculate the No of bytes to be stored during periodic record storage
    //calculate ToatlPeriodirecords
    T32 = C_EEPROMLastAddress - PerRecStruct.StartAddr;                         // First Calculate the No of bytes allocated in EEPROM
    PerRecStruct.TotNumOfRecords = T32 / PerRecStruct.RecSize;                  // Now the Records That can be accommodated in that space
    //Calculate PerRecEndAddress
    PerRecStruct.EndAddr = C_EEPROMLastAddress - (T32 % PerRecStruct.RecSize);
//    T32 = PerRecStruct.TotNumOfRecords * PerRecStruct.RecSize;
//    PerRecStruct.EndAddr = T32 + PerRecStruct.StartAddr;
    //ReadByte Location of Periodic Record
    PerRecStruct.ReadbyteLoc = 3;

    PerRecStruct.Readbit = 7;
    PerRecStruct.BlockToSend = 1;                                               //Block length is need to discuss


}
/* End Function CalcRecPointers() */

/* Function SendRS485Query() - Sends Cyclic 20 queries 1 per call */
void SendRS485Query(void) {
    UINT16 CRC;

    if (Bit_test(Errors[2], 4)){												// RS485 Buffer length exceeded
        RS485QueryCount = RS485WordsExpected = RS485BufPos = 0;					// Buffer position initialized for length error        
    }
    if (++RS485QueryCount >= MaxQueryCount){
        RS485QueryCount = RS485BufPos = RS485WordsExpected = 0;
    }                                                                           // Buffer position initialized
    RS485TxBuf[0] = RS485Query[RS485QueryCount].SlaveID;                        // Slave ID
    RS485TxBuf[1] = RS485Query[RS485QueryCount].ReadWriteCmd;                   // Read / Write Function
    RS485TxBuf[2] = Make8(RS485Query[RS485QueryCount].StartAddress, 1);         // MSB of Address
    RS485TxBuf[3] = Make8(RS485Query[RS485QueryCount].StartAddress, 0);         // LSB of Address
    RS485TxBuf[4] = 0;                                                          // MSB of length
    RS485TxBuf[5] = RS485Query[RS485QueryCount].Length;                         // LSB of Length
    CRC = CalcCRC((BYTE *)&RS485TxBuf, 6);                                      // CRC
    RS485TxBuf[6] = Make8(CRC, 0);                                              // LSB of CRC
    RS485TxBuf[7] = Make8(CRC, 1);                                              // MSB of CRC
    RS485WordsExpected = RS485Query[RS485QueryCount].Length;                    // No of words expected to receive for this query
    RS485BufPos = RS485LenIndex[RS485QueryCount];                               // Set the RS485BufPos
    // code to Send the buffer
    RS485_Enable = 1;
    SendData_UART2_24Series(RS485TxBuf,8);                                      // RS485 Data Send
    RS485_Enable = 0;
}
/* End Function SendRS485Query() */

/* Function ParseRS485Msg() - Parses the RS485 message and stores it in the RS485DataBuf buffer */
void ParseRS485Msg(void) {
    UINT16 CRC, i;
    UINT16_VAL ST16;
    BYTE RS485ResponseLength, DataBytesExpected = 0;

    if (RS485QueryCount != 0xff) {
        RS485MsgReceived = RS485ResponseLength = 0;
        DataBytesExpected = RS485WordsExpected * 2;                             // No of words expected * 2
        RS485ResponseLength = 1 + 1 + 1 + DataBytesExpected + 2;                // Length of response expected from slave
        if (RS485RcvCount >= RS485ResponseLength) {                             // May be a valid message
            if(RS485Query[RS485QueryCount].SlaveID != 0) {                                 // Slave ID Check
                if (RS485RcvBuf[0] == RS485Query[RS485QueryCount].SlaveID) {               // Slave ID Match
                    if (RS485RcvBuf[1] == 3) {                                  // Function Match
                        CRC = CalcCRC((BYTE *)&RS485RcvBuf, (RS485ResponseLength - 2));
                        ST16.byte.LB =  RS485RcvBuf[RS485ResponseLength - 2]; 
                        ST16.byte.HB =  RS485RcvBuf[RS485ResponseLength - 1]; 
                        if (CRC == ST16.Val)RS485MsgReceived = 1;                    // Valid Message received
                    }
                }
            }
        }
        else{
            if(++RS485RecErrorCounter[RS485QueryCount] > 60){
                Bit_Set(&Errors[RS485QueryCount / 8], (RS485QueryCount % 8));
            }
        }
    }
    // Parse Words and put in buffer
    if (RS485MsgReceived) {                                                     // Parse now
        i = 0;
        do {
            if (RS485BufPos < C_RS485DataBufLength) {                           // To prevent overflow
                RS485RawDataBuf[RS485BufPos++] = RS485RcvBuf[i + 3];
            } 
            else {
                Bit_Set(&Errors[2], 4);                                         // Buffer Length Exceeded - Should be cleared by user
                break;
            }
        } while (++i < DataBytesExpected);
        ConvertRS485Data();
    }
}

/* Function ConvertRS485Data() - Converts raw words received to metric data */
void ConvertRS485Data(void) {
    BYTE i, *ResultPtr, *Ptr8, Offset = 0, WriteIndex, *InputDataTypePtr;
    BYTE InputDP, InputType;
    ResultPtr = (BYTE *)RS485Param;                                                     // Start of result register
    Ptr8 = (BYTE *)RS485RawDataBuf;                                                     // Start Position of RS485 Raw buffer
    InputDataTypePtr = RS485InputDataType;
    i = WriteIndex = 0;
    do {
        InputType   = InputDataTypePtr[1];
        InputDP     = InputDataTypePtr[0];
        // Convert data as per metric selected
        if ((RSMetric[i] == 1) || (RSMetric[i] == 9)) {                         // Date/Time and all 32 bit numbers
            //Offset = ConvertToUINT32(Ptr8, InputDataTypePtr, ResultPtr);        // Take Data from Ptr8, convert as per input type and save it to ResultPtr. This function know how many words to take depending on RS485RcvMetric
            Offset = ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Uint32,InputDP);
            WriteIndex = 4;                                                     // Result is 4 bytes
            InputDataTypePtr += 2;
        }else if(RSMetric[i] == 2){
            Offset = ConvertToFlow(Ptr8, InputDataTypePtr, ResultPtr,0);
            WriteIndex = 8; 
            InputDataTypePtr += 4;
        }else if (RSMetric[i] == 13) {                                         // Power structure
            Offset = ConvertToPower(Ptr8, InputDataTypePtr, ResultPtr);
            WriteIndex = 48;                                                    // 60 bytes after conversion
            InputDataTypePtr += 22;
        } else if ((RSMetric[i] < 8) || ((RSMetric[i] > 9) && (RSMetric[i] < 16))) { // RF - Level: All Float
            //Offset = ConvertToFloat(Ptr8, InputDataTypePtr, ResultPtr);
            Offset = ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Float,InputDP);
            WriteIndex = 4;                                                     // Result is 4 bytes
            InputDataTypePtr += 2;
        } else if ((RSMetric[i] == 8) || ((RSMetric[i] > 15) && (RSMetric[i] < 21))) { // Flags, IntNumbers 16 bit
            //Offset = ConvertToUINT16(Ptr8, InputDataTypePtr, ResultPtr);
            Offset = ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Uint16,InputDP);
            WriteIndex = 2;                                                     // 2 bytes
            InputDataTypePtr += 2;
        } else if((RSMetric[i] == 23)){                                         // New RF TF added
            Offset = ConvertToFlow(Ptr8, InputDataTypePtr, ResultPtr,1);
            WriteIndex = 12; 
            InputDataTypePtr += 4;
            
        }
        if (((ResultPtr + WriteIndex) >= ((BYTE *) RS485Param + 400)) || ((Ptr8 + Offset) >= ((BYTE *) RS485RawDataBuf + 200))) { //Check Point For both ResultPtr and Ptr8
            Bit_Set(&Errors[2], 4);
            break;
        } else {
            ResultPtr += WriteIndex;
            Ptr8 += Offset;
        }
    } while (++i < MaxRS485Metrics);                                            // 100 Parameters possible - But user configured MaxRS485Metrics
}
/* End Function ConvertRS485Data() */

/* Function ConvertToPower() - Converts input stream to Power type metric */
BYTE ConvertToPower(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr) {
    BYTE i, Offset = 0, InputType, InputDP,Retval;
    Retval = 0;
    i = 0;                                                                      // Convert Voltage, Current, KW, KVA - 3 phases each
    do {
        InputType   = *DataType++;
        InputDP     = *DataType++;
        Offset      = ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Float, InputDP);
        Ptr8       += Offset;
        Retval     += Offset;
        ResultPtr  += 4;
    }while(++i < 11);
    
//    InputType   = *DataType++;
//    InputDP     = *DataType++;
//    Offset      = ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Double, InputDP);
//    Ptr8       += Offset;
//    Retval     += Offset;
//    ResultPtr  += 8;
    //Offset      = ; 
    
/*
    // Convert Voltage[3], Current[3], KW[3], KVA[3], PF, Frequency, Energy
    i = 0;                                                                      // Convert Voltage, Current, KW, KVA - 3 phases each
    do {
        DP = *DataType & 0x03;                                                  // LSB h
        InputType = *DataType;
        InputType >>= 2;                                                        // Bit2-4 has input data type		
        if(InputType == C_UINT16){                                              // Input in 16 bit
            DeSerialize16Bit(Ptr8, &T16);
            f = (float) T16;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 2;
            Ptr8 += 2;
        }
		else if(InputType == C_UINT16LF){										// LSB First
            DeSerialize16Bit(Ptr8, &T16);
            f = (float) T16;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloat(ResultPtr, TmpPtr);                             //Results are in stored in the buffer
            Offset += 2;
            Ptr8 += 2;			
		}
		else if(InputType == C_SINT16){                                         // Input in signed 16 bit
            TmpPtr = (BYTE *)&ST16;
            j = 0;
            do {
                *TmpPtr++ = *Ptr8++;
            } while (++j < 2);
            f = (float) ST16;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 2;
        }
		else if(InputType == C_SINT16LF){
            TmpPtr = (BYTE *)&ST16;
			TmpPtr += 2;
            j = 0;
            do {
                *TmpPtr-- = *Ptr8++;
            }while (++j < 2);
            f = (float) ST16;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 2;			
		}
        else if(InputType == C_UINT32){                                         // Input in 32 bit
            DeSerialize32Bit(Ptr8, (UINT32 *)&T32);
            f = (float) T32;
            f /= Pow10[DP];
            TmpPtr =(BYTE *) &f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 4;
            Ptr8 += 4;
        }
        else if(InputType == C_UINT32LF){                                       // Input in 32 bit for PowerMeter(ACEM Formate)
            TempBuf[1] = *Ptr8++;
            TempBuf[0] = *Ptr8++;
            TempBuf[3] = *Ptr8++;
            TempBuf[2] = *Ptr8++;
            DeSerialize32Bit((BYTE *)&TempBuf[0],(UINT32 *)&T32);
            f = (float) T32;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 4;
            Ptr8 += 4;
        }
        else if(InputType == C_SINT32){                                         // Input in signed 32 bit
            TmpPtr = (BYTE *)&ST32;
            j = 0;
            do {
                *TmpPtr++ = *Ptr8++;
            } while (++j < 4);
            f = (float) ST32;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 4;
        }
		else if(InputType == C_SINT32LF){
            TmpPtr = (BYTE *)&ST32;
            TmpPtr[1] = *Ptr8++;
            TmpPtr[0] = *Ptr8++;
            TmpPtr[3] = *Ptr8++;
            TmpPtr[2] = *Ptr8++;
            f = (float) ST32;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 4;
            
			* Write code *
		}
        else if(InputType == C_Float){                                          // Input in float
            j = 4;
            while(j--){
                ResultPtr[j] = *Ptr8++;                                         // Store MSB in the ResultPtr
            }
            Offset += 4;
        }
		else if(InputType == C_floatLF){
			* Write code *
            ResultPtr[1] = *Ptr8++;
            ResultPtr[0] = *Ptr8++;
            ResultPtr[3] = *Ptr8++;
            ResultPtr[2] = *Ptr8++;
            Offset += 4;
		}
        DataType++;                                                             //Increment the pointer for next step
        if (((ResultPtr + 4) >= ((BYTE *) RS485Param + 400)) || (Ptr8 >= ((BYTE *) RS485RawDataBuf + 200))) { //Check Point For the both the ResultPtr and Ptr8
            Alarms[4] = Bit_Set(Alarms[4], 4);
            break;
        } else {
            ResultPtr += 4;
        }
    } while (++i < 11);*/
    return Retval;
}
/* End Function ConvertToPower() */
/**/
BYTE ConvertToFlow(BYTE *Ptr8, BYTE *InputDataTypePtr, BYTE *ResultPtr, BYTE Type)
{
    BYTE Offset;
    BYTE InputType, InputDP;
    InputDP   = *InputDataTypePtr++;
    InputType = *InputDataTypePtr++;
    Offset      = ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Float, InputDP);
    Ptr8       += Offset;
    ResultPtr  += 4;
    InputDP     = *InputDataTypePtr++;
    InputType   = *InputDataTypePtr++;
    if(Type){
        Offset      += ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Double, InputDP);
        //Offset      = 12;
    }
    else{
        Offset      += ConvertInputDTtoMetricT(Ptr8,ResultPtr,InputType,C_Float, InputDP);
        //Offset      = 8;
    }
        //ResultPtr  += 8;
    
    
    return Offset;
}
/**/
/* Function ConvertToFloat() - Converts a datatype given into the metric define and stores in buffer pointed by input pointer *
BYTE ConvertToFloat(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr) {
    BYTE i, *TmpPtr, DP, InputType;
    UINT16 T16;
    INT16 ST16;
    UINT32 T32;
    INT32 ST32;
    float f;

    DP = *DataType & 0x03;                                                      // LSB has DP
    InputType = *DataType;
    InputType >>= 2;                                                            // Bit2-4 has input data type	
    if(InputType == C_Float){                                                   // Already in float
        i = 4;
        while(i--){
            ResultPtr[i] = *Ptr8++;                                             // Store MSB in the ResultPtr
        }
        return 4;                                                               // Only 1 Receive data type considered
    }
	else if(InputType == C_floatLF){
		* Write code *
        ResultPtr[1] = *Ptr8++;
        ResultPtr[0] = *Ptr8++;
        ResultPtr[3] = *Ptr8++;
        ResultPtr[2] = *Ptr8++;
        return 4;
	}
	else if(InputType == C_UINT32){                                             // In unsigned 32 bit format
        DeSerialize32Bit(Ptr8, &T32);
        f = (float) T32;
        f /= Pow10[DP];
        TmpPtr = (BYTE *)&f;
        Serialize32BitFloatMSB(ResultPtr, TmpPtr);                              //Results are in stored in the buffer
        return 4;
    }
	else if(InputType == C_UINT32LF){
		* Write code *
	}
	else if(InputType == C_SINT32){                                             // In signed 32 bit format
        TmpPtr =(BYTE *) &ST32;
        i = 0;
        do {
            *TmpPtr++ = *Ptr8++;
        } while (++i < 4);
        f = (float) ST32;
        f /= Pow10[DP];
        TmpPtr = (BYTE *)&f;
        Serialize32BitFloatMSB(ResultPtr, TmpPtr);                              //Results are in stored in the buffer
        return 4;
    }
	else if(InputType == C_SINT32LF){
		* Write code *
	}
	else if(InputType == C_UINT16){                                             // Data in unsigned 16 bit form
        DeSerialize16Bit(Ptr8, &T16);
        f = (float) T16;
        f /= Pow10[DP];
        TmpPtr = (BYTE *)&f;
        Serialize32BitFloatMSB(ResultPtr, TmpPtr);                              //Results are in stored in the buffer
        return 2;                                                               // Only 1 considered
    }
	else if(InputType == C_UINT16LF){
		 Write code *
	}
	else if(InputType == C_SINT16){                                             // Data in signed 16 bit form
        TmpPtr = (BYTE *)&ST16;
        i = 0;
        do {
            *TmpPtr++ = *Ptr8++;
        } while (++i < 2);
        f = (float) ST16;
        f /= Pow10[DP];
        TmpPtr = (BYTE *)&f;
        Serialize32BitFloatMSB(ResultPtr, TmpPtr);                              //Results are in stored in the buffer
        return 2;                                                               // Only 1 considered
    }
	else if(InputType == C_SINT16LF){
		* Write code *
	}
    return 0;
}
* End Function ConvertToFloat() */

/* Function ConvertToUINT16() - Converts a datatype given into the metric define and stores in buffer pointed by input pointer *
BYTE ConvertToUINT16(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr) {
    BYTE InputType;

    InputType = *DataType;
    InputType >>= 2;

    if(InputType == C_UINT16){                                                  // Data in unsigned 16 bit format
        ResultPtr[1] = *Ptr8++;
        ResultPtr[0] = *Ptr8++;
        return 2;                                                               // Only 1 considered
    }
	else if(InputType == C_UINT16LF){
        ResultPtr[0] = *Ptr8++;
        ResultPtr[1] = *Ptr8++;
        return 2;                                                               // Only 1 considered
	}
    // All other conditions not handled now 
    return 0;                                                                   // Not handled
}

 End Function ConvertToUINT16() */

BYTE Make8(UINT32 Data, BYTE Offset) {
    BYTE return_Val = 0;
    UINT32_VAL Temp;

    Temp.Val = Data;
    if (!Offset)
        return_Val = Temp.byte.LB;
    else if (Offset == 1)
        return_Val = Temp.byte.HB;
    else if (Offset == 2)
        return_Val = Temp.byte.UB;
    else if (Offset == 3)
        return_Val = Temp.byte.MB;

    return return_Val;
}

/* Function ConvertToUINT32() - Converts a datatype given into the metric define and stores in buffer pointed by input pointer *
BYTE ConvertToUINT32(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr)	* AG - Have to test *
{
    BYTE i, *TmpPtr, InputType;
    UINT16 T16 = 0;
    UINT32 T32 = 0;

    InputType = *DataType;
    InputType >>= 2;

    if(InputType == C_UINT32LF){			                                        // Received data type is 32 bit
        i = 4;
        while(i--){
            ResultPtr[i] = *Ptr8++;                                             // Store MSB First in ResultPtr
        }
        return 4;                                                               // Only 1 receive data type taken
    }
	else if(InputType == C_UINT32){											// LSB First
		i = 4;
		while(i--){
			ResultPtr[4-i] = *Ptr8++;
		}
		return 4;
	}
	else if(InputType == C_UINT16){                                             // Data in unsigned 16 bit format
        DeSerialize16Bit(Ptr8, &T16);
        T32 = (UINT32) T16;
        TmpPtr = (BYTE *)&T32;
        Serialize32Bit(ResultPtr, T32);			                            //Results are in stored in the buffer
        return 2;                                                               // Only 1 word considered
    }
	else if(InputType == C_UINT16LF){											// LSB First
		//DeSerialize16BitMSB(Ptr8, &T16);
        T32 = (UINT32) T16;
        TmpPtr = (BYTE *)&T32;
        Serialize32BitMSB(ResultPtr, T32);			                        //Results are in stored in the buffer
        return 2;                                                               // Only 1 word considered		
	}
    // All other conditions not handled now
    return 0;                                                                   // Not handled
}
 End Function ConvertTo32bit() */


/* Function ConvertInputDTtoMetricT() */
BYTE ConvertInputDTtoMetricT(BYTE *RawDataPtr, BYTE *ConvertedDataPtr, BYTE InputDataType, BYTE DataType, BYTE DecimalPoint)
{
    BYTE Index0, Index1, Index2, Index3, Index4, Index5, Index6, Index7,Sign, Retval, *Ptr, Flag;
    float F;
    double D;
    UINT16 UT16;
    UINT32 UT32;
    INT16 ST16;
    INT32 ST32;
    
    Index0 = Index1 = Index2 = Index3 = 4;                                      // default index is 4 to avoid junk  
    Index4 = Index5 = Index6 = Index7 = 4;
    Sign   = 0;                                                                 // default is unsigned type
    Retval = 0;       
    switch(InputDataType){
        
        case C_SINT16MF:     
            Sign   = 1;
            
        case C_UINT16MF:     
            Index0 = 1;
            Index1 = 0;
            Retval = 2;
            break;
            
        case C_SINT32MF:   
            Sign   = 1;
            
        case C_UINT32MF:  
//            Index0 = 3;
//            Index1 = 2;
//            Index2 = 1;
//            Index3 = 0;
//            Retval = 4;
//            break;
            
        case C_FloatMF:    
            Index0 = 3;
            Index1 = 2;
            Index2 = 1;
            Index3 = 0;
            Retval = 4;
            break;
            
        case C_SINT16LF:  
            Sign   = 1;
            
        case C_UINT16LF:   
            Index0 = 0;
            Index1 = 1;
            Retval = 2;
            break;
            
        case C_SINT32LF:  
            Sign   = 1;
            
        case C_UINT32LF:      
//            Index0 = 0;
//            Index1 = 1;
//            Index2 = 2;
//            Index3 = 3;
//            Retval = 4;
//            break;
            
        case C_FloatLF:     
            Index0 = 0;
            Index1 = 1;
            Index2 = 2;
            Index3 = 3;
            Retval = 4;
            break;
            
        case C_SINT32WAMF:   
            Sign   = 1;
            
        case C_UINT32WAMF:  
//            Index0 = 1;
//            Index1 = 0;
//            Index2 = 3;
//            Index3 = 2;
//            Retval = 4;
//            break;
            
        case C_FloatWAMF:     
            Index0 = 1;
            Index1 = 0;
            Index2 = 3;
            Index3 = 2;
            Retval = 4;
            break;
            
        case C_SINT32WALF:   
            Sign   = 1;
            
        case C_UINT32WALF:
//            Index0 = 0;
//            Index1 = 1;
//            Index2 = 2;
//            Index3 = 3;
//            Retval = 4;
//            break;
            
            
        case C_FloatWALF:
            Index0 = 0;
            Index1 = 1;
            Index2 = 2;
            Index3 = 3;
            Retval = 4;
            break;
            
        case C_DoubleMF:
            Index0 = 7;
            Index1 = 6;
            Index2 = 5;
            Index3 = 4;
            Index4 = 3;
            Index5 = 2;
            Index6 = 1;
            Index7 = 0;
            Retval = 8;
            break;
        
        case C_DoubleLWF:
        case C_DoubleLF:
            Index0 = 0;
            Index1 = 1;
            Index2 = 2;
            Index3 = 3;
            Index4 = 4;
            Index5 = 5;
            Index6 = 6;
            Index7 = 7;
            Retval = 8;
            break;
        
//        case C_DoubleLWF:
//            Index0 = 6;
//            Index1 = 7;
//            Index2 = 4;
//            Index3 = 5;
//            Index4 = 2;
//            Index5 = 3;
//            Index6 = 0;
//            Index7 = 1;
//            Retval = 8;
//            break;
        
        case C_DoubleMWF:
            Index0 = 1;
            Index1 = 0;
            Index2 = 3;
            Index3 = 2;
            Index4 = 5;
            Index5 = 4;
            Index6 = 7;
            Index7 = 6;
            Retval = 8;
            break;
        
            
        default:
        
            break;
             
    }
    
    
    if(DataType == C_Uint16){
        ConvertedDataPtr[1] = RawDataPtr[Index0];
        ConvertedDataPtr[0] = RawDataPtr[Index1];
        //Retval = 2;
    }
    else if(DataType == C_Uint32){
        if(InputDataType < C_UINT32MF){
            ConvertedDataPtr[3] = RawDataPtr[Index0];
            ConvertedDataPtr[2] = RawDataPtr[Index1];
            ConvertedDataPtr[1] = 0;
            ConvertedDataPtr[0] = 0;
        }
        else if(InputDataType < C_FloatWAMF){
            ConvertedDataPtr[3] = RawDataPtr[Index0];
            ConvertedDataPtr[2] = RawDataPtr[Index1];
            ConvertedDataPtr[1] = RawDataPtr[Index2];
            ConvertedDataPtr[0] = RawDataPtr[Index3];
        }
//        else{
//            Ptr = &F; 
//            Ptr[0] = RawDataPtr[Index0];
//            Ptr[1] = RawDataPtr[Index1];
//            Ptr[2] = RawDataPtr[Index2];
//            Ptr[3] = RawDataPtr[Index3];
//            
//            UT32   = (float)F;
//            Ptr    = &UT32; 
//            
//            ConvertedDataPtr[0] = Ptr[0];
//            ConvertedDataPtr[1] = Ptr[1];
//            ConvertedDataPtr[2] = Ptr[2];
//            ConvertedDataPtr[3] = Ptr[3];
//        }
        //Retval = 4;
    }
    else if(DataType == C_Float){
        Flag = 0;
        if(InputDataType < C_UINT32MF){
            if(Sign){
                Ptr = (BYTE *)&ST16;
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                F = (float)ST16;
                F /= Pow10[DecimalPoint]; 
            }
            else{
                Ptr = (BYTE *)&UT16;
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                F = (float)UT16;
                F /= Pow10[DecimalPoint]; 
            }
        }
        else if(InputDataType < C_FloatWAMF){
            if(Sign){
                Ptr = (BYTE *)&ST32;
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                Ptr[2] = RawDataPtr[Index2];
                Ptr[3] = RawDataPtr[Index3];
                F = (float)ST32;
                F /= Pow10[DecimalPoint]; 
            }
            else{
                Ptr = (BYTE *)&UT32; 
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                Ptr[2] = RawDataPtr[Index2];
                Ptr[3] = RawDataPtr[Index3];
                F = (float)UT32; 
                F /= Pow10[DecimalPoint]; 
            }
        }
        else if(InputDataType < C_DoubleMF){
            Ptr = (BYTE *)&F;
            Ptr[0] = RawDataPtr[Index0];
            Ptr[1] = RawDataPtr[Index1];
            Ptr[2] = RawDataPtr[Index2];
            Ptr[3] = RawDataPtr[Index3];                                                                            
        }
        else{
            Ptr = (BYTE *)&D;
            Ptr[0] = RawDataPtr[Index0];
            Ptr[1] = RawDataPtr[Index1];
            Ptr[2] = RawDataPtr[Index2];
            Ptr[3] = RawDataPtr[Index3]; 
            Ptr[4] = RawDataPtr[Index4];
            Ptr[5] = RawDataPtr[Index5];
            Ptr[6] = RawDataPtr[Index6];
            Ptr[7] = RawDataPtr[Index7]; 
            F = D;
        }
        Ptr = (BYTE *)&F;
        ConvertedDataPtr[3] = Ptr[0];
        ConvertedDataPtr[2] = Ptr[1];
        ConvertedDataPtr[1] = Ptr[2];
        ConvertedDataPtr[0] = Ptr[3];                                                                                
        //Retval = 4;
    }
    else{
        Flag = 0;
        if(InputDataType < C_UINT32MF){
            if(Sign){
                Ptr = (BYTE *)&ST16;
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                D = (double)ST16;
                D /= Pow10[DecimalPoint]; 
            }
            else{
                Ptr = (BYTE *)&UT16;
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                D = (double)UT16;
                D /= Pow10[DecimalPoint]; 
            }
        }
        else if(InputDataType < C_FloatWAMF){
            if(Sign){
                Ptr = (BYTE *)&ST32;
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                Ptr[2] = RawDataPtr[Index2];
                Ptr[3] = RawDataPtr[Index3];
                D = (double)ST32;
                D /= Pow10[DecimalPoint]; 
            }
            else{
                Ptr = (BYTE *)&UT32; 
                Ptr[0] = RawDataPtr[Index0];
                Ptr[1] = RawDataPtr[Index1];
                Ptr[2] = RawDataPtr[Index2];
                Ptr[3] = RawDataPtr[Index3];
                D = (double)UT32; 
                D /= Pow10[DecimalPoint]; 
            }
        }
        else if(InputDataType < C_DoubleMF){
            Ptr = (BYTE *)&F;
            Ptr[0] = RawDataPtr[Index0];
            Ptr[1] = RawDataPtr[Index1];
            Ptr[2] = RawDataPtr[Index2];
            Ptr[3] = RawDataPtr[Index3];   
            D = (double)F;
        }
        else{
            Ptr = (BYTE *)&D;
            Ptr[0] = RawDataPtr[Index0];
            Ptr[1] = RawDataPtr[Index1];
            Ptr[2] = RawDataPtr[Index2];
            Ptr[3] = RawDataPtr[Index3]; 
            Ptr[4] = RawDataPtr[Index4];
            Ptr[5] = RawDataPtr[Index5];
            Ptr[6] = RawDataPtr[Index6];
            Ptr[7] = RawDataPtr[Index7]; 
            //F = D;
        }
        Ptr = (BYTE *)&D;
        ConvertedDataPtr[7] = Ptr[0];
        ConvertedDataPtr[6] = Ptr[1];
        ConvertedDataPtr[5] = Ptr[2];
        ConvertedDataPtr[4] = Ptr[3]; 
        ConvertedDataPtr[3] = Ptr[4];
        ConvertedDataPtr[2] = Ptr[5];
        ConvertedDataPtr[1] = Ptr[6];
        ConvertedDataPtr[0] = Ptr[7]; 
    }
    return Retval;
}
/*END Function ConvertInputDTtoMetricT*/






/* Function DisplayLCD() - Displays Analog, Flow and RS485 Parameters */
void DisplayLCD(void) {
    BYTE i, *Ptr8, RS485DataType, RS485index, RS485DataIndex, Val;
    UINT16 ScrLine;
//    INT16 ST16;
//    UINT32 T32;
//    INT32 ST32;
//    float f;

    if (ModeChg == 1) {                                                         // Display Title / Units
        ClearLine(0);                                                           // Clear First line
        ClearLine(1);                                                           // Clear Second line
        if(Screen == 0){
            #if(C_ApplicationID == 1)
            PrtSMsg(0, 0x100);                                                  // Line#1 Title and Units
            #endif
        }
        //Code here to display title and unit
        else if (Screen < 5) {                                                  // Analog Values
            ScrLine = (((Screen-1) *2) * 8) + 0x100;
            PrtSMsg(0, ScrLine);                                                // Line#1 Title and Units
            PrtSMsg(1, ScrLine + 8);                                            // Line#2 Title and units
        } 
        else if (Screen < 13) {                                                 // Flow Screens
            ScrLine = ((Screen - 5) * 8) + 0x140;
            PrtSMsg(0, ScrLine);                                                // Line#1 Title RF and unit
            PrtCmd(LineAddr[1]);                                                // Line#2 TF 
            PrtChr('T');
            PrtChr('F');
            PrtChr('#');
        }
        else if(Screen == 13)
        {
            
        }
        else if(Screen < 65)
        {                                                                       // RS485
            RS485index = Screen - 14;                                           // To find the index of the RS485RawDataBuff
            RS485DataIndex = (RS485index) * 2;
            ScrLine = ((Screen - 14) * 16) + 0x180;
            PrtSMsg(0, ScrLine);                                                // Line#1 Title: Print 4 characters from start location
            PrtSMsg(1, ScrLine + 8);                                            // Line#2 Title
           /* if(!RS485index){ Index = 0;}
            else {
                i = 0; Index = 0;
                do{
                    RS485DataType[i] = (RS485InputDataType[i] & 0xff) >> 2;
                    if(RS485DataType[i] < 2){
                        Index += 2;
                    }
                    else Index += 4;
                }while(++i < RS485DataIndex); 
            }*/
            // Calculate the start address of RS485 data, data type and DP
        } 
        if(Bit_test(SystemSettings,6)){
            if (Screen == 65){                                                 // ModemDiag Screen
                PrtCmd(LineAddr[0]);
                PrtChr('S');
                PrtChr('t');
                PrtChr('a');
                PrtChr(':');
                PrtCmd(LineAddr[0]+8);
                PrtChr('R');
                PrtChr('e');
                PrtChr('s');
                PrtChr(':');
                PrtCmd(LineAddr[1]);
                PrtChr('C');
                PrtChr('S');
                PrtChr('Q');
                PrtChr(':');
                PrtCmd(LineAddr[1]+8);
                PrtChr('T');
                PrtChr('i');
                PrtChr('m');
                PrtChr(':');
            }
            else if(Screen == 66){                                                  // Mqtt Diag Screen
                DMsg(0,1,12);                                                       // Mqtt State
                DMsg(1,1,13);                                                       // Mqtt Status
            }
            else if(Screen == 67){                                                  // Gprs rcv buf screen

            }
            else if(Screen == 68){                                                  // Gprs rcv buf screen

            }
            else if(Screen == 69){                                                  // Pump Dia Screen
                DMsg(0,1,17); 
            }
            
        }
         ModeChg = 0;                                                            // Done updating display for screen selected
    }

    // Display Values now
    
    if(Screen == 0){                                                            // To Display the Date and Time & Alarms
        #if(C_ApplicationID == 0)
        DispDateTime(0,&DateTime);
        DispAlarms(1);
        #else
        TwadSlaveDefaultScreen();
        #endif
    }
    else if (Screen < 5) {                                                      // Analog Values / Flow Values
        ScrLine = (Screen-1) * 2;                                               // 2 Analog values per screen
        i = 0;
        do {
            if (Bit_test(ConfiguredANChannels, ScrLine)) {                        // Channel is configured as analog
                DisplayValue(0, i, Analog[ScrLine], ANDP[ScrLine]);                  // Display in line#1/2, Analog, with DP
            } 
            else {
                PrtCmd(LineAddr[i]+6);
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x');
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x');
            }
            ScrLine++;
        } while (++i < 2);
    } 
    else if (Screen < 13) {                                                     // Flow Values 2 line per Flow
        ScreenTmp = Screen - 5;
        if(ScreenTmp < (AnFlowCount + DigFlowCount)){
           DisplayValue(1,0, RF[ScreenTmp], RFDP[ScreenTmp]);                   // Flow Rate
           DisplayTF(1, ScreenTmp);                                             // Total Flow
        }
        else{
            i = 0;
            do{
                PrtCmd(LineAddr[i]+6);
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x');
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x'); 
            }while(++i < 2);
        }
    }
    else if(Screen == 13)                                                       // User modem screen
    {
        //DisplayModemResText();
        if(GSMEntryState > C_SendData){
            //DisplayMQTTResText();
        }
        else{
            DMsg(1,1,16);                                                       // Show the blank line
        }
    }
    else if(Screen < 65)
    {                                                                       // RS485 Screens (2 Param per screen)
        ScreenTmp = Screen - 14 ;
        ScrLine = ScreenTmp * 2;
        Val = Index;
        
        
        /*i = 0;
        do {
            RS485DP[ScrLine] = RS485InputDataType[ScrLine] & 0x03;
            RS485DataType[ScrLine] = (RS485InputDataType[ScrLine] & 0xff) >> 2;
            if (RS485DataType[ScrLine] == C_UINT16MF) {                           // Unsigned int16
                Ptr8 =(BYTE *) &T16;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                DisplayUnsigned(i, (UINT16) T16, RS485DP[ScrLine]);
            }
			else if(RS485DataType[ScrLine] == C_UINT16LF){
				 Write code *
			}
            else if (RS485DataType[ScrLine] == C_SINT16MF) {                      // Signed int16
                Ptr8 = (BYTE *)&ST16;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8 = RS485RawDataBuf[Val++];
                DisplaySigned(i, ST16, RS485DP[ScrLine]);
            }
			else if(RS485DataType[ScrLine] == C_SINT16LF){
				 Write code *
			}
            else if (RS485DataType[ScrLine] == C_UINT32LF) {                      // Unsigned int32
                Ptr8 = (BYTE *)&T32;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8 = RS485RawDataBuf[Val++];
                DisplayUnsigned(i, T32, RS485DP[ScrLine]);
            } 
            else if(RS485DataType[ScrLine] == C_UINT32LF){
                TemBuf[1] = RS485RawDataBuf[Val++];
                TemBuf[0] = RS485RawDataBuf[Val++];
                TemBuf[3] = RS485RawDataBuf[Val++];
                TemBuf[2] = RS485RawDataBuf[Val++];
                DeSerialize32Bit((BYTE *)&TemBuf[0], &T32);
                DisplayUnsigned(i, T32, RS485DP[ScrLine]);
            }
            else if(RS485DataType[ScrLine] == C_SINT32){                        // Signed int32
                Ptr8 = (BYTE *)&ST32;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8 = RS485RawDataBuf[Val++];
                DisplaySigned(i, ST32, RS485DP[ScrLine]);
            }
			else if(RS485DataType[ScrLine] == C_SINT32LF){
				 Write code *
			}
            else if(RS485DataType[ScrLine] == C_FloatMSB){                                               // Float
                Ptr8 = (BYTE *)&f;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8 = RS485RawDataBuf[Val++];
                DisplayFloat(i, f, RS485DP[ScrLine]);
            }
			else if(RS485DataType[ScrLine] == C_floatLF){
				 Write code *
			}
            ScrLine++;
        } while (++i < 2);*/
        
        i = 0;
        do{
            if(RS485DisplayIndex[ScrLine + i] < 255){
                Ptr8          = &RS485Param[RS485DisplayIndex[ScrLine + i]];
                RS485DataType = RS485DisplayType[ScrLine + i];
                if(RS485DataType == C_Uint16){
                    DisplayUnsigned16(i, Ptr8);
                }
                else if(RS485DataType == C_Uint32){
                    DisplayUnsigned32(i, Ptr8);
                }
                else if(RS485DataType == C_Float){
                    DisplayFloat(i, Ptr8);
                }
                else{
                    DisplayDouble(i, Ptr8);
                }
            }
            else{
                PrtCmd(LineAddr[i]+2);
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x');
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x'); 
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x');
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x'); 
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x');
                PrtChr('x');                                                    // xxxx for not configured
                PrtChr('x'); 
                PrtChr('x');
            }
            
        }while(++i < 2);
    }    
    if(Bit_test(SystemSettings,6)){
        if(Screen == 65){                                                      // ModemDiag Screen
            PrtCmd(LineAddr[0]+4);
            Bin2BCD(ModemReturn.State);
            DspVal(0, 2);
            PrtCmd(LineAddr[0]+12);
            Bin2BCD(ModemReturn.StatusFlags.Val);
            DspVal(0, 3);
            PrtCmd(LineAddr[1]+4);
            Bin2BCD(ModemIntVar.CSQ);
            DspVal(0, 2);
            PrtCmd(LineAddr[1]+12);
            Bin2BCD(ModemReturn.TimeTaken);
            DspVal(0, 3);
        }
        else if(Screen == 66){                                                      // Mqtt Diag Screen
            PrtCmd(LineAddr[0]+8);
            Bin2BCD(Mqtt_Returns.Response);
            DspVal(0, 2);
            PrtCmd(LineAddr[1]+8);
            Bin2BCD(Mqtt_Returns.ErrorFlags.Val);
            DspVal(0, 2);

        }
        else if(Screen == 67){
            PrtCmd(0x80);
            i = 0;
            do{
                PrtChr(GPRS_Credentials.RcvDataBuffer[i]);
                if(i == 15)PrtCmd(0xc0);
            }while(++i < 32);
        }
        else if(Screen == 68){
            ShowIO();
        }
        else if(Screen == 69){  
            #if(C_ApplicationID == 1)
            PrntPumpStatus();
            #endif
        }
        else if(Screen == 70){
            #if(C_ApplicationID == 1)
            DispDateTime(0,&DateTime);
            DispAlarms(1);
            #endif
        }
    }
}
/* End Function DisplayLCD() */
#if(C_ApplicationID == 1)
/**/
void PrntPumpStatus(void)
{
    BYTE i, BUF[20];
    BUF[0] = 'P';
    if(ActivePumpNumber == 0)BUF[1] = '1';
    else BUF[1] = '2';
    BUF[2] = ' ';
    
    if(SystemMode == C_ManualMode){
        if(ActivePumpNumber == 0){
            if(Pump1FeedBackIP){
                BUF[3] = 'O';
                BUF[4] = 'N';
                BUF[5] = ' ';
            }
            else{
                BUF[3] = 'O';
                BUF[4] = 'F';
                BUF[5] = 'F';
            }
        }
        else{
            if(Pump2FeedBackIP){
                BUF[3] = 'O';
                BUF[4] = 'N';
                BUF[5] = ' ';                
            }
            else{
                BUF[3] = 'O';
                BUF[4] = 'F';
                BUF[5] = 'F';
            }
        }
    }
    else{
        if(ActivePumpNumber == 0){
            if(Bit_test(Outputs,Pump1OPNum)){
                BUF[3] = 'O';
                BUF[4] = 'N';
                BUF[5] = ' ';
            }
            else{
                BUF[3] = 'O';
                BUF[4] = 'F';
                BUF[5] = 'F';
            }
        }
        else{
            if(Bit_test(Outputs,Pump2OPNum)){
                BUF[3] = 'O';
                BUF[4] = 'N';
                BUF[5] = ' ';                
            }
            else{
                BUF[3] = 'O';
                BUF[4] = 'F';
                BUF[5] = 'F';
            }
        }
        
    }
    
//    if((Bit_test(Outputs,Pump1OPNum))||(Bit_test(Outputs,Pump2OPNum)) || (ManualModePumpStat)){ 
//        BUF[3] = 'O';
//        BUF[4] = 'N';
//        BUF[5] = ' ';
//    }
//    else{
//        BUF[3] = 'O';
//        BUF[4] = 'F';
//        BUF[5] = 'F';
//    }
    BUF[6] = ' ';
    
    if(SystemMode == C_ManualMode)BUF[7] = 'M';
    else if(SystemMode == C_AutoMode)BUF[7] = 'A';
    else if(SystemMode == C_ServerMode)BUF[7] = 'S';
    else BUF[7] = 'U';
    BUF[8] = ' ';
    
    if(LevelIsPakkaToOperatePump)BUF[9] = '1';
    else BUF[9] = '0';
    
    if(ACVoltageStatus)BUF[10] = '1';
    else BUF[10] = '0';
    
    if(TimeSlotStatus)BUF[11] = '1';
    else BUF[11] = '0';
    
    if(!PumpRunTimeExceeds)BUF[12] = '1';
    else BUF[12] = '0';
        
    
    
    PrtCmd(LineAddr[0] + 3);
    i = 0;
    do{
        PrtChr(BUF[i]);
    }while(++i < 13);
    
    if(!ValveMODE){
       DMsg(1,1,20);
    }
    else{
        if(ValvePresentStat || ManualModeValveStat){
            DMsg(1,1,18);
        }
        else{
            DMsg(1,1,19);
        }
    }
}
/**/

/**/
void TwadSlaveDefaultScreen(void)
{
    BYTE i, BUF[20];
    DisplayValue(0, 0, Analog[SumpLevelCHIndex], ANDP[SumpLevelCHIndex]);       // Display in line#1/2, Analog, with DP
    PrtCmd(LineAddr[1] + 2);
    BUF[0] = 'P';
    BUF[1] = ':';
    BUF[2] = 'P';
    if(AutomationSchemeSelection == C_Scheme0){
        if(SystemMode == C_ManualMode){
            if(Pump1FeedBackIP){
                BUF[3] = '1';
            }
            else if(Pump2FeedBackIP){
                BUF[3] = '2';
            }
            else{
                if(ActivePumpNumber == 0)BUF[3] = '1';
                else BUF[3] = '2';
            }
        }
        else{
            if(ActivePumpNumber == 0)BUF[3] = '1';
            else BUF[3] = '2';
        }
    }
    else if(AutomationSchemeSelection == C_Scheme1){
        if(Pump1FeedBackIP){
            BUF[3] = '1';
        }
        else if(Pump2FeedBackIP){
            BUF[3] = '2';
        }
        else BUF[3] = '1';
    }
    else{                                                                       // Scheme 2
        if(Pump1FeedBackIP){
            BUF[3] = '1';
        }
        else if(Pump2FeedBackIP){
            BUF[3] = '2';
        }
        else BUF[3] = '1';
    }
    BUF[4] = ' ';
    if(AutomationSchemeSelection == C_Scheme0){
        if(SystemMode == C_ManualMode){
            if(Pump1FeedBackIP){
                BUF[5] = 'O';
                BUF[6] = 'N';
                BUF[7] = ' ';
            }
            else if(Pump2FeedBackIP){
                BUF[5] = 'O';
                BUF[6] = 'N';
                BUF[7] = ' ';
            }
            else{
                BUF[5] = 'O';
                BUF[6] = 'F';
                BUF[7] = 'F';
            }
        }
        else{
            if(ActivePumpNumber == 0){
                if(Bit_test(Outputs,Pump1OPNum)){
                    BUF[5] = 'O';
                    BUF[6] = 'N';
                    BUF[7] = ' ';
                }
                else{
                    BUF[5] = 'O';
                    BUF[6] = 'F';
                    BUF[7] = 'F';
                }
            }
            else{
                if(Bit_test(Outputs,Pump2OPNum)){
                    BUF[5] = 'O';
                    BUF[6] = 'N';
                    BUF[7] = ' ';
                }
                else{
                    BUF[5] = 'O';
                    BUF[6] = 'F';
                    BUF[7] = 'F';
                }
            }
        }
//        if((Bit_test(Outputs,Pump1OPNum))||(Bit_test(Outputs,Pump2OPNum)) || (ManualModePumpStat)){ 
//            BUF[5] = 'O';
//            BUF[6] = 'N';
//            BUF[7] = ' ';
//        }
//        else{
//            BUF[5] = 'O';
//            BUF[6] = 'F';
//            BUF[7] = 'F';
//        }
    }
    else if(AutomationSchemeSelection == C_Scheme1){
        if(Pump1FeedBackIP){
            BUF[5] = 'O';
            BUF[6] = 'N';
            BUF[7] = ' ';
        }
        else if(Pump2FeedBackIP){
            BUF[5] = 'O';
            BUF[6] = 'N';
            BUF[7] = ' ';
        }
        else{
            BUF[5] = 'O';
            BUF[6] = 'F';
            BUF[7] = 'F';
        }
    }
    else{
        if(Pump1FeedBackIP){
            BUF[5] = 'O';
            BUF[6] = 'N';
            BUF[7] = ' ';
        }
        else if(Pump2FeedBackIP){
            BUF[5] = 'O';
            BUF[6] = 'N';
            BUF[7] = ' ';
        }
        else{
            BUF[5] = 'O';
            BUF[6] = 'F';
            BUF[7] = 'F';
        }
    }
    BUF[8]  = ' ';
    BUF[9]  = ' ';
    BUF[10] = ' ';
    BUF[11] = 'V';
    BUF[12] = ':';
    if(!ValveMODE){
        BUF[13]  = '-';
        BUF[14]  = '-';
        BUF[15]  = '-';
    }
    else{
        if(ValvePresentStat || ManualModeValveStat){
            BUF[13]  = 'O';
            BUF[14]  = 'P';
            BUF[15]  = 'N';
        }
        else{
            BUF[13]  = 'C';
            BUF[14]  = 'L';
            BUF[15]  = 'S';
        }
    }
    PrtCmd(LineAddr[1]);
    i = 0;
    do{
        PrtChr(BUF[i]);
    }while(++i < 16);
}
/**/

#endif
/**/
void DisplayUnsigned16(BYTE Line, BYTE *DataPtr)
{
    UINT16_VAL T16;
    T16.byte.HB = DataPtr[0];
    T16.byte.LB = DataPtr[1];
    
    PrtCmd(LineAddr[Line]+8);
    ChannelDisp = 0;
    Bin2BCD(T16.Val);
    DspVal(0, 4);                                                              // To display the TF
    ChannelDisp = 1;
}
/**/

/**/
void DisplayUnsigned32(BYTE Line, BYTE *DataPtr)
{
    UINT32_VAL T32;
    T32.byte.LB = DataPtr[3];
    T32.byte.HB = DataPtr[2];
    T32.byte.UB = DataPtr[1];
    T32.byte.MB = DataPtr[0];
    
    PrtCmd(LineAddr[Line]+3);
    ChannelDisp = 0;
    Bin2BCD(T32.Val);
    DspVal(0, 9);                                                              // To display the TF
    ChannelDisp = 1;
}
/**/

/**/
void DisplayFloat(BYTE Line, BYTE *DataPtr)
{
    UINT32 T32;
    UINT16 T16;
    BYTE *Ptr;
    float F;
    Ptr = (BYTE *)&F;
    Ptr[0] = DataPtr[3];
    Ptr[1] = DataPtr[2];
    Ptr[2] = DataPtr[1];
    Ptr[3] = DataPtr[0];
    PrtCmd(LineAddr[Line]+1);
    //ChannelDisp = 0;
    if(Bit_test(Ptr[3],7)){
        Bit_Clear(&Ptr[3],7);
        //Sign = 1;
        PrtChr('-');
    }
    else{
        //Sign = 0;
        PrtChr(' ');
    }
    T32 = (UINT32)F;
    F   = F - (float)T32;
    F = (F * (float)100);
    T16 = (UINT16)F;
    Bin2BCD(T32);
    DspVal(16, 9);                                                              // To display the TF
    PrtChr('.');
    Bin2BCD(T16);
    DspVal(16, 1);                                                              // To display the TF 
    //Sign = 0;
    //ChannelDisp = 0;
}
/**/
void DisplayDouble(BYTE Line, BYTE *DataPtr)
{
    UINT32 T32;
    UINT16 T16;
    BYTE *Ptr;
    double D;
    Ptr = (BYTE *)&D;
    Ptr[0] = DataPtr[7];
    Ptr[1] = DataPtr[6];
    Ptr[2] = DataPtr[5];
    Ptr[3] = DataPtr[4];
    Ptr[4] = DataPtr[3];
    Ptr[5] = DataPtr[2];
    Ptr[6] = DataPtr[1];
    Ptr[7] = DataPtr[0];
    
    ChannelDisp = 0;
    PrtCmd(LineAddr[Line]+1);
    if(Bit_test(Ptr[7],7)){
        Bit_Clear(&Ptr[7],7);
        PrtChr('-');
       // Sign = 1;
    }
    else{
       // Sign = 0;
        PrtChr(' ');
    }
    T32 = (UINT32)D;
    D   = D - (double)T32;
    D = (D * (double)1000);
    T16 = (UINT16)D;
    //ChannelDisp = 0;
    Bin2BCD(T32);
    DspVal(16, 9);                                                              // To display the TF
    PrtChr('.');
    Bin2BCD(T16);
    DspVal(16, 2);                                                              // To display the TF 
    //ChannelDisp = 1;
    //Sign = 0;
   // ChannelDisp = 0;
}

/**/
BYTE SMSUnsigned16(BYTE *DataPtr, BYTE *ResultBuffer)
{
    UINT16_VAL T16;
    T16.byte.HB = DataPtr[0];
    T16.byte.LB = DataPtr[1];
    
    return sprintf((char *)ResultBuffer,"%u",T16.Val);
}
/**/

/**/
BYTE SMSUnsigned32(BYTE *DataPtr, BYTE *ResultBuffer)
{
    UINT32_VAL T32;
    T32.byte.LB = DataPtr[3];
    T32.byte.HB = DataPtr[2];
    T32.byte.UB = DataPtr[1];
    T32.byte.MB = DataPtr[0];
    
    return sprintf((char *)ResultBuffer,"%lu",T32.Val);
}
/**/

/**/
BYTE SMSFloat(BYTE *DataPtr, BYTE *ResultBuffer)
{
    BYTE *Ptr;
    float F;
    Ptr = (BYTE *)&F;
    Ptr[0] = DataPtr[3];
    Ptr[1] = DataPtr[2];
    Ptr[2] = DataPtr[1];
    Ptr[3] = DataPtr[0];
    
    return sprintf((char *)ResultBuffer,"%f",F);
}
/**/
BYTE SMSDouble(BYTE *DataPtr, BYTE *ResultBuffer)
{
    BYTE *Ptr;
    double D;
    Ptr = (BYTE *)&D;
    Ptr[0] = DataPtr[7];
    Ptr[1] = DataPtr[6];
    Ptr[2] = DataPtr[5];
    Ptr[3] = DataPtr[4];
    Ptr[4] = DataPtr[3];
    Ptr[5] = DataPtr[2];
    Ptr[6] = DataPtr[1];
    Ptr[7] = DataPtr[0];
    
    return sprintf((char *)ResultBuffer,"%lf",D);
}



void DisplayTF(BYTE LineNo, BYTE ChannelIndex)
{
    BYTE T8;
    UINT16 T16;
    PrtCmd(LineAddr[LineNo]+3);
    Bin2BCD(TF[ChannelIndex]);
    DspVal(16, 9);                                                              // To display the TF
    if(TFDP[ChannelIndex]){
        PrtChr('.');
        T8  = TFDP[ChannelIndex];
        if(T8 > 2)T8 = 2;
        T16 = TFAdp[ChannelIndex];
        Bin2BCD(T16);
        PrtChr(BCDValue[2]);
        if(T8 == 2){
            PrtChr(BCDValue[1]);
        }
    }  
}
/**/
/*PrtSMsg() - To print the character which is stored in the EEPROM*/
void PrtSMsg(BYTE LineNo, UINT16 EEPROMAddr) {
    BYTE i = 0, T8;
    PrtCmd(LineAddr[LineNo]);
    do {
        T8 = Read_Ext_EEPB(EEPROMAddr++);
        if(T8 == 0)T8 = ' ';
        PrtChr(T8);                                    // Title
    } while (++i < 4);
    PrtCmd(LineAddr[LineNo] + 0x0c);
    i = 0;
    do {
        T8 = Read_Ext_EEPB(EEPROMAddr++);
        if(T8 == 0)T8 = ' ';
        PrtChr(T8);
    } while (++i < 4);
}

/* Function ClearLine() - Clears Line selected */
void ClearLine(BYTE LineNo) {
    BYTE i;
    PrtCmd(LineAddr[LineNo]);
    i = 0;
    do {
        PrtChr(' ');
    } while (++i < 16);
}
/* End Function ClearLine() */

/* Function PrtCmd() - Prints a command to the display */
void PrtCmd(BYTE Cmd) {
	LCDData = Cmd;
	LCDCommand = 1;
	LCDAccess = 1;
	ClrWdt();
	while(LCDAccess);
}
/* End Function PrtChr() */

/* Function PrtChr() - Prints a character to the display */
void PrtChr(unsigned char db)
{
	LCDData = db;
	LCDCommand = 0;
	LCDAccess = 1;
	ClrWdt();
	while(LCDAccess);
}
/* End Function PrtChr() */

/* Function CheckTimings() - Checks if time to save periodic record, day record, communicate to server */
void CheckTimings(BYTE Mode ,UINT16 TimeInterval) {
    BYTE Tmp8 = 0, ST8 = 0;
    UINT16 T16 = 0, TMP16 = 0;
    
    if(PrevMinutes != DateTime.Minutes){
//    if(PrevMinutes != DateTime.Seconds){
        if(Mode == 0){                                                              // MODE 0 - Periodic Record: 1 - GPRS Interval: 2 - SMS Interval
            Tmp8 = PrevLogMin;
            T16 = PrevLogHr;
            TMP16 = LogCounter;
            TFRecFlag = SET;
        }
        else if(Mode == 1){
            Tmp8 = PrevComMin;
            T16 = PrevComHr;
            TMP16 = GPRSCounter;
            if(++HealthCounter >= 4){
                HealthCounter = CLEAR;
                SendHealthStatusToServerFlag = SET;
            }
        }
        else if(Mode == 2){
            Tmp8 = PrevSMSMin;
            T16 = PreSMSHr;
            ST8 = PreSMSDay;
            TMP16 = SMSCounter;
            PrevMinutes = DateTime.Minutes;            
        }
        //DayRecordCheck                                                            
        if(DateTime.Date ^ PrevDate){
            PrevDate = DateTime.Date;
            if(Bit_test(SystemSettings,3)){
                UpdateTimeServerParam = 1;
            }
            if(Bit_test(SystemSettings,4)){
                 UpdateTimefromModem = 1;
            }
            #if (C_ApplicationID == 1)
            ResetDailyTripParameters = SET;
            #endif
        }
        //Record Saving, Communication and SMS Interval Checking
        if((TimeInterval < 1441) && (TimeInterval > 0)){                              // Min based
            //if(Tmp8 != DateTime.Minutes){	
                if((TimeInterval == 5) || (TimeInterval == 15) || (TimeInterval == 30) || (TimeInterval == 0)){
                    if((DateTime.Minutes % TimeInterval) == 0) {
                        if(Mode == 0) PerRecFlag = SET;
                        else if(Mode == 1) GSMCommunicateFlag = SET;
                        else { SMSFlag = SET; PeriodicSMSFlag = SET;}
                    }
                }
                else {
                    if(++TMP16 >= TimeInterval){
                        TMP16 = 0;
                        if(Mode == 0) PerRecFlag = SET;
                        else if(Mode == 1) GSMCommunicateFlag = SET;
                        else { SMSFlag = SET; PeriodicSMSFlag = SET;}
                    }
                }
             //   Tmp8 = DateTime.Minutes;
            //}
        }
        else{
            
        }
//        else if((TimeInterval >= 60)&&(TimeInterval < 10080)){                                 // Hour based Calculation
//            if(Tmp8 != DateTime.Minutes){
//                if(TimeInterval % 60) PerfectInterval = CLEAR;
//                else PerfectInterval = SET;
//                if(PerfectInterval){
//                    if(DateTime.Hours ==  (TimeInterval/60)){
//                        if((TimeInterval % 60) == DateTime.Minutes){
//                            if(Mode == 0) PerRecFlag = SET;
//                            else if(Mode == 1) GSMCommunicateFlag = SET;
//                            T16 = DateTime.Hours;
//                        }
//                    }
//                }
//                else{
//                    if(++T16 >= TimeInterval){
//                        if(Mode == 0) PerRecFlag = SET;
//                        else if(Mode == 1) GSMCommunicateFlag = SET;
//                        T16 = CLEAR;
//                    }
//                }
//                Tmp8 = DateTime.Minutes;
//            }
//        }
//        else if((TimeInterval >= 60)&&(TimeInterval <= 1440)&&(Mode == 2)){         // Hour Calculation
//            if(T16 != DateTime.Hours){
//                if(TimeInterval % 60) PerfectInterval = CLEAR;
//                else PerfectInterval = SET;
//                if(PerfectInterval){
//                    Temp = (SMS_Log_StHr+(TimeInterval/60)) % 24;
//                    if(DateTime.Hours == Temp){
//                        SMS_Log_StHr = DateTime.Hours;
//                        SMSFlag = SET; PeriodicSMSFlag = SET;
//                    }
//                    T16 =  DateTime.Hours;
//                }
//                else{
//                    if(++T16 >= TimeInterval){
//                        SMSFlag = SET; PeriodicSMSFlag = SET;
//                        T16     = 0;
//                    }
//                }
//            }
//        }
//        else if((TimeInterval > 1440)&& (Mode == 2)){                               //Day Calculation
//            if(ST8 != DateTime.Date){
//                TMP1 = TimeInterval / 1440;
//                if(++DateIncrement >= TMP1){
//                    DateIncrement = 0;
//                    SMS_DAY = 1;
//                    SMS_MIN = 0;
//                } 
//                ST8 = DateTime.Date;
//            }
//
////            if(SMS_DAY){
////                TMP1 = TimeInterval % 1440;
////                if(++SMS_MIN >= TMP1){
////                    SMS_MIN = 0;
////                    SMS_DAY = 0;
////                    SMSFlag = SET; PeriodicSMSFlag = SET;
////                }
////            }
//        }
//        if((TimeInterval > 10080)&&(Mode == 1)){                                // If GPRS Interval is greater than a week
//            GSMCommunicateFlag = SET;
//        }
        if(Mode == 0){                                                          // MODE 0 - Periodic Record: 1 - GPRS Interval: 2 - SMS Interval
            PrevLogMin = Tmp8;
            PrevLogHr = T16;
            LogCounter = TMP16;
        }
        else if(Mode == 1){
            PrevComMin = Tmp8;
            PrevComHr = T16;
            GPRSCounter = TMP16;
            if(!CommunicationInterval){
                GSMCommunicateFlag = CLEAR;
            }
        }
        else if(Mode == 2){
            PrevSMSMin = Tmp8;
            PreSMSHr = T16;
            PreSMSDay = ST8;
            SMSCounter = TMP16;
            if(!SMSCommInterval){
                PeriodicSMSFlag = CLEAR;
            }
        }  
    }
}
/* End Function CheckTimings() */

/* Function LogDayRecord() - Logs all total flow information */
void LogDayRecord(BYTE *LogBuffPtr) {
    BYTE i, *StartPtr, Limit, *PTR;
    float F32;
    double D32;
    StartPtr = LogBuffPtr;
    Serialize32Bit(LogBuffPtr, MakeDate32(&DateTime));
    LogBuffPtr += 4;
    // Log TF
    Limit = AnFlowCount + DigFlowCount;
    i = 0;
    while(i < Limit){
        if(!CODETYPE){
            F32  = (float)TF[i];
            F32 *= (float)Pow10[TFDP[i]];
            F32 += (float)TFAdp[i];
            F32 /= (float)Pow10[TFDP[i]];
            PTR  = (BYTE *)&F32;
            Serialize32BitFloatMSB(LogBuffPtr, PTR);                                // Total Flow
            LogBuffPtr += 4;
        }
        else{
            
            D32  = (double)TF[i];
            D32 *= (double)Pow10[TFDP[i]];
            D32 += (double)TFAdp[i];
            D32 /= (double)Pow10[TFDP[i]];
            PTR  = (BYTE *)&D32;
            memcpy(LogBuffPtr,PTR,8);
            LogBuffPtr += 8;
        }
        i++;
    } 
    SaveRecord(C_DayRecord, &DayRecStruct, &TFRecStruct, StartPtr);             //Save the record in EEPROM
}
/* End Function LogDayRecord() */

/* Function LogTFRecord() - Log all the RF and TF information*/
void LogTFRecord(BYTE *LogBuffPtr) {
    BYTE i, *StartPtr, Limit;

    StartPtr = LogBuffPtr;
    Serialize32Bit(LogBuffPtr, MakeDate32(&DateTime));
    LogBuffPtr += 4;
    // Log TF
    Limit = AnFlowCount + DigFlowCount;
    i = 0;
    while(i < Limit){
        Serialize32Bit(LogBuffPtr, TF[i]);                                   // Total Flow
        LogBuffPtr += 4;
        Serialize32Bit(LogBuffPtr, TFDec[i]);                                // Total Flow
        LogBuffPtr += 4;
        i++;
    } 
    SaveRecord(C_TfRecord, &PerRecStruct, &TFRecStruct, StartPtr);              //Save the record in EEPROM
}
/* End Function LogTFRecord() */

/* Function CreatePeriodicRecSnap() - Creates a snapshot of variables when called */
void CreatePeriodicRecSnap(BYTE *LogBuffPtr) {
    BYTE i, *StartPtr, *PTR, Limit;
    float F32;
    #if(C_ApplicationID == 0)
    double D32;
    #endif
    StartPtr = LogBuffPtr;
    
  
    // Date/Time                                                      
    Serialize32Bit(LogBuffPtr, MakeDate32(&DateTime));
    LogBuffPtr += 4;                                                            //Copy the Data&Time 
    
    // Analog Values
    i = 0;
    do {                                                                        // Check Analog
        if (Bit_test(ConfiguredANChannels, i)) {
            F32  = Analog[i];
            PTR  = (BYTE *)&F32;
            Serialize32BitFloatMSB(LogBuffPtr, PTR);
            LogBuffPtr += 4;
        }
    } while (++i < 8);
    
    // Check RF/TF
    Limit = AnFlowCount + DigFlowCount;
    i = 0;
    while(i < Limit){
        F32  = RF[i]; 
        //F32 /= (float)Pow10[RFDP[i]];
        PTR  = (BYTE *)&F32;
        Serialize32BitFloatMSB(LogBuffPtr, PTR);
        LogBuffPtr += 4;
      
//        if(!CODETYPE){
//            F32  = (float)TF[i];
//            //F32 *= (float)Pow10[TFDP[i]];
//            F32 += (float)((float)TFAdp[i]/ (float)1000);
//            //F32 /= (float)Pow10[TFDP[i]];
//            PTR  = (BYTE *)&F32;
//            Serialize32BitFloatMSB(LogBuffPtr, PTR);
//            LogBuffPtr += 4;
//        }
//        else{
        #if(C_ApplicationID == 0)
        D32  = (double)TF[i];
        D32 += (double)((double)TFAdp[i]/ (double)1000);
        PTR  = (BYTE *)&D32;
        Serialize64BitDoubleMSB((BYTE *)PTR,(BYTE *)LogBuffPtr);
        LogBuffPtr += 8;
        #else
        F32  = (float)TF[i];
        Serialize32BitFloatMSB((BYTE *)LogBuffPtr,(BYTE *)&F32);
        LogBuffPtr += 4;
        #endif
        i++;
    }
    
    
    // RS485 Param
    i = 0;                                                                      // Length to be calculated in ReadConstants(Need To Add)
    while(i < RS485MetricDataLength){
        *LogBuffPtr++ = RS485Param[i];
        i++;
    }
    

    // Buffer ready to store, T16 has total length
    SaveRecord(C_PeriodicRecord, &PerRecStruct, &TFRecStruct, StartPtr);        //Save the record in EEPROM
}
/* End Function CreatePeriodicRecSnap() */

/* Fuction AlarmErrorServerfailLogs() - logs the Alarm errors and server failure responses */
void AlarmErrorServerfailLogs(void)
{
    
    
    
}
/* End Function AlarmErrorServerfailLogs() */

/* Function DMsg() - Displays selected message on selected line */
void DMsg(BYTE LineNo, BYTE MsgID, UINT16 MsgNo) {
    BYTE i, db;
    PrtCmd(LineAddr[LineNo]);                                                   // Start on selected line
    i = 0;
    do {
        if (!MsgID)db = Msg0[MsgNo][i];                                         // General
        else db = Msg1[MsgNo][i];                                               // Screens
        PrtChr(db);
    } while (++i < 16);
}
/* End Function DMsg() */

/* Function DisplayValue() - Display the value of Analog/RF and TF */
void DisplayValue(BYTE InputType, BYTE LineNo, float Value, BYTE dp) {
    UINT32 T32;
    INT32 Bin32;
    
    PrtCmd(LineAddr[LineNo]+5);                                                 // Start on selected line
    if (dp > 3)dp = 3;
    Value *= (float)Pow10[dp];
    
    if(InputType == 0){    
        ChannelDisp = 1;
        Bin32 = (INT32)Value;
        SBin2BCD(Bin32);
        DspVal(dp, 4);
        ChannelDisp = 0;
    }
    else if(InputType == 1){
        T32 = (UINT32)Value;
        Bin2BCD(T32);
        DspVal(dp, 4);
    }
    else{
        PrtCmd(LineAddr[LineNo]+3);
        T32 = (UINT32)Value;
        Bin2BCD(T32);
        DspVal(dp, 9);                                                          // To display the TF
    }
}

/* Function SBin2BCD - Converts a 32 bit Signed value to a 5 byte BCD Number */
void SBin2BCD(INT32 BinVal) {
    BYTE * BCDPtr;
    BYTE i, j, LNibble;

    j = 0;
    do {
        BCDValue[j] = 0;
    } while (++j < 10);
    if (Bit_test(BinVal, 31)) {
        BinVal = 0 - BinVal;
        Sign = 1;
    } else Sign = 0;
    BCDCarry = 0;
    i = 32;                                                                     // Loop for all bits in the 32 bit number
    do {
        if (Bit_test(BinVal, 31)) BCDCarry = 1;                                 // if(BinVal & 0x80000000)
        else BCDCarry = 0;                                                      // Check condition of the topmost flag
        BCDPtr = &BCDValue[0];
        j = 10;                                                                 // For all 5 bytes
        do {
            LNibble = *BCDPtr & 0x0f;
            LNibble = (LNibble << 1);
            if (BCDCarry)LNibble += 1;
            if (LNibble > 9) LNibble = LNibble + 6;                             // DAA
            if (LNibble > 15) BCDCarry = 1;                                     // Half carry
            else BCDCarry = 0;
            *BCDPtr = LNibble & 0x0f;
            BCDPtr++;                                                           // Next byte in the 10 byte BCD Output
        } while (--j);
        BinVal <<= 1;                                                           // Check Next bit
    } while (--i);
    // Convert to ASCII
    j = 0;
    do {
        BCDValue[j] += 0x30;
    } while (++j < 10);
}
/* End Function SBin2BCD */

/* Function Bin2BCD - Converts a Unsigned 32 bit value to a 5 byte BCD Number */
void Bin2BCD(UINT32 BinVal) {
    BYTE * BCDPtr;
    BYTE i, j, LNibble;

	Sign = 0;
	j = 0;
	do{
		BCDValue[j] = 0;
	}
	while(++j<10);
	BCDCarry = 0;
	i = 32;																			// Loop for all bits in the 32 bit number
	do{
		if(Bit_test(BinVal, 31)) BCDCarry = 1;										// if(BinVal & 0x80000000)
		else BCDCarry = 0;															// Check condition of the topmost flag
		BCDPtr = &BCDValue[0];
		j = 10;																		// For all 5 bytes
		do{
			LNibble = *BCDPtr & 0x0f;
			LNibble = (LNibble << 1);
			if(BCDCarry)LNibble += 1;
			if (LNibble > 9) LNibble = LNibble + 6;									// DAA
			if (LNibble > 15) BCDCarry = 1;											// Half carry
			else BCDCarry = 0;
			*BCDPtr = LNibble & 0x0f;
			BCDPtr++;																// Next byte in the 10 byte BCD Output
		}while(--j);
		BinVal<<=1;																	// Check Next bit
	}while(--i);
	// Convert to ASCII
	j = 0;
	do{
		BCDValue[j] += 0x30;
	}
	while(++j<10);
}
/* End Function SBin2BCD */

/* Function DspVal() - Displays Value with specified # of decimal points */
void DspVal(BYTE i, BYTE j) {
    RFZ = 0;
    if (i > 15) {
        RFZ = 1;
        i = i & 0x0f;                                                           // Get DP alone
    }
    do {
        if (!RFZ) {
            if (BCDValue[j] != 0x30)RFZ = 1;                                    // If not zero then display the character
            if ((j == 0) || (i == j))RFZ = 1;                                   // If decimal point reached
            if (RFZ) {
                if (ChannelDisp) {
                    if (Sign)PrtChr('-');                                       // To Display sign
                    else PrtChr(' ');
                } else {
                    if (Sign)PrtChr('-');                                       // To Display sign
                }
            }
        }
        if (RFZ)PrtChr(BCDValue[j]);
        else PrtChr(' ');
        if (i) {
            if (i == j)PrtChr('.');                                             // Decimal point
        }
    } while (--j < 254);
}
/* End Function DspVal */

/* Function DspVal() - Displays Value with specified # of decimal points */
void DspSMSVal(BYTE i, BYTE j, BYTE *BuffPtr) {
//    BYTE NoOfSMSTxt;
    
    RFZ = 0;
    do {
        if (!RFZ) {
//            if(BCDValue[j] == 0x30) *BuffPtr++ = 0x30;
            if (BCDValue[j] != 0x30)RFZ = 1;                                    // If not zero then display the character
            if ((j == 0) || (i == j))RFZ = 1;                                   // If decimal point reached
            if (RFZ) {
                if (ChannelDisp) {
                    if (Sign)PrtChr('-');                                       // To Display sign
                    else PrtChr(' ');
                } else {
                    if (Sign)PrtChr('-');                                       // To Display sign
                }
            }
        }        
        if (RFZ) *BuffPtr++ = BCDValue[j];
        else *BuffPtr++ = 0x30;
        if (i) {
            if (i == j) *BuffPtr++ = '.';                                        // Decimal point
        }
    } while (--j < 254);
}
/* End Function DspSMSVal */




/* Function ReadConstants() - Reads programmed constants into RAM from EEPROM */
void ReadConstants(void) {
    BYTE i, j, T8, DisplayIndex, DisplayCount;
    UINT16 T16;
    UINT32 T32;
    UINT16_VAL TEMP16;
	UINT32_VAL Temp32;


    i = 0;                                                                      // Analog/Flow Setpoint constants
    do {
		// Analog setpoints
        j = i * 8;
        ANSPL[i] = Read_Ext_EEPW(j);                                            // SPL WORD
        ANSPH[i] = Read_Ext_EEPW(j + 2);                                        // SPH WORD
        ANSPLL[i] = Read_Ext_EEPW(j + 4);                                       // SPLL WORD
        ANSPHH[i] = Read_Ext_EEPW(j + 6);                                       // SPHH WORD
        j = i * 2;
        T16 = Read_Ext_EEPW(j + 0x40);                                          // SPMode(LSB), SPRelay(MSB)
        ANSPMode[i] = *((BYTE *)&T16);                                          // LSB BYTE
        ANSPRelay[i] = *((BYTE *)&T16 + 1);                                     // MSB BYTE
        T16 = Read_Ext_EEPW(j + 0x50);                                          // AlmMode(LSB), AlmRelay(MSB)
        ANAlmMode[i] = *((BYTE *) & T16);                                       // LSB BYTE
        ANAlmRelay[i] = *((BYTE *) & T16 + 1);                                  // MSB BYTE
        // Flow Setpoints
        j = i * 4;
        RFSPL[i] = Read_Ext_EEPW(j + 0x60);                                     // RFSPL
        RFSPH[i] = Read_Ext_EEPW(j + 0x62);                                     // RFSPH
        j = i * 2;
        T16 = Read_Ext_EEPW(j + 0x80);                                          // RFSPMode (LSB), RFSPRelay(MSB)
        RFSPMode[i] = *((BYTE *)&T16);                                          // LSB BYTE
        RFSPRelay[i] = *((BYTE *)&T16 + 1);                                     // MSB BYTE
        // Analog Calibration Values
        j = i * 4;
        UserAnalog4mA[i] = Read_Ext_EEPW(j + 0xa0);                             // User set 4mA value
        UserAnalog20mA[i] = Read_Ext_EEPW(j + 0xa2);                            // User set 20mA value
        // Analog normalization values
        Norm4mA[i] = Read_Ext_EEPW(j + 0xe0);                                   // Normalized 4mA value
        Norm20mA[i] = Read_Ext_EEPW(j + 0xe2);                                  // Normalized 20mA value
    } while (++i < 8);

    // Channels Configured, Settings, Log/SMS/Comm Intervals, UnitID, FlowKUnits
    ConfiguredANChannels   = Read_Ext_EEPW(0x90);                               // Analog (LSB)
    ConfiguredFlowChannels = Read_Ext_EEPW(0x92);                               // Pulse(MSB), AnalogFlow(LSB)
    SystemSettings         = Read_Ext_EEPW(0x94);                               // System Settings
    LogInterval            = Read_Ext_EEPW(0x96);                               // Periodic Record Log Interval
    CommunicationInterval  = Read_Ext_EEPW(0x98);                               // Communicate to server interval
	SMSCommInterval        = Read_Ext_EEPW(0x9a);								// SMS Communication to users
    UnitID                 = Read_Ext_EEPDW(0x870);								// UnitID of this PLC
    
    // Analog DP
    T16 = Read_Ext_EEPW(0xd2);					 								// 2 bits per channel (8x2 = 16 bits)
    i = 0;
    do{
        ANDP[i] = (BYTE)(0x0003 & T16);
        T16 >>= 2;
    }while(++i < 8);
    // Flow DP
    T16 = Read_Ext_EEPW(0xd4);													// RFDP 2 bits per channel
    i = 0;
    do{
        RFDP[i] = (BYTE)(0x0003 & T16);
        T16 >>= 2;
    }while(++i < 8);
    T16 = Read_Ext_EEPW(0xd6);													// TFDP 2 bits per channel
    i = 0;
    do{
        TFDP[i] = (BYTE)(0x0003 & T16);
        T16 >>= 2;
    }while(++i < 8);
    
    #if (C_ApplicationID == 1)                                                  // TWAD Sump OHT
    SumpLevelCHIndex     = Read_Ext_EEPW(0x72) % 9;
    if(SumpLevelCHIndex)SumpLevelCHIndex -= 1; 
    ACVoltageCHIndex     = Read_Ext_EEPW(0x76) % 9;
    if(ACVoltageCHIndex)ACVoltageCHIndex -= 1; 
    BatVoltageCHIndex    = Read_Ext_EEPW(0x74) % 9;
    if(BatVoltageCHIndex)BatVoltageCHIndex -= 1; 
    ConfiguredANChannels = CLEAR;
    Bit_Set(&ConfiguredANChannels,SumpLevelCHIndex);
    Bit_Set(&ConfiguredANChannels,ACVoltageCHIndex);
    Bit_Set(&ConfiguredANChannels,BatVoltageCHIndex);
    i = 7;
    do{
        if(!Bit_test(ConfiguredANChannels,i)){
            Bit_Set(&ConfiguredANChannels,i);
            VolumeChIndex = i;
            break;
        }
    }while(--i != 0xff);
    ConfiguredFlowChannels = 0x0100;                                            // Only 1 channel for Pump run hours
    TestMode = Read_Ext_EEPW(0x16);
    if(TestMode){
        ConfiguredANChannels = 0xff;
        ConfiguredFlowChannels = 0xff00;
    }
    #endif
	// Analog and Flow Channels
    //NoOfAnalogChannelEnabled = NoOfDigitalChannelEnabled = 0;
    AnFlowCount = DigFlowCount = 0;												// No. of flow channels in Analog and Digital
    i = 0;
    do {
        if (Bit_test(ConfiguredANChannels, i)){									// Analog Channel must be chosen first
            //NoOfAnalogChannelEnabled++;
            if(Bit_test(ConfiguredFlowChannels, i)){							// Also chosen as Flow Channel
                AnFlowINDEX[AnFlowCount] = i;									// Array has actual Physical Channel #
				AnFlowCount++;
            }
        }
    } while (++i < 8);
    // Digital Pulse Channels
    i = 0;
    do{
        if((DigFlowCount + AnFlowCount) > 8) break;											// 8 Channels exceeded (Analog + Pulse)
        if(Bit_test(ConfiguredFlowChannels, (i + 8))){
            DigFlowINDEX[DigFlowCount] = i;										// Actual Physical channel
			DigFlowCount++;
        }
    }while(++i < 8);
	// Analog Flow K
	i = 0;																		// Analog Flow K values
	T16 = Read_Ext_EEPW(0xd8);													// 2 bits per channel 00:/hr, 01:/min, 1X:/sec
	do{
		T8 = (BYTE)(0x0003 & T16);
		T16 >>= 2;
		if(T8 == 0)AnalogFlowK[i] = 3600;										// /hr
		else if(T8 == 1)AnalogFlowK[i] = 60;									// /min
		else AnalogFlowK[i] = 1;												// /sec
	}while(++i < 8);

    
    T16 = Read_Ext_EEPW(0xd0);													// 2 bits per channel (00:P/m3, 01:P/Lt, 10:L/p, 11:m3/p)
    i   = 0;
    do{
        T8              = (BYTE)(0x0003 & T16);
		T16           >>= 2;
		T32             = Read_Ext_EEPW(0xc0 + i*2);     						// Programmed Flow K
        if(T8 == 1){                                                            // Pulses/Lit                                                                                                
           T32  *= 1000; 
        }
        PulseNature[i]  = T8;                                                   // Mode used in calculation
        DigitalFlowK[i] = T32;                                                  // K-Factor
    }while(++i < 8);
    
	// RS485 Parameters
	// RS485 Metric
    DisplayIndex = DisplayCount = 0;
	T16 = 0x690; i = 0;															// RS485 Metric
	do{
		RSMetric[i] = Read_Ext_EEPW(T16);                                       // Metric only a byte for now (RS485 Param)
        
         RS485DisplayIndex[DisplayIndex] = 255;
         RS485DisplayType[DisplayIndex++] = 255;
        
		T16 += 2;
	}while(++i < 100);
	// RS485 Input Data Type / DP
	i = j = 0;																	// Input Data Type(6bits)/DP(2bits)
	do{
		T16 = i;
		T16 *= 2;
		T16 += 0x7a8;															// Start address
		TEMP16.Val = Read_Ext_EEPW(T16);
		RS485InputDataType[j++] = TEMP16.byte.LB;								// LSB
		RS485InputDataType[j++] = TEMP16.byte.HB;						    	// MSB
	}while(++i < 50);
	// RS485 Metric buffer length calculation
    DisplayIndex = DisplayCount = 0;
    i = 0; RS485MetricDataLength = MaxRS485Metrics = 0;
    do{
		if ((RSMetric[i] == 0)||(RSMetric[i] == 0xFFFF))break;												// End of metrics
		else{
			if(RSMetric[i] == 2){
                RS485MetricDataLength += 8;                                     // Flow RF(float), TF(float)
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Float;
                DisplayCount += 4;
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Float;
                DisplayCount += 4;
            }
			else if(RSMetric[i] == 13){
                RS485MetricDataLength += 44;  //48;                                  // Power
                j = 0;
                do{
                    RS485DisplayIndex[DisplayIndex] = DisplayCount;
                    RS485DisplayType[DisplayIndex++] = C_Float;
                    DisplayCount += 4;    
                }while(++j < 11);
//                RS485DisplayIndex[DisplayIndex] = DisplayCount;
//                RS485DisplayType[DisplayIndex++] = C_Double;
//                DisplayCount += 8;
            }
			else if((RSMetric[i] == 8) || (RSMetric[i] == 16)){
                RS485MetricDataLength += 2;                                     // 16 bit flag
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Uint16;
                DisplayCount += 2;
            }
			else if((RSMetric[i] == 9) || (RSMetric[i] == 1)){                                          // 32 bit flag
                RS485MetricDataLength += 4;
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Uint32;
                DisplayCount += 4;
            }				
			else if((RSMetric[i] > 15) && (RSMetric[i] < 21)){                  // 16 bit flag
                RS485MetricDataLength += 2;
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Uint16;
                DisplayCount += 2;
            }
			else if(RSMetric[i] == 22){                                         // 10 byte card id
                RS485MetricDataLength += 10;				
            }
            else if(RSMetric[i] == 23){
                RS485MetricDataLength += 12;
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Float;
                DisplayCount += 4;
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Double;
                DisplayCount += 8;
            }
            else if(RSMetric[i] == 24){
                RS485MetricDataLength += 8;         							// 32 bit binary, float
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Double;
                DisplayCount += 8;
            }
			else{
                RS485MetricDataLength += 4;         							// 32 bit binary, float
                RS485DisplayIndex[DisplayIndex] = DisplayCount;
                RS485DisplayType[DisplayIndex++] = C_Float;
                DisplayCount += 4;
            }
			MaxRS485Metrics++;
		}
    }while(++i < 100);
    // Query RS485
    i = 0; T16 = 0x758; T32 = MaxQueryCount = 0;
    do {
        T32 = Read_Ext_EEPDW(T16); T16 += 4;
        RS485Query[i].Length = T32 & 0x000000FF;
        RS485Query[i].StartAddress = (T32 & 0x00FFFF00) >> 8;
        if(Bit_test(SystemSettings,9))RS485Query[i].ReadWriteCmd = 0X04;
        else RS485Query[i].ReadWriteCmd = 0X03;											// Always Read 0x03 command
        RS485Query[i].SlaveID = (T32 & 0xFF000000) >> 24;
		if((RS485Query[i].Length == 0) || (RS485Query[i].SlaveID == 0))break;
		else MaxQueryCount++;
    }while(++i < 20);
	// Where each parameter is in the RS485 Raw buffer
    RS485LenIndex[0] = 0;                                                       // Where each parameter starts
    i = 1;                                                                      
    do{
        RS485LenIndex[i] = (RS485Query[i-1].Length * 2) + RS485LenIndex[i-1];	//To calculate the buffer position
    }while(++i < 20);
	
	// Communication to server
	Load_GPRSParam();
	PeriodicSMSConfig = (UINT16)Read_Ext_EEPDW(0x0888);									// Analog/Flow Channels to send during Periodic SMS
	// Load Alarms that will trigger a SMS
	Temp32.Val = Read_Ext_EEPDW(0x9f0);											// First 4 bytes of Defined SMS Alarms
	DefinedSMSAlarms[0] = Temp32.byte.LB;
	DefinedSMSAlarms[1] = Temp32.byte.HB;
	DefinedSMSAlarms[2] = Temp32.byte.UB;
	DefinedSMSAlarms[3] = Temp32.byte.MB;
	Temp32.Val = Read_Ext_EEPDW(0x9f4);											// Last 4 bytes of Defined SMS Alarms
	DefinedSMSAlarms[4] = Temp32.byte.LB;
	DefinedSMSAlarms[5] = Temp32.byte.HB;
	DefinedSMSAlarms[6] = Temp32.byte.UB;
	DefinedSMSAlarms[7] = Temp32.byte.MB;
	// Load Alarms that will trigger a server alarm message
	Temp32.Val = Read_Ext_EEPDW(0x0e00);											// First 4 bytes of Defined Server Alarms
	DefinedServerAlarms[0] = Temp32.byte.LB;
	DefinedServerAlarms[1] = Temp32.byte.HB;
	DefinedServerAlarms[2] = Temp32.byte.UB;
	DefinedServerAlarms[3] = Temp32.byte.MB;
	Temp32.Val = Read_Ext_EEPDW(0x0e04);											// Last 4 bytes of Defined Server Alarms
	DefinedServerErrors[0] = Temp32.byte.LB;
	DefinedServerErrors[1] = Temp32.byte.HB;
	DefinedServerErrors[2] = Temp32.byte.UB;
	DefinedServerErrors[3] = Temp32.byte.MB;
	
	// Misc
//	SystemMode      = Read_Ext_EEPDW(0x88c);                                          // system mode
    RemoteRelayCtrl = Read_Ext_EEPW(0x00dc);									// Relays defined for remote server side control. These relays will not be used for local relay outputs
    
	// Diagnostic screens
	#if(C_ApplicationID == 1)
    if(Bit_test(SystemSettings,6))MaxScrn = 70;
	else MaxScrn = 64;
    #else
    if(Bit_test(SystemSettings,6))MaxScrn = 68;
	else MaxScrn = 64;
    #endif
	// Blocks to send
    if(Bit_test(SystemSettings,7))PerRecStruct.BlockToSend = 3;
    else PerRecStruct.BlockToSend = 1;
    
    if(Bit_test(SystemSettings,8))DayRecStruct.BlockToSend = 3;
	else DayRecStruct.BlockToSend = 1;
    
//    if(Bit_test(SystemSettings,9))CODETYPE = 1;
//    else CODETYPE = 0;

	// Old Code - to be reviewed
       
    // RS485 Baud Rate Selection
/*    T8 = (SystemSettings & 0x0018) >> 3;
    if(T8 == 0){                                                                // For 9600
        U2BRG = 103;
    }
    else if(T8 == 1){                                                           // For 19200
        U2BRG = 51;
    }
    else if(T8 == 2){                                                           // For 38400
        U2BRG = 25;
    }
    else{                                                                       // For 57600
        U2BRG = 16;
    }
    
    T8 = (SystemSettings & 0x0060) >> 5;
    if(T8 == 1){
        U2MODEbits.PDSEL = 0x02;                                                // Odd Parity
    }
    else if(T8 == 2){
        U2MODEbits.PDSEL = 0x01;                                                // Even Parity
    }
    else{
        U2MODEbits.PDSEL = 0x00;                                                // No parity
    }
    */
    // RS485 SlaveID for Slave Mode
    if(!(Bit_test(SystemSettings,0))){
        RS485SlaveID = Read_Ext_EEPW(0x9c);
    }

// For Programming Menu including Decimal Point
    i = 0;
    do{
        ANSPL[i] /= (float) Pow10[ANDP[i]];
        ANSPH[i] /= (float) Pow10[ANDP[i]];                                      
        ANSPLL[i] /= (float) Pow10[ANDP[i]];  
        UserAnalog4mA[i] /= (float) Pow10[ANDP[i]];
        UserAnalog20mA[i] /= (float) Pow10[ANDP[i]]; 
        ANSPHH[i] /= (float) Pow10[ANDP[i]];   
        RFSPL[i] /= (float) Pow10[RFDP[i]];                                      
        RFSPH[i] /= (float) Pow10[RFDP[i]];                                          
    }while(++i < 8);
    
   
    i = 0;
    do{
        SnapshotDef[i] = Read_Ext_EEPB(0x9f8 + i);
    }while(++i < 8);

    i = 0;
    do{
        PeriodicSMSRS485Config[i] = Read_Ext_EEPB(0xe08 + i);
    }while(++i < 4);
    
    #if (C_ApplicationID == 1)                                                  // TWAD Sump OHT
    ValveMODE       = Read_Ext_EEPW(0x00da);
    SnapshotDef[0] = SnapshotDef[1] = SnapshotDef[2] = SnapshotDef[3] = 0x00;
    SnapshotDef[4] = SnapshotDef[5] = SnapshotDef[6] = SnapshotDef[7] = 0x00;
    SnapshotDef[0] = ConfiguredANChannels;
    SnapshotDef[1] = 0x01;                                                      // One flow channel enabled for Run minutes
    LevelLowIPNum       = Read_Ext_EEPW(0x78) % 9;
    if(LevelLowIPNum){
        LevelLowIPNum -= 1;
    }
    LevelHighIPNum      = Read_Ext_EEPW(0x7a) % 9;
    if(LevelHighIPNum){
        LevelHighIPNum -= 1;
    }
    Pump1FdBkIPNum      = Read_Ext_EEPW(0x7c) % 9;
    if(Pump1FdBkIPNum){
        Pump1FdBkIPNum -= 1;
    }
    Pump2FdBkIPNum      = Read_Ext_EEPW(0x7e) % 9;
    if(Pump2FdBkIPNum){
        Pump2FdBkIPNum -= 1;
    }
    ValveOpenFdBkIPNum  = Read_Ext_EEPW(0x80) % 9;
    if(ValveOpenFdBkIPNum){
        ValveOpenFdBkIPNum -= 1;
    }
    ValveCloseFdBkIPNum = Read_Ext_EEPW(0x82) % 9;
    if(ValveCloseFdBkIPNum){
        ValveCloseFdBkIPNum -= 1;
    }
    AutoManualSWIPNum   = Read_Ext_EEPW(0x84) % 9;
    if(AutoManualSWIPNum){
        AutoManualSWIPNum -= 1;
    }
    HooterOPNum         = Read_Ext_EEPW(0x86) % 9;
    if(HooterOPNum){
        HooterOPNum -= 1;
    }
    Pump1OPNum          = Read_Ext_EEPW(0x88) % 9;
    if(Pump1OPNum){
        Pump1OPNum -= 1;
    }
    Pump2OPNum          = Read_Ext_EEPW(0x8a) % 9;
    if(Pump2OPNum){
        Pump2OPNum -= 1;
    }
    ValveOpenOPNum      = Read_Ext_EEPW(0x8c) % 9;
    if(ValveOpenOPNum){
        ValveOpenOPNum -= 1;
    }
    ValveCloseOPNum     = Read_Ext_EEPW(0x8e) % 9;
    if(ValveCloseOPNum){
        ValveCloseOPNum -= 1;
    }
    
    
    ServerMode          = Read_Ext_EEPDW(0x88c)  % 3;
    
    PumpTotalRunMinutes       = Read_Ext_EEPW(0x70);
    PumpStartWindow[0]        = Read_Ext_EEPW(0x60);
    PumpStopWindow[0]         = Read_Ext_EEPW(0x62);
    PumpStartWindow[1]        = Read_Ext_EEPW(0x64);
    PumpStopWindow[1]         = Read_Ext_EEPW(0x66);
    PumpStartWindow[2]        = Read_Ext_EEPW(0x68);
    PumpStopWindow[2]         = Read_Ext_EEPW(0x6a);
    PumpStartWindow[3]        = Read_Ext_EEPW(0x6c);
    PumpStopWindow[3]         = Read_Ext_EEPW(0x6e);
    PumpOnDelay               = Read_Ext_EEPW(0x08);
    ValveOpenFeedBackTimeout  = Read_Ext_EEPW(0x0a);
    ValveCloseFeedBackTimeout = Read_Ext_EEPW(0x0c);
    PumpOnFeedBackTimeout     = Read_Ext_EEPW(0x0e);
    PumpOffFeedBackTimeout    = Read_Ext_EEPW(0x10);
    LowLevelSetPoint          = (float)ANSPL[0];
    HighLevelSetPoint         = (float)ANSPH[0];
    ACLowSetPoint             = (float)Read_Ext_EEPW(0x12);
    ACLowSetPoint            /= (float)Pow10[ANDP[ACVoltageCHIndex]];
    PumpStartLevel            = (float)Read_Ext_EEPW(0x14);
    PumpStartLevel           /= (float)Pow10[ANDP[SumpLevelCHIndex]];
    PumpStopLevel             = ANSPL[0];
    ValveOpenLevel            = (float)Read_Ext_EEPW(0x18);
    ValveOpenLevel           /= (float)Pow10[ANDP[SumpLevelCHIndex]];
    ValveCloseLevel           = ANSPH[0];
    SumpPiRadius2             = (float)Read_Ext_EEPW(0x1c);
    SumpPiRadius2            /= (float)1000;
    SumpPiRadius2            *= SumpPiRadius2;
    SumpPiRadius2            *= (float)3.14; 
    SumpLengthBreadth         = (float)Read_Ext_EEPW(0x1e) / (float)1000;
    SumpLengthBreadth        *= (float)Read_Ext_EEPW(0x20) / (float)1000;
    ValveCloseTime            = Read_Ext_EEPW(0x22);
    
    ACSinglePhasePreventerIPNum = Read_Ext_EEPW(0x1a) % 9;
    if(ACSinglePhasePreventerIPNum){
        ACSinglePhasePreventerIPNum -= 1; 
    }
    ACNominalPoint            = (float)Read_Ext_EEPW(0x24);
    ACNominalPoint           /= (float)Pow10[ANDP[ACVoltageCHIndex]];
    BatLowSetPoint            = (float)Read_Ext_EEPW(0x26);
    BatLowSetPoint           /= (float)Pow10[ANDP[BatVoltageCHIndex]];
    BatLNominalPoint          = (float)Read_Ext_EEPW(0x28);
    BatLNominalPoint         /= (float)Pow10[ANDP[BatVoltageCHIndex]];
    BatHighSetPoint           = (float)Read_Ext_EEPW(0x2a);
    BatHighSetPoint          /= (float)Pow10[ANDP[BatVoltageCHIndex]];
    BatHNominalPoint          = (float)Read_Ext_EEPW(0x2c);
    BatHNominalPoint         /= (float)Pow10[ANDP[BatVoltageCHIndex]];
    RS485MetricDataLength     = MaxRS485Metrics = 0;
    
    ACTIVEPumps               = CLEAR;
    if(Bit_test(SystemSettings,12)){
        Bit_Set(&ACTIVEPumps,0);
    }
    if(Bit_test(SystemSettings,13)){
        Bit_Set(&ACTIVEPumps,1);
    }
    LevelType                 = Bit_test(SystemSettings,10);
    SumpType                  = Bit_test(SystemSettings,11);
    ValveFeedBackCheck        = Bit_test(SystemSettings,15);
    PumpFeedBackCheck         = Bit_test(SystemSettings,14);
	AutomationSchemeSelection = CLEAR;
	if(Bit_test(SystemSettings,1))Bit_Set(&AutomationSchemeSelection,0);
	if(Bit_test(SystemSettings,2))Bit_Set(&AutomationSchemeSelection,1);
    #endif
    
    CreateEventSnapshot(GsmTxBuff);
   // Code here to calculate the various values that we planned on calculating in ReadConstants - Refer to program for details
}
/* End Function ReadConstant*/

/* Function DisplayUnsigned() - To Display unsigned RS485 Data in the display */
void DisplayUnsigned(BYTE LineNo, UINT32 Value, BYTE dp) {
    PrtCmd(LineAddr[LineNo] + 4);                                               // Start on selected line
    Bin2BCD(Value);
    if (dp > 3)dp = 3;
    DspVal(dp, 6);
}
/*End Function DisplayUnsigned*/

/* Function DisplayFloat() - To Display the float RS485 Data in the display *
void DisplayFloat(BYTE LineNo, float Value, BYTE dp) {
    UINT32 T32;

    PrtCmd(LineAddr[LineNo] + 4);                                               // Start on selected line
    Value *= (float) Pow10[dp];
    T32 = (UINT32)Value; 
    Bin2BCD(T32);
    if (dp > 3)dp = 3;
    DspVal(dp, 6);
}
* End Function DisplayFloat */

/* Function DisplaySigned() - To Display the Signed RS485 Data in the display */
void DisplaySigned(BYTE LineNo, INT32 Value, BYTE dp) {
    PrtCmd(LineAddr[LineNo] + 4);                                               // Start on selected line
    SBin2BCD(Value);
    if (dp > 3)dp = 3;
    DspVal(dp, 6);
}
/* End Function DisplaySigned */

/* Function LogRecords() - To Log the Periodic/Day/ TF Record record*/
void LogRecords(void) {
//    if (DayRecFlag) {
//        DayRecFlag = CLEAR;
//        if(DayRecStruct.StartAddr != DayRecStruct.EndAddr){
//            LogDayRecord(GsmTxBuff);
//            //SendDayRecToServerFlag = 1;                                             // Flag to Send Day Records to server
//        }
//    }
    if (PerRecFlag) {
        PerRecFlag = CLEAR;
        if(PerRecStruct.StartAddr != PerRecStruct.EndAddr){
            CreatePeriodicRecSnap(GsmTxBuff);
            //SendPerRecToServerFlag = 1;                                             // Flag to send Periodic record to server
        }
    }
    if (TFRecFlag) {
        TFRecFlag = CLEAR;
        if(TFRecStruct.StartAddr != TFRecStruct.EndAddr){
            LogTFRecord(GsmTxBuff);
        }
    }
}
/* End Function LogRecord() */

/* Function CalculateValues() - Calculates the various analog values */
void CalculateValues() {
    BYTE i, j;
    float ST32, f;
    i = 0; 
    j = 0;// For all channels
    do {
        if (Bit_test(ConfiguredANChannels, i)) {                                // Have to convert channel
            if(ADCVal[i] < Norm4mA[i])ADCVal[i] = (float)Norm4mA[i]; 
            ST32 = (float) ADCVal[i] - (float) Norm4mA[i];                      // x-clb4ma
            ST32 *= 8192;                                                       // Normalized to 8192
            ST32 /= ((float) Norm20mA[i] - (float) Norm4mA[i]);
            ST32 *= (UserAnalog20mA[i] -  UserAnalog4mA[i]);     // User settings
            ST32 /= 8192;
            ST32 += UserAnalog4mA[i];
            Analog[i] =  ST32;                                           // Converted value in float
            
            // Calculating TF After DP
            f             = (float)TFDec[j] / (float) AnalogFlowK[i];
            f            *= (float)1000; 
            TFAdp[j++]    = (UINT16)f;
        } else Analog[i] = 0;
    } while (++i < 8);
    
#if (C_ApplicationID == 1) 
    // Volume Calculation
    if(SumpType == 0){                                                          // Cylindrical Type
        if(LevelType == 0){                                                     // Level Sensor Based
            WaterVolume = SumpPiRadius2 * SumpLevel;                            // Vol = PI * r2(in meters) * h(in meters) => Liter per m3
        }
        else{                                                                   // Level Switch Based
            WaterVolume = 0;
        }
    }
    else{                                                                       // Rectangular Type
        if(LevelType == 0){                                                     // Level Sensor Based
            WaterVolume = SumpLengthBreadth * SumpLevel;                        // Vol = L(in meters) * B(in meters) * H(in meters)
        }
        else{                                                                   // Level Switch Based
            WaterVolume = 0;
        }
    }
    if(!TestMode)Analog[VolumeChIndex] = WaterVolume;
    // Calculating Run time
    if((Bit_test(Outputs,Pump1OPNum))||(Bit_test(Outputs,Pump2OPNum)) || (ManualModePumpStat)){                                                                 // Checking for Pump status
        if(PrevRunMinute != DateTime.Minutes){
            ++PumpRunningMinutes;
            TF[0]         = PumpRunningMinutes;
            TFDec[0]      = PrevResetDay;
            PrevRunMinute = DateTime.Minutes;
        }
    }
    else{                                                                       // Do nothing
        PrevRunMinute = DateTime.Minutes;
    }
    
#endif
}
/* End Function CalculateValues() */

/* Function EnableADC() - Enable the ADC Function*/
void EnableADC() {
    AD1CON1 = 0b1000010001110000;                                               // A/D enabled, Manual Sampling
    AD1CON2 = 0b0000100000000000;                                               // Straight Samples
    AD1CON3 = 0b0000111100011111;                                               // Sampling and Conversion speeds
    AD1CON4 = 0x0000;                                                           // One word buffer
    AD1CON5 = 0b0000000000000000;                                               // Legacy Mode - Enough for us in this product
    AD1CHS = 0x0000;                                                            // Points to AN0
    ANCFG = 0x0000;                                                             // Bandgap not selected
}
/* End Function EnableADC() */

/* Function EnableI2C() - Enable i2c Function*/
void EnableI2C(void) {
    BYTE i;

    SCLDir = OUTPUT;
    SDADir = OUTPUT;
    SDA = SET;
    __delay_us(1);
    SCL = SET;
    __delay_us(1);
    SDA = CLEAR;
    __delay_us(1);
    SCL = CLEAR;
    __delay_us(1);
    SDA = SET;
    __delay_us(1);
    SCL = SET;
    i = 0;
    do {
        SCL = SET;
        __delay_us(1);
        SCL = CLEAR;
        __delay_us(1);
    } while (++i < 9);
    SCL = SET;
    __delay_us(1);
    SDA = CLEAR;
    __delay_us(1);
    SCL = CLEAR;
    __delay_us(1);
    SCL = SET;
    __delay_us(1);
    SDA = SET;
    __delay_us(1);
    SCL = CLEAR;
    __delay_us(1);

    // I2C
    SCLDir = INPUT;
    SDADir = INPUT;
    I2C1BRG = 40;                                                               //40 - 375hz 32 Mhz, 80khz - 199   //16Mhz, 80khz - 78		// 80KHZ
    I2C1STAT = 0x0000;
    I2C1CON = 0b1000000000000000;
    
    
}
/* End Function EnableI2C() */

/* Function EnableUART - Initializes the port bits and UART For Modem Communication */
void EnableUART(void) {
    // Serial Port 1
    GSM_TX_Dir = INPUT;
    GSM_RX_Dir = INPUT;
    U1MODE = 0b1000100000000000;                                                // BRGH=0,No Parity
    U1STA = 0b0000010000000000;                                                 // Normal Receive - TX Enable
    U1BRG = 103;                                                                // FOsc=32Mhz, FCY=FOSC / 2, 9600 baud
    PowerOnModem();
    GsmPowerONOFFTimer = CLEAR; 
    Nop();
}
/* End Function EnableUART(); */

/* Function EnableRS485() - Initializes the port bits and uart for rs485 communication */
void EnableRS485(){
    //Serial Communication
    U2MODE = 0b1000100000000000;                                                // BRGH=0,No Parity
    U2STA = 0b0000010000000000;                                                 // Normal Receive - TX Enable
    U2BRG = 103;                                                                //FOsc=32Mhz, FCY=FOSC / 2, 9600 baud    
//    U2BRG = 51;                                                                 //FOsc=32Mhz, FCY=FOSC / 2, 19200 baud (Filling point)   
}
/* End function EnableRS485()*/

/* Function DisableUART - DeInitializes the port bits and UART */
void DisableUART(void) {
    // Serial Port 1
    GSM_TX_Pin = CLEAR;
    GSM_RX_Pin = CLEAR;
    GSM_TX_Dir = OUTPUT;
    GSM_RX_Dir = OUTPUT;
    U1MODE = 0b0000000000000000;                                                // BRGH=0, 9600/4800 Baud No Parity
    U1STA = 0b0000000000000000;                                                 // Normal Receive
    U1BRG = 00;                                                                 // 32M/2/16/9600-1 = 103
    PowerOFFModem();
    GsmPowerONOFFTimer = CLEAR; 
    Nop();
}
/* End Function DisableUART(); */

/* Function PowerOnModem() - PowerOn the modem in Software*/
unsigned char PowerOnModem() 
{    
    if(++GsmPowerONOFFTimer > 6){
        GSM_PWR_KEY        = SET;
        GsmPowerONOFFTimer = CLEAR; 
        return 1;
    }
    else{
        GSM_PWR_KEY     = CLEAR;
        return 0;
    }
}
/* End Function PowerOnModem() */

/* Function PowerOFFModem() - PowerOFF the modem in software */
unsigned char PowerOFFModem() 
{
    if(++GsmPowerONOFFTimer > 2){
        GSM_PWR_KEY        = CLEAR;
        GsmPowerONOFFTimer = CLEAR; 
        return 1;
    }
    else{
        GSM_PWR_KEY     = SET;
        return 0;
    }
}
/* END Function PowerOFFModem() */

/* Function EnableInterrupt() - Enable Interrupt */
void EnableInterrupts() {
    IEC0bits.U1RXIE = SET;                                                      // UART 1 RX Interrupt Enable
    IEC1bits.U2RXIE = SET;                                                      // UART 2 RX Interrupt Enable
    IEC0bits.T1IE = SET;                                                        // Timer 1 Interrupt Enable
    INTCON1 = 0x0000;                                                           // PEIE
}
/* End Function EnableInterrupt() */

/* Function InitGPRS() -  Init the GPRS stack*/
void InitGPRS() {
    GPRS_Credentials.ModemCallTime = 500;
    //    GprsGsmCredentials.UsrConfig.bits.DomainNameServer = 1;                   //nist time testing variable
    //    GprsGsmCredentials.UsrConfig.bits.ServerTimeRequest = SET;
    //    GprsGsmCredentials.TimeUpdateData = TimeTempBuffer;
    InitGPRS_GSM_Stack((Send_GUART_Text)SendText_UART1_24Series, (Send_GUART_Data)SendData_UART1_24Series, &GPRS_Credentials);
    Load_MQTTParam();
}
/* End Function InitGPRS() */

/* Function ConfigureGlobalVariables() - Initialized the global variables for this applicarion */
void ConfigureGlobalVariables() {
    
    Screen = 0; ModeChg     = 1;
    Menu = 0; SMSFlag       = 0;
    MaxQueryCount           = 20;
    CurStat = MQTTCurStat   = 0;
    RS485QueryCount         = 0xff;
    ModemStatus1            = 0;
    WaitForGsmRecTimeout    = 0;
    HEADcnt                 = 0;
    ModemStatus1            = InitModemState;
    PrevDate                = 238;
    HealthCounter           = CLEAR;
//    SendModeOfOperationFlag = SET;
    Read_SeqNo              = CLEAR;
    PrevOperationalStatus   = 255;
    ServerModeSeqNum        = 0;
    PrevMinutes             = 60;
    #if(C_ApplicationID == 1)
    CheckLevel              = 1;
    //LevelIsPakkaToOpenValve = 1;
    FirstAfterPowerOn       = SET;
    ModeChangeParamReset    = CLEAR;
    SystemMode              = C_AutoMode;
    ActivePumpNumber        = 0;     
    PrevMode                = 255;
    ServerModeTimeoutCounter       = CLEAR;
    #endif
}

/* Function Handlekeypress() - Handle the key function *///1269766272
void HandleKeyPress(void) 
{
    BYTE PwdFlag;
    
    if(KeyIn) {
        KeyIn = 0;
        if (KeyPressed == DKey) {                                               // Mode change / Manual start stop
            Screen = 0; 
//            PrevAlarms[0] = 7;
//            PrevOutputs = 7;
//            SendPerRecToServerFlag = 1;
            
            //DayRecFlag = SET;
            //PerRecFlag = SET;
            //SendHealthStatusToServerFlag = 1;
        } 
        else if (KeyPressed == PKey) {
            PwdFlag = GetPassword();
            if(PwdFlag == 1){
                PgmMode();                                                      // Test
                ReadConstants();
            }
            else {
                DMsg(0,0,24);
                Delay_ms(500);
                Screen = 0;
            }
        } 
        else if (KeyPressed == UpKey) {
            //PerRecFlag = 1;
            if (++Screen > MaxScrn)Screen = 0;                                       // LCD Screens
        }
        else if (KeyPressed == DwnKey) {
//            PrevOutputs = 7;
            if (--Screen == 0xff)Screen = MaxScrn;
        }
        ModeChg = 1;
    }
    
}
/* End function HandleKeyPress() */

#if (C_ApplicationID == 1)
/*Function SetLED() - Glow the led as per the indication in the panel*/
void SetLED() {
	// Power On
    Bit_Set(&LEDBuf[1], 3);                                                     // Always ON
    
    //Alarm - Auto Manual SW
    if(AutoManualIP){
        Bit_Set(&LEDBuf[1], 2);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[1], 2);
    }
    
    //Warning - Pump #1 Fail
    if(Bit_test(Errors[1],0)){
        Bit_Set(&LEDBuf[1],1);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[1],1);
    }
    
    //Timer - Pump #2 Fail
    if(Bit_test(Errors[1],1)){
        Bit_Set(&LEDBuf[1],0);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[1],0);
    }
    
    //Relay #1 - 
    if(Bit_test(Outputs,7)){
        Bit_Set(&LEDBuf[0],0);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0],0);
    }
    
    //Relay #2 - 
    if(Bit_test(Outputs,6)){
        Bit_Set(&LEDBuf[0],1);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0], 1);
    }
    
    //Relay #3 - 
    if(Bit_test(Outputs,5)){
        Bit_Set(&LEDBuf[0],2);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0], 2);
    }
    
    //Relay #4 - 
    if(Bit_test(Outputs,4)){
        Bit_Set(&LEDBuf[0],3);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0], 3);
    }
    
    //Relay #5 - 
    if(Bit_test(Outputs,3)){
        Bit_Set(&LEDBuf[0],4);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0], 4);
    }
    
    //Relay #6 - 
    if(Bit_test(Outputs,2)){
        Bit_Set(&LEDBuf[0],5);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0], 5);
    }
    
    //Relay #7 - 
    if(Bit_test(Outputs,1)){
        Bit_Set(&LEDBuf[0],6);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0], 6);
    }
    
    //Relay #8 - 
    if(Bit_test(Outputs,0)){
        Bit_Set(&LEDBuf[0],7);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0], 7);
    }
    
    //Signal - Pump 1 FD 
    if((Pump1FeedBackIP)){
        Bit_Set(&LEDBuf[1],7);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[1],7);
    }
    
    //Network - Pump 2 FD 
    if(Pump2FeedBackIP){
        Bit_Set(&LEDBuf[1],6);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[1],6);
    }
    
    //Modem ON - Valve open FD
    if(ValveOpenFeedbackIP){
        Bit_Set(&LEDBuf[1],5);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[1],5);
    }
    
    //Modem Error - Valve Close FD
    if(ValveCloseFeedbackIP){
        Bit_Set(&LEDBuf[1],4);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[1],4);
    }
}

#else
    
 /*Function SetLED() - Glow the led as per the indication in the panel*/
void SetLED() {   
	// Power On
	Bit_Set(&LEDBuf[1], 3);
    
    //Alarm 
    if(Alarms[0] && Alarms[1] && Alarms[2] && Alarms[3]){
        Bit_Set(&LEDBuf[1], 2);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[1], 2);
    }
    
    //Warning 
    Bit_Clear(&LEDBuf[1],1);
    
    //Timer 
    Bit_Clear(&LEDBuf[1],0);
    
    //Relay #1 - 
    if(Bit_test(Outputs,7)){
        Bit_Set(&LEDBuf[0],0);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0],0);
    }
    
    //Relay #2 - 
    if(Bit_test(Outputs,6)){
        Bit_Set(&LEDBuf[0],1);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0], 1);
    }
    
    //Relay #3 - 
    if(Bit_test(Outputs,5)){
        Bit_Set(&LEDBuf[0],2);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0], 2);
    }
    
    //Relay #4 - 
    if(Bit_test(Outputs,4)){
        Bit_Set(&LEDBuf[0],3);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0], 3);
    }
    
    //Relay #5 - 
    if(Bit_test(Outputs,3)){
        Bit_Set(&LEDBuf[0],4);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0], 4);
    }
    
    //Relay #6 - 
    if(Bit_test(Outputs,2)){
        Bit_Set(&LEDBuf[0],5);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0], 5);
    }
    
    //Relay #7 - 
    if(Bit_test(Outputs,1)){
        Bit_Set(&LEDBuf[0],6);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0], 6);
    }
    
    //Relay #8 - 
    if(Bit_test(Outputs,0)){
        Bit_Set(&LEDBuf[0],7);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[0], 7);
    }
    
    //Signal 
    if(ModemIntVar.CSQ >= 15){
        Bit_Set(&LEDBuf[1],7);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[1],7);
    }
    
    //Network 
    if(ModemNetwork){
        Bit_Set(&LEDBuf[1],6);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[1],6);
    }
    
    //Modem ON 
    if(ModemOnFLAG){
        Bit_Set(&LEDBuf[1],5);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[1],5);
    }
    
    //Modem Error 
    if(ModemReturn.Response == C_ModemFault){
        Bit_Set(&LEDBuf[1],4);                                                 
    }
    else{
        Bit_Clear(&LEDBuf[1],4);
    }
}

#endif

/* Function _T1Interrupt() - Handles Timer Interrupt */
void _ISR _T1Interrupt(void)                                                    // 16M/2/1/8000 = 1000 Interrupts per second
{
	BYTE j, TmpPulse, T8;
    UINT16 FlowIp, T16;
    BYTE NoOfKeysPressed;
    #if(C_ApplicationID == 0)
    BYTE Channel, DataIndex, Mode;
    UINT32 T32;
    float f;
    #endif
    IFS0bits.T1IF = CLEAR;
	// Find Flow from pulse inputs
	FlowIp = PORTD & 0xFF00;													// Pulse input channels RD15,RD14,RD13,RD12,RD8,RD9,RD10,RD11
	Inputs = (FlowIp >> 8);
    Inputs = HardwareIPAlignment(Inputs);
    T16 = (~FlowIp) & PrevFlowIp;                                               // 1 to 0 transition
	PrevFlowIp = FlowIp;  
//    TmpPulse = HardwarePulseAlignment(T16);                                     // Arrange the pulse according to the hardware
//    i = 0; j = 0;
//    do{
//        if(Bit_test(ConfiguredFlowChannels, (i + 8))){                                          // Configured for Flow and active channel (LSB Pulse, MSB Analog)
//            if(Bit_test(TmpPulse,i)){
//                TFCount[i]++;
//                RFCount[i]++;
//            }
//            j++;
//        }                                                                       // Only 8 Analog and Digital Flows - Should be checked in ReadConstants()            
//    }while(++i < 8);
    
    
    
    
    
    TmpPulse = HardwarePulseAlignment(T16);                                     // Arrange the pulse according to the hardware
    // Pulse collection
    j = 0;
    while(j < DigFlowCount){
        Index         = DigFlowINDEX[j++];
        if(Bit_test(TmpPulse,Index)){
            TFCount[Index]++;
            RFCount[Index]++;
        }
    
    }
    
	// Scan Keys
	PORTD |= 0x0060;                                                             // Blank LED's 
    TRISF = 0x0FC;                                                              // Turn Them to inputs to read status
    Delay_us(1);                                                                // Need to discuss
    //Scan();
    
     
   
    NoOfKeysPressed = 0;
    ScanVal = 0xf0;
    if(Key1)Bit_Set(&ScanVal, 0);
    else ++NoOfKeysPressed;
    if(Key2)Bit_Set(&ScanVal, 1);
    else ++NoOfKeysPressed;
    if(Key3)Bit_Set(&ScanVal, 2);
    else ++NoOfKeysPressed;
    if(Key4)Bit_Set(&ScanVal, 3);
    else ++NoOfKeysPressed;
    
    TRISF = 0x000;
    
    if(ScanVal == 0xff){                                       // No Key Pressed
//       if(SingleKeyCounter == 500){
//           KeyPressed = (SingleKeyPressed << 4);                // Testing
//           KeyIn = 1;
//       }
       if(SingleKeyCounter > 40){                             // Action when released
          KeyPressed = SingleKeyPressed;
          KeyIn = 1;
       }
       else if(MultipleKeyCounter > 40){                      // Multiple key pressed and released
          KeyPressed = MultipleKeyPressed;
          KeyIn = 1;
       }
       SingleKeyCounter = MultipleKeyCounter = 0;
       MutiKeyDebouncer = 0;
    }
    else{                                                       // Some key pressed
       if(NoOfKeysPressed == 1){
          SingleKeyCounter++;
          SingleKeyPressed = ~ScanVal;
          if(MutiKeyDebouncer){
             KeyIn = 1;
             KeyPressed = MultipleKeyPressed;            
             SingleKeyCounter = MultipleKeyCounter = MutiKeyDebouncer = 0;
          }
          else if(SingleKeyCounter > 240){                       // Single Long Press
             //SingleKeyCounter = 500;
             KeyPressed = (SingleKeyPressed << 4);                // Testing
             KeyIn = 1;
             SingleKeyCounter = 0;
          }
       }
       else{
          MultipleKeyCounter++;
          MultipleKeyPressed = ~ScanVal;
          SingleKeyCounter = 0;                                     // Remove this possibility
          if(MultipleKeyCounter > 200)MutiKeyDebouncer = 1;
          else if(MultipleKeyCounter > 5000){                       // Multiple Long Key Pressed
             //MultipleKeyCounter = 5000;
             KeyPressed = (MultipleKeyPressed << 4);
             KeyIn = 1;
             MultipleKeyCounter = 0;
          }
       }
    }
    
    /*	ScanVal = PORTF & 0xFC;                                                     // Form Key Input byte
	TRISF = 0x000;                                                              // Back to output for LED/Display
	// Scan Keyboard
	if(!KState){                                                                // Key Not pressed
		if(ScanVal != 0xFC){
			KState = 1;
			KeyPressCounter = ExtendedKey = 0;
		}
	}
	else if(KState){                                                            // Some key(s) pressed
		if(++KeyPressCounter > 65000)KState = 0;
		else{
			if(KeyPressCounter == 10){
                KeyPressed = ~ScanVal & 0xFC;                                       // Key Pressed
                KeyIn = 1;  }                           // Consistently pressed for 25 Interrupts
			else if(KeyPressCounter > 1000){
                KeyPressed = ~ScanVal & 0xFC;                                       // Key Pressed
                KeyIn = 1;                                                      // Extended Press
                KeyPressed = (KeyPressed << 8);                              
            }
			if(ScanVal == 0xFC)KState = 0;
		}
	}
*/
	// Write to LCD
	if(LCDAccess){                                                              // LCD Access bit
		if(LCDCommand)PORTF &= ~0x100;                                          // RS = 1, E = 0
		else PORTF |= 0x100;
        DelayCycles(2);
        LATF &= ~0x0FF;
        DelayCycles(2);
		LATF |= LCDData;
        DelayCycles(2);
		PORTA |= 0x4000;                                                        // E = 1
        DelayCycles(2);
		PORTA &= ~0x4000;                                                       // E = 0
		LCDAccess = 0;                                                          // Finished with LCD communication
	}

    // Display LED Multiplex
	Anode = ~Anode;
	if(!Anode){
        T8     = ~LEDBuf[0];                                                    // RE6
		PORTF  = T8;
		PORTD &= ~0x40;                                                         
	}
	else{
		T8     = ~LEDBuf[1];                                                    // RE5
        PORTF  = T8;
		PORTD &= ~0x20;                                                         
	}
	if(++ADCTimer > 19){
		UpdateAnalog();                                                         // All analog parameters
		ADCTimer = 0;
	}
    if(++HalfASecondCounter > 499){
        HalfASecondCounter = 0;
        HalfASecondFlag = SET;
    }
	// Display Refresh
	if(++InterruptCounter > 999){
        InterruptCounter = 0;
//        Inputs = *((BYTE *)&T16+1);                                             // For Display purpose
		Refresh_1sFlag = SET;
   
        #if(C_ApplicationID == 1)
        
        
        #else
        // Flow Calculations
    
        // Analog Flow Calculations
        j = 0;
        while(j < AnFlowCount){
            Channel       = AnFlowINDEX[j];
            RF[j]         = Analog[Channel];                                        // xx/yy
            f             = Analog[Channel];// * (float)Pow10[TFDP[Channel]];
            T32           = (UINT32)f;
            TFDec[j]     += T32;
            TF[j]        += (TFDec[j] / AnalogFlowK[Channel]);                      // xx
            TFDec[j]     %= AnalogFlowK[Channel];                                   //.yy
//            f             = (float)TFDec[j] / (float) AnalogFlowK[Channel];
//            f            *= (float)1000; 
//            TFAdp[j]      = (UINT16)f;
            j++;
        }

        
       
        // Digital Flow Calculation
        DataIndex = AnFlowCount;                                                    
        j         = 0;
        while(j < DigFlowCount){
            Channel        = DigFlowINDEX[j];                                       // Hardware dependent channel number
            Mode           = PulseNature[Channel];
            
            
            // RF calculation
            FlowPulseBuff[Channel][FBufCounter[Channel]] = RFCount[Channel];
            if(++FBufCounter[Channel] >= C_FlowBufferCount)FBufCounter[Channel] = 0;     // Circular buffer
            RFCount[Channel] = 0; 
            
            
            // TF calculation
            
            T32            = TFCount[Channel];
            if(Mode == 2){
                T32              *= DigitalFlowK[Channel];
                T32              += TFDec[DataIndex];
                TF[DataIndex]    += (T32 / 1000);
                TFDec[DataIndex]  = T32 % 1000; 
//                TFAdp[DataIndex]  = TFDec[DataIndex];
            }
            else if(Mode == 3){
                T32              *= DigitalFlowK[Channel];
                TF[DataIndex]    += T32; 
//                TFAdp[DataIndex]  = 0;
            }
            else{
                TFDec[DataIndex] += T32;
                TF[DataIndex]    += (TFDec[DataIndex]/DigitalFlowK[Channel]);
                TFDec[DataIndex] %= DigitalFlowK[Channel];
//                f                 = (float)TFDec[DataIndex] / (float) DigitalFlowK[Channel];
//                f                *= (float)1000; 
//                TFAdp[DataIndex]  = (UINT16)f;
            }

            
            /*
             
             */
//            if(Bit_test(RFTFInLt,Channel)){                                       
//                T32            = TFCount[Channel];
//                T32           *= DigitalFlowK[Channel];
//                TF[DataIndex] += T32;                                        
//            }
//            else{                                                           
//                T32               = TFCount[Index];
//                TFDec[DataIndex] += T32;
//                TF[DataIndex]    += (TFDec[DataIndex]/DigitalFlowK[Channel]);
//                TFDec[DataIndex] %= DigitalFlowK[Channel];
//            }
            TFCount[Channel] = 0;
            j++;
            DataIndex++;
        }
        #endif
    
    }
    
    if(++RS485RcvCounter > C_Rcv35Time) RS485RcvCounter = C_Rcv35Time+1;
    
    if(WaitForGsmRecTimeout){
        if(++GSMRecTimer >= 5){
            if((GPRS_Credentials.RcvCount == 0)&&(HEADcnt == 0)){
                WaitForGsmRecTimeout = 0;
            }
            else GSMRecTimer          = 5;
        }
    }
}
/* END Function _T1Interrupt() */

/* Function _U1RXInterrupt() - Handles UART1 Interrupt( GSM modem ) */
void _ISR _U1RXInterrupt(void)
{
    UINT16 T16;
    
    IFS0bits.U1RXIF = CLEAR;                                                    //Interrupt Cleared
    T16 = U1STA;                                                                // Read Status bits
	if(T16 & 0x0006){ T16 = U1RXREG; U1STA &= ~0x0002; }                        // If FERR bit or OERR bit is set
	else{
		T16 = U1RXREG;                                                          // Have to read to clear flags
        if(GSMEntryState != C_SendData){
            GPRS_Credentials.RcvDataBuffer[GPRS_Credentials.RcvCount++] = T16;      // Store byte in message array
            if(GPRS_Credentials.RcvCount > (C_GsmRxbuffersize - 1))GPRS_Credentials.RcvCount =(C_GsmRxbuffersize - 1);
            WaitForGsmRecTimeout = 0;
            GSMRecTimer          = 0;
        }
        else{
            if(!WaitForGsmRecTimeout){
                    if(((GPRS_Credentials.RcvCount + 2) % C_GsmRxbuffersize) != HEADcnt){																		// Message can be accomodated in buffer
                            GPRS_Credentials.RcvDataBuffer[GPRS_Credentials.RcvCount] = T16;															// Store byte in message array
                            GPRS_Credentials.RcvCount++;
                            GPRS_Credentials.RcvCount = GPRS_Credentials.RcvCount % C_GsmRxbuffersize;
                    }
                    else{
                        WaitForGsmRecTimeout = 1;
                        GSMRecTimer          = 0;
                    }
            }
            else{
                GSMRecTimer          = 0;
            }
        }
    }
}
/* END Function _U1RXInterrupt() */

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
			if(RS485RcvCount < 200){                                            // Message can be accomodated in buffer
				RS485RcvBuf[RS485RcvCount++] = T16;                             // Store byte in message array
			}
			else R485MsgStatus = CLEAR;                                         // Message overflow
		}
        RS485RcvCounter = CLEAR;
    }
}
/* END Function _U2RXInterrupt() */





/* Function Scan() - Scans the keyboard and finds the pressed key */
void Scan(void)
{   // Possible Key Press Detection
   // Individual Key Press detected when key is released
   // Individual Key Press for long time
   // 2 Key Pressed short time
   // 2 Key pressed long time
   unsigned char NoOfKeysPressed;
   
   NoOfKeysPressed = 0;
   ScanVal = 0xf0;
   if(Key1)Bit_Set(&ScanVal, 0);
   else ++NoOfKeysPressed;
   if(Key2)Bit_Set(&ScanVal, 1);
   else ++NoOfKeysPressed;
   if(Key3)Bit_Set(&ScanVal, 2);
   else ++NoOfKeysPressed;
   if(Key4)Bit_Set(&ScanVal, 3);
   else ++NoOfKeysPressed;
   if(ScanVal == 0xff){                                       // No Key Pressed
      if(SingleKeyCounter == 500){
          KeyPressed = (SingleKeyPressed << 4);                // Testing
          KeyIn = 1;
      }
      else if(SingleKeyCounter > 40){                             // Action when released
         KeyPressed = SingleKeyPressed;
         KeyIn = 1;
      }
      else if(MultipleKeyCounter > 40){                      // Multiple key pressed and released
         KeyPressed = MultipleKeyPressed;
         KeyIn = 1;
      }
      SingleKeyCounter = MultipleKeyCounter = 0;
      MutiKeyDebouncer = 0;
   }
   else{                                                       // Some key pressed
      if(NoOfKeysPressed == 1){
         SingleKeyCounter++;
         SingleKeyPressed = ~ScanVal;
         if(MutiKeyDebouncer){
            KeyIn = 1;
            KeyPressed = MultipleKeyPressed;            
            SingleKeyCounter = MultipleKeyCounter = MutiKeyDebouncer = 0;
         }
         else if(SingleKeyCounter > 500){                       // Single Long Press
            SingleKeyCounter = 500;
         }
      }
      else{
         MultipleKeyCounter++;
         MultipleKeyPressed = ~ScanVal;
         SingleKeyCounter = 0;                                     // Remove this possibility
         if(MultipleKeyCounter > 200)MutiKeyDebouncer = 1;
         else if(MultipleKeyCounter > 5000){                       // Multiple Long Key Pressed
            //MultipleKeyCounter = 5000;
            KeyPressed = (MultipleKeyPressed << 4);
            KeyIn = 1;
            MultipleKeyCounter = 0;
         }
      }
   }
}

/* End Function Scan() */

/* Function UpdateFlow() - Updates Rate/Total flow for each channel */
void UpdateFlow(void)
{	
    BYTE i, j, Index, DataIndex, Mode;
    UINT16 T16;
	float f;
	
    DataIndex = AnFlowCount;
    i = 0;
    while(i < DigFlowCount){
        Index         = DigFlowINDEX[i];
        Mode          = PulseNature[Index];
        T16 = 0;
        j   = 0;
        do{
            T16 += FlowPulseBuff[Index][j];
        }while(++j < C_FlowBufferCount);
    
        if(Mode == 2){
            f    = (float)T16;
            f   *= (float)DigitalFlowK[Index];
            f   *= (float)((float)3600.00/(float)C_FlowBufferCount);                                     // litre/hr
            f   /= (float)1000;
            RF[DataIndex] = f;
            
            // Calculating TF After DP
            TFAdp[DataIndex]  = TFDec[DataIndex];
        }
        else if(Mode == 3){
            f    = (float)T16;
            f   *= (float)DigitalFlowK[Index];
            f   *= (float)((float)3600.00/(float)C_FlowBufferCount);                                     // litre/hr
            RF[DataIndex] = f;
            
            // Calculating TF After DP
            TFAdp[DataIndex]  = 0;
        }
        else{
            // Pulses per liter
            f    = (float)T16;
            f   /= (float)DigitalFlowK[Index];
            f   *= (float)((float)3600.00/(float)C_FlowBufferCount);                                   // m3/hr
            RF[DataIndex] = f;
            
            // Calculating TF After DP
            f                 = (float)TFDec[DataIndex] / (float) DigitalFlowK[Index];
            f                *= (float)1000; 
            TFAdp[DataIndex]  = (UINT16)f;
        }
        
        DataIndex++;
        i++;
    }
    
}
/* End Function UpdateFlow() */

/* Function Init_LCD() - Initializes 2 line LCD display */
void Init_LCD(void){
    BYTE i;
    i = 4;
    while (--i)
    {
        ClrWdt();
        PrtCmd(0x38);
        Delay_ms(10);
        ClrWdt();
    }
    PrtCmd(0x06);
    Delay_ms(30);
    PrtCmd(0x0c);
    Delay_ms(30);
}

/* End Function Init_LCD() */


/* Function HandleModemCommunication() - To Handle the modem communication */
void HandleModemCommunication()
{
    BYTE GSMRes;
    UINT32 TimeTaken;
    DateTimeStruct RTCClone;
    
    GSMRes = CLEAR;
    TimeTakenForLastCom++;
    if(GSMEntryState == C_Open_Modem){                                          // Modem Init
        ModemInitialization(&ModemReturn, &ModemIntVar);
        if(ModemReturn.Response == C_ModemInitSuccess){
            if(SMSFlag){
                GSMEntryState = C_LoadSMS;
                PrevState = 1;
            }
            else{
                GSMEntryState = InitSucess; 
                PrevState = 0;
            }
            if(UpdateTimeServerParam){
                LoadNISTServerParam();
            }
        }
        else if(ModemReturn.Response == C_TimeReceived){
            if(UpdateTimefromModem){
                if(ModemIntVar.DateTime.Year > 17){
                    if(ModemIntVar.DateTime.Hours < 24){
                        ReadRTC_ISL1208(&RTCClone);
                        if(RTCClone.Year < 19)UpdateRTC(&ModemIntVar.DateTime);
                        else{
                            if(RTCClone.Hours > ModemIntVar.DateTime.Hours){
                                if((RTCClone.Hours - ModemIntVar.DateTime.Hours) < 2)UpdateRTC(&ModemIntVar.DateTime);
                                else if(RTCClone.Hours == 23){
                                    if(ModemIntVar.DateTime.Hours == 0)UpdateRTC(&ModemIntVar.DateTime);
                                }
                            }
                            else{
                                if((ModemIntVar.DateTime.Hours - RTCClone.Hours) < 2)UpdateRTC(&ModemIntVar.DateTime);
                                else if(ModemIntVar.DateTime.Hours == 23){
                                    if(RTCClone.Hours == 0)UpdateRTC(&ModemIntVar.DateTime);
                                    if(RTCClone.Hours == 23)UpdateRTC(&ModemIntVar.DateTime);
                                }
                            }
                        }
                        //UpdateRTC(&ModemIntVar.DateTime);
                    }
                }
                UpdateTimefromModem = CLEAR;      
            }
//            if(UpdateTimefromModem){
//                UpdateRTC(&ModemIntVar.DateTime);
//                UpdateTimefromModem = CLEAR;      
//            }
        }
        else if(ModemReturn.Response == C_ModemFault){ 
            GSMEntryState = RstModemState;        
        }
            GSMConnTime++;
    }
    else if(GSMEntryState == RstModemState){
        if(++GSMResetCounter < 3){
            DisableUART();
            EnableUART();
            GSMEntryState = C_Open_Modem;
        }
        else{
            GSMEntryState = C_Shutdownmodem;
        } 
    }
    else if(GSMEntryState == InitSucess){
        OpenGPRSConnection(GsmTxBuff, &ModemReturn, &OpenGprsCredential);       // Open TCP state
        if((ModemReturn.Response == C_TCPAlreadyOpened)||(ModemReturn.Response == C_TCPConnectionCopened)){
//            if(UpdateTimefromServer){
//                if(!GPRS_Credentials.UsrConfig.bits.ServerTimeRequest){
//                    ParseTimeFromServer(TimeTempBuffer,&DateTime);
//                    UpdateRTC(&DateTime);
//                    GSMEntryState = C_Shutdownmodem;
//                    GSMResetCounter = 0;
//                    ReadRTC_ISL1208(&DateTime); 
//                }
//                UpdateTimefromServer = CLEAR;
//                Load_GPRSParam();
//            }
            if(UpdateTimeServerParam){
                if(!GPRS_Credentials.UsrConfig.bits.ServerTimeRequest){
                    ParseTimeFromServer(TimeTempBuffer,&DateTime);
                    if(DateTime.Year > 18){
                        if(ModemIntVar.DateTime.Hours < 24){
                            ReadRTC_ISL1208(&RTCClone);
                            if(RTCClone.Year < 19)UpdateRTC(&DateTime);
                            else{
                                if(RTCClone.Hours > DateTime.Hours){
                                    if((RTCClone.Hours - DateTime.Hours) < 2)UpdateRTC(&DateTime);
                                    else if(RTCClone.Hours == 23){
                                        if(DateTime.Hours == 0)UpdateRTC(&DateTime);
                                    }
                                }
                                else{
                                    if((DateTime.Hours - RTCClone.Hours) < 2)UpdateRTC(&DateTime);
                                    else if(DateTime.Hours == 23){
                                        if(RTCClone.Hours == 0)UpdateRTC(&DateTime);
                                        if(RTCClone.Hours == 23)UpdateRTC(&DateTime);
                                    }
                                }
                            }
                        }
                    }
                    GSMEntryState = RstModemState;
                    GSMResetCounter = 0;
                    ReadRTC_ISL1208(&DateTime); 
                }
                UpdateTimeServerParam = CLEAR;
                Load_GPRSParam();
            }
            else{
                GSMRes = C_TCPConnectionCopened;
                GSMEntryState = C_SendData;
                HandlerState = LoadConnectionCredits;
                GPRS_Credentials.RcvCount = 0;
                HEADcnt                   = 0;
                GSMRecTimer               = 0;
            }
        }
        else if(ModemReturn.Response == C_TCPConnectionFail){
            GSMEntryState = C_CloseConnection;
        }
        else if (ModemReturn.Response == C_ModemFault){
            GSMEntryState = C_Shutdownmodem;
        }
        GPRSConnTime++;
    }
    else if(GSMEntryState == C_SendData){                                       
        GSMRes = HandleMQTTCommunication();                                              // Handle mqtt communication and send all the data to the server
        if(GSMRes == 100){
            GSMEntryState = C_CloseConnection;
            RstCntr      = CLEAR;
            GPRSConnTime = CLEAR;
        }
        else if(GSMRes){
            GSMEntryState = C_CloseConnection;
            GPRSConnTime = CLEAR;
        }
        else{}    
        ModemNetwork = SET;
    }
    else if(GSMEntryState == C_CloseConnection){
        CloseGPRSConnection(GsmTxBuff, &ModemReturn);
        if(ModemReturn.Response == C_GPRSClosedSuccessfully) {   
            GSMRes = C_GPRSClosedSuccessfully;
            GSMEntryState = C_Shutdownmodem;
        }
        else if (ModemReturn.Response == C_ModemFault){
            GSMRes = C_ModemFault;
            GSMEntryState = C_Shutdownmodem;
        }
    }
    else if(GSMEntryState == C_Shutdownmodem){
        GSMRes = ShutDownModem(1);
        if(GSMRes == C_PowerDownSuccessfully) {                                   //Enter Sleep Mode
            if(!PrevState){
                GSMCommunicateFlag = CLEAR;
            }
            else{
                SMSFlag = CLEAR;
                PeriodicSMSFlag = 0;
                SendSMSAlertsFlag = 0;
            }
            ModemStatus1 = PowerDown;
            GSMEntryState = C_Open_Modem;
        }
        else if(GSMRes == C_ImproperShutDown){
            if(!PrevState){
                GSMCommunicateFlag = CLEAR;
            }
            else{
                SMSFlag = CLEAR;
                PeriodicSMSFlag = 0;
                SendSMSAlertsFlag = 0;
            }
            GSMEntryState = C_Open_Modem;
            ModemStatus1 = PowerDown;
        }
    }
    else if(GSMEntryState == C_LoadSMS){
        SMSTimeOutFlag = 0;
        PhNo = 0;
        if(PeriodicSMSFlag || SendSMSAlertsFlag){
            CreateSMSToSend(&GsmTxBuff[200]);
            GSMEntryState = C_SendSMS;
        }
        else{
            GSMEntryState = C_Shutdownmodem;
//            PeriodicSMSFlag = 0;
//            SendSMSAlertsFlag = 0;
        }
    }
    else if(GSMEntryState == C_SendSMS){
        GSMRes = SendSubscriberMSg(&PhoneNo[PhNo][0], &GsmTxBuff[200], &TimeTaken);
        if(GSMRes == C_MesgSentSuccessfully){
            if(++PhNo >= MaxPhNos){
                GSMEntryState = C_LoadSMS;
            }
        }
        else if(GSMRes == C_ModemFault){	
            GSMEntryState = C_Shutdownmodem;
//            SMSFlag = CLEAR;
//            PeriodicSMSFlag = 0;
//            SendSMSAlertsFlag = 0;
        }
        else if(GSMRes == C_MgsSendingError){
            if(++SMSTimeOutFlag < 3){

            }
            else{
                GSMEntryState = C_Shutdownmodem; 
//                PeriodicSMSFlag = 0;
//                SendSMSAlertsFlag = 0;
//                SMSFlag = CLEAR;
//                ModemStatus1 = PowerDown;
            }
        }
    }
}
/* End Function HandleModemCommunication() */


/* Function LoadPeriodicHeader() - Creates the periodic header */
BYTE LoadDayHeader(unsigned char *BufPtr, UINT32 SeqNo)
{	BYTE *Ptr8, i, j, Limit;
	UINT32 T32;
	UINT16 T16, TotalBytes=0, CRC;
	Ptr8 = BufPtr;
	*Ptr8++ = 0x02;                                                             // Periodic Header
	Ptr8 += 2;                                                                  // Save Space for LLLL
    Serialize32BitMSB(Ptr8, SeqNo);                                             // Sequence No
    Ptr8 += 4;
    Serialize32BitMSB(Ptr8, UnitID);                                            // UnitID No
	Ptr8 += 4;
    *Ptr8++ = 0;                                                                // Data & Time Metric ID (MSB)
    *Ptr8++ = 1;                                                                // Data & Time Metric ID (LSB)
    TotalBytes += 10;
	// flow metric id
    i = 0;
    Limit = AnFlowCount + DigFlowCount;
    while(i < Limit){
        j = i * 4;
        T32 = Read_Ext_EEPDW(j + 0x4c0);									// Load Sensor ID
        Serialize32BitMSB(Ptr8, T32);
        Ptr8 += 4;
        j = i * 2;
        T16 = Read_Ext_EEPW(j + 0x680);										// Load Metric
        Serialize16BitMSB(Ptr8, T16);
        Ptr8 += 2;
        TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)
        i++;
    }
    
//    i =0;
//    do{
//        if(Bit_test(ConfiguredFlowChannels, i+8)){
//			j = i * 4;
//			T32 = Read_Ext_EEPDW(j + 0x4c0);									// Load Sensor ID
//            Serialize32BitMSB(Ptr8, T32);
//            Ptr8 += 4;
//			j = i * 2;
//			T16 = Read_Ext_EEPW(j + 0x680);										// Load Metric
//            Serialize16BitMSB(Ptr8, T16);
//            Ptr8 += 2;
//            TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)
//            
//        }
//    }while(++i < 8);
	
	// Load RS485 sensors and metrics
/*	i = 0;
	do{
		j = i * 2;
		T16 = Read_Ext_EEPW(j + 0x688);
		if((T16 >= 1) && (T16 < 19)){                                           // Metric ID 1 - 18 
			j = i * 4;
			T32 = Read_Ext_EEPDW(j + 0x4d8);
            Serialize32BitMSB(Ptr8, T32);
            Ptr8 += 4;
            Serialize16BitMSB(Ptr8, T16);
            Ptr8 += 2;
			// Load Metric
            TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)            
		}
	}while(++i < 100);   */                                                       // 100 words max
    TotalBytes += 2;                                                            //Including CRC
    BufPtr++;                                                                  //To Set the Exact position to the Second Byte
	*BufPtr++ =  *((BYTE *)&TotalBytes+1);
	*BufPtr++ =  *((BYTE *)&TotalBytes);
	CRC = CalcCRC(Ptr8, (TotalBytes+1));                                        // Exclude CRC (3 bytes in top and exclude the crc in totalbytes(3-2))
    Serialize16BitMSB(Ptr8, CRC);                                               // Load CRC
    
    return (TotalBytes + 3);
}
/* End Function LoadPeriodicHeader() */


/* Function LoadPeriodicHeader() - Creates the periodic header */
BYTE LoadPeriodicHeader(unsigned char *BufPtr, UINT32 SeqNo)
{	BYTE *Ptr8, i, j, Limit;
	UINT32 T32;
	UINT16 T16, TotalBytes=0, CRC;
	Ptr8 = BufPtr;
	*Ptr8++ = 0x01;                                                             // Periodic Header
	Ptr8 += 2;                                                                  // Save Space for LLLL
    Serialize32BitMSB(Ptr8, SeqNo);                                             // Sequence No
    Ptr8 += 4;
    Serialize32BitMSB(Ptr8, UnitID);                                            // UnitID No
	Ptr8 += 4;
    *Ptr8++ = 0;                                                                // Data & Time Metric ID (MSB)
    *Ptr8++ = 1;                                                                // Data & Time Metric ID (LSB)
    TotalBytes += 10;
	i = 0;                                                                      // Analog and Flow
	do{
		if(Bit_test(ConfiguredANChannels, i)){
			j = i * 4;
			T32 = Read_Ext_EEPDW(j + 0x4a0);									// Load Sensor ID
            Serialize32BitMSB(Ptr8, T32);
            Ptr8 += 4;
			j = i * 2;
			T16 = Read_Ext_EEPW(j + 0x670);										// Load Metric
            Serialize16BitMSB(Ptr8, T16);
            Ptr8 += 2;
            TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)
		}
	}while(++i < 8);
     
    // flow metric id
    i = 0;
    Limit = AnFlowCount + DigFlowCount;
    while(i < Limit){
        j = i * 4;
        T32 = Read_Ext_EEPDW(j + 0x4c0);									// Load Sensor ID
        Serialize32BitMSB(Ptr8, T32);
        Ptr8 += 4;
        j = i * 2;
        T16 = Read_Ext_EEPW(j + 0x680);										// Load Metric
        Serialize16BitMSB(Ptr8, T16);
        Ptr8 += 2;
        TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)
        i++;
    }
    
//    i =0;
//    do{
//        if(Bit_test(ConfiguredFlowChannels, i+8)){
//			j = i * 4;
//			T32 = Read_Ext_EEPDW(j + 0x4c0);									// Load Sensor ID
//            Serialize32BitMSB(Ptr8, T32);
//            Ptr8 += 4;
//			j = i * 2;
//			T16 = Read_Ext_EEPW(j + 0x680);										// Load Metric
//            Serialize16BitMSB(Ptr8, T16);
//            Ptr8 += 2;
//            TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)
//            
//        }
//    }while(++i < 8);
	
	// Load RS485 sensors and metrics
	if(MaxRS485Metrics){
        i = 0;
        do{
            j = i * 2;
            T16 = Read_Ext_EEPW(j + 0x690);
            //if((T16 >= 1) && (T16 < 19)){                                           // Metric ID 1 - 18 
            j = i * 4;
            T32 = Read_Ext_EEPDW(j + 0x4e0);
            Serialize32BitMSB(Ptr8, T32);
            Ptr8 += 4;
            Serialize16BitMSB(Ptr8, T16);
            Ptr8 += 2;
            // Load Metric
            TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)            
            //}
        }while(++i < MaxRS485Metrics);                                                          // 100 words max
    }
    TotalBytes += 2;                                                            //Including CRC
    BufPtr++;                                                                  //To Set the Exact position to the Second Byte
	*BufPtr++ =  *((BYTE *)&TotalBytes+1);
	*BufPtr++ =  *((BYTE *)&TotalBytes);
	CRC = CalcCRC(Ptr8, (TotalBytes+1));                                        // Exclude CRC (3 bytes in top and exclude the crc in totalbytes(3-2))
    Serialize16BitMSB(Ptr8, CRC);                                               // Load CRC
    
    return (TotalBytes + 3);
}
/* End Function LoadPeriodicHeader() */

/* Function LoadPerData() - Load the Periodic */
UINT16 LoadPerData(BYTE *BuffPtr , BYTE *TempCopyBuff, BYTE NoOfRec){
    BYTE *Ptr8;
    UINT16 CRC, TotalBytes = 0, RecSize;
    UINT16_VAL T16;
    
    Ptr8 = BuffPtr;
    *Ptr8++ = 0x81;                                                             //Periodic Record
	Ptr8 += 2;                                                                  // Save Space for LLLL
    Serialize32BitMSB(Ptr8, RecordSequenceNumber);                              // Sequence No
    Ptr8 += 4;
    Serialize32BitMSB(Ptr8, UnitID);                                            // UnitID No
	Ptr8 += 4;
    TotalBytes += 8;
    RecSize = PerRecStruct.RecSize - 6;                                         // Exclude CRC
    while((NoOfRec--)){
        Ptr8[3] = *TempCopyBuff++;
        Ptr8[2] = *TempCopyBuff++;
        Ptr8[1] = *TempCopyBuff++;
        Ptr8[0] = *TempCopyBuff++;
        Ptr8   += 4;
        while(RecSize--)
        {
            *Ptr8++ = *TempCopyBuff++;
        }
        RecSize = PerRecStruct.RecSize - 6;                                         // Exclude CRC
        TotalBytes += (PerRecStruct.RecSize - 2);
        TempCopyBuff++;
        TempCopyBuff++;
    }
    TotalBytes += 2;                                                            //Including CRC
    BuffPtr++;                                                                  //To Set the Exact position to the Second Byte
	T16.Val = TotalBytes;
    *BuffPtr++ = T16.byte.HB;
	*BuffPtr++ =  T16.byte.LB;
	CRC = CalcCRC(Ptr8, (TotalBytes+1));                                        // Exclude CRC 
    Serialize16BitMSB(Ptr8, CRC);                                               // Load CRC
    
    return (TotalBytes + 3);
}
/* End Function LoadPerData()*/

/* Function LoadPerData() - Load the Periodic */
BYTE LoadDayData(BYTE *BuffPtr , BYTE *TempCopyBuff, BYTE NoOfRec){
    BYTE *Ptr8;
    UINT16 CRC, TotalBytes = 0, RecSize;
    
    Ptr8 = BuffPtr;
    *Ptr8++ = 0x82;                                                             //Periodic Record
	Ptr8 += 2;                                                                  // Save Space for LLLL
    Serialize32BitMSB(Ptr8, RecordSequenceNumber);                              // Sequence No
    Ptr8 += 4;
    Serialize32BitMSB(Ptr8, UnitID);                                            // UnitID No
	Ptr8 += 4;
    TotalBytes += 8;
    RecSize = PerRecStruct.RecSize - 6;                                         // Exclude CRC
    while((NoOfRec--)){
        Ptr8[3] = *TempCopyBuff++;
        Ptr8[2] = *TempCopyBuff++;
        Ptr8[1] = *TempCopyBuff++;
        Ptr8[0] = *TempCopyBuff++;
        Ptr8   += 4;
        while(RecSize--)
        {
            *Ptr8++ = *TempCopyBuff++;
        }
        RecSize = PerRecStruct.RecSize - 6;                                         // Exclude CRC
        TotalBytes += (PerRecStruct.RecSize - 2);
    }
    TotalBytes += 2;                                                            //Including CRC
    BuffPtr++;                                                                  //To Set the Exact position to the Second Byte
	*BuffPtr++ =  *((BYTE *)&TotalBytes+1);
	*BuffPtr++ =  *((BYTE *)&TotalBytes);
	CRC = CalcCRC(Ptr8, (TotalBytes+1));                                        // Exclude CRC 
    Serialize16BitMSB(Ptr8, CRC);                                               // Load CRC
    
    return (TotalBytes + 3);
}
/* End Function LoadPerData()*/

void Load_MQTTParam()
{
    MqttStackcredentials.RcvCount 			= &GPRS_Credentials.RcvCount;       // UART Data receive count 
	MqttStackcredentials.Rxbuf 				= GPRS_Credentials.RcvDataBuffer;	// Receive buffer
	MqttStackcredentials.TransmitTimeOut 	= 30000;                            // In Milliseconds
	MqttStackcredentials.FuncCallTim		= 500;                             // In Milliseconds	
	MqttStackcredentials.LRxbufferlen		= sizeof(GPRS_Credentials.RcvDataBuffer);		
	MqttStackcredentials.LMaxTxbuflen		= sizeof(GsmTxBuff);
    MqttStackcredentials.RxPayloadbuffer    = MqttRcvBuff;                      // Mqtt Subscribe buffer (Safe buffer) need to add
    MqttStackcredentials.HEAD               = &HEADcnt;
    MqttStackcredentials.WaitForGsmRecTimeout = &WaitForGsmRecTimeout;
    Init_MQTT_Stack((Send_UART_Text)SendText_UART1_24Series,(Send_UART_Data)SendData_UART1_24Series,&MqttStackcredentials);
}

/* Function CreateAlarmMessage() - Creates the message to send in case of an alarm ON / OFF */
BYTE CreateAlarmMessage(AlarmCredit AlmCdts)
{	
    BYTE NoOfBytes, *TempBuf, ReturnVal = 0;
    UINT16 CRC, T16;
    
    NoOfBytes = 0;    
    TempBuf = AlmCdts.LogBuf;
	*AlmCdts.LogBuf++ = 18;                     								// Message identifier
    Serialize32BitMSB(AlmCdts.LogBuf, UnitID);                                  // Unit ID 32 bit
	AlmCdts.LogBuf += 4;
    Serialize16BitMSB(AlmCdts.LogBuf, AlmCdts.SequenceID);
    AlmCdts.LogBuf += 2;
    Serialize32BitMSB(AlmCdts.LogBuf, AlmCdts.DateTime32);  // Date/Time 32 bit
    AlmCdts.LogBuf  += 4;
    *AlmCdts.LogBuf++   = 1;
    if(!AlmCdts.Alarms_Errors){
        *AlmCdts.LogBuf++   = 1;
        T16 = AlmCdts.ERROR + 50000;
        Serialize16BitMSB(AlmCdts.LogBuf,T16);
    }
    else{
        if(AlmCdts.Nature){
            *AlmCdts.LogBuf++   = 1;
            Serialize16BitMSB(AlmCdts.LogBuf,AlmCdts.ALARM);
                                                                                                                                                                                                                                                                    
        }
        else{
            *AlmCdts.LogBuf++   = 0;
            Serialize16BitMSB(AlmCdts.LogBuf,AlmCdts.ALARM);
        }  
    }
    AlmCdts.LogBuf += 2;
    NoOfBytes += 15;
    if(AlmCdts.PeriodicSnapSHT){
            // Snapshot of variables now
        ReturnVal = CreateCriticalParamSnap(AlmCdts.LogBuf, AlmCdts.MetricNumber);                               // Create snapshot from this point
        AlmCdts.LogBuf += ReturnVal;
        NoOfBytes += ReturnVal;
        Serialize32BitFloatMSB(AlmCdts.LogBuf,(BYTE *)&AlmCdts.Val); AlmCdts.LogBuf += 4;
        NoOfBytes += 4;
    }
    CRC = CalcCRC(TempBuf, NoOfBytes);
    Serialize16BitMSB(AlmCdts.LogBuf, CRC);                                             // Load CRC  
    
	// LogBuf has the total message to be sent - Send this to server using MQTT
    return (NoOfBytes+2);
}
/* End Function CreateAlarmMessage() */

/* Function CreateHealthReport() - Creates a health report to send to the server */
BYTE CreateHealthReport(BYTE *LogBuf)
{ 
    BYTE *TempPtr, *Ptr;
    UINT16 CRC;
    UINT16_VAL T16Val;
    float F32;    
    
    TempPtr = LogBuf;
	*LogBuf++ = 0x11;                                                         	// Message identifier
    Serialize32BitMSB(LogBuf, UnitID);                                          // Unit ID 32 bit
	LogBuf += 4;
    Serialize32BitMSB(LogBuf, MakeDate32(&DateTime));                           // Date/Time 32 bit
    LogBuf += 4;     
    *LogBuf++ = 0;                                                              //Metric id for CSQ
    *LogBuf++ = 0x11;                                                           
    *LogBuf++ = 0;
    *LogBuf++ = ModemIntVar.CSQ;
    *LogBuf++ = 0;                                                              //Metric id for GSM Connect Time
    *LogBuf++ = 0x12;                                                           
    T16Val.Val = GSMConnTime / 2;
    *LogBuf++ = T16Val.byte.HB;
    *LogBuf++ = T16Val.byte.LB;
    *LogBuf++ = 0;                                                              //Metric id for GPRS Connect Time
    *LogBuf++ = 0x13;                                                           
    T16Val.Val = GPRSConnTime / 2;
    *LogBuf++ = T16Val.byte.HB;
    *LogBuf++ = T16Val.byte.LB;
    *LogBuf++ = 0;                                                              //Metric id for Data Transmit Time
    *LogBuf++ = 0x14;                                                           
    T16Val.Val = ComTime / 2;
    *LogBuf++ = T16Val.byte.HB;
    *LogBuf++ = T16Val.byte.LB;
    
    *LogBuf++ = 0;                                                              //Metric id for Data Transmit Time
    *LogBuf++ = 0x0e;
    #if(C_ApplicationID == 1)
    F32 = BatteryVoltage;
    #else
    F32 = (float)0;
    #endif
    Ptr = (BYTE *)&F32;
    *LogBuf++ = Ptr[3];
    *LogBuf++ = Ptr[2];
    *LogBuf++ = Ptr[1];
    *LogBuf++ = Ptr[0];
    
    
    *LogBuf++ = 0;                                                              //Metric id for Data Transmit Time
    *LogBuf++ = 0x0f;
    #if(C_ApplicationID == 1)
    F32 = ACVoltage;
    #else
    F32 = (float)0;
    #endif
    Ptr = (BYTE *)&F32;
    *LogBuf++ = Ptr[3];
    *LogBuf++ = Ptr[2];
    *LogBuf++ = Ptr[1];
    *LogBuf++ = Ptr[0];
    
    CRC = CalcCRC(TempPtr, 37);
    Serialize16BitMSB(LogBuf, CRC);                                             // Load CRC
    return (39);
}
/* End Function CreateHealthReport() */

/* Function CreateOutputMessage() - Creates the output message to send to the server using GSV protocol */
BYTE CreateOutputMessage(OutPutCredits OUTPutsCrdts)
{
    BYTE NoOfBytes, *TempBuff, ReturnVal = 0;
    UINT16 CRC;
    
    TempBuff = OUTPutsCrdts.LogBuf;
    NoOfBytes = 0;
    
	*OUTPutsCrdts.LogBuf++ = 16;                                                // Message identifier
    Serialize32BitMSB(OUTPutsCrdts.LogBuf, UnitID);                             // Unit ID 32 bit
	OUTPutsCrdts.LogBuf += 4;
    Serialize16BitMSB(OUTPutsCrdts.LogBuf, OUTPutsCrdts.SequenceID);
    //*OUTPutsCrdts.LogBuf++ = 0;                                               // Seq#: 0000 - Originated from device
    //*OUTPutsCrdts.LogBuf++ = 0;
    OUTPutsCrdts.LogBuf += 2;
    Serialize32BitMSB((BYTE *)OUTPutsCrdts.LogBuf, OUTPutsCrdts.DateTime32);            // Date/Time 32 bit
    OUTPutsCrdts.LogBuf += 4;     
	if(OUTPutsCrdts.Status == 1){
		*OUTPutsCrdts.LogBuf++ = 1;                   					// Send ON Status
		*OUTPutsCrdts.LogBuf++ = 1;                                             // ON Status
	}
	else{
        *OUTPutsCrdts.LogBuf++ = 1;                   					// Send ON Status
		*OUTPutsCrdts.LogBuf++ = 0;
	}
    
    *OUTPutsCrdts.LogBuf++ = (OUTPutsCrdts.OutPutNumber + 1);
    
    NoOfBytes += 14; 
	
    if(OUTPutsCrdts.PeriodicSnapSHT){
        // Snapshot of variables now
        ReturnVal = CreateCriticalParamSnap(OUTPutsCrdts.LogBuf, OUTPutsCrdts.OutPutNumber);                   // Create snapshot from this point
        OUTPutsCrdts.LogBuf += ReturnVal;
        NoOfBytes += ReturnVal;
    //    Analog[0] = 12.3;                                                           // test
        Serialize32BitFloatMSB(OUTPutsCrdts.LogBuf,(BYTE *)&OUTPutsCrdts.Val); OUTPutsCrdts.LogBuf += 4;
        NoOfBytes += 4;
    }
    CRC = CalcCRC(TempBuff, NoOfBytes);
    Serialize16BitMSB(OUTPutsCrdts.LogBuf, CRC);                                             // Load CRC  
	// LogBuf has the total message to be sent - Send this to server using MQTT
    return(NoOfBytes+2);
}
/* End Function CreateOutputMessage() */

BYTE CreateCriticalParamSnap(BYTE *LogTempBuff, BYTE MetricNumber){
    BYTE NoofBytes = 0;
    UINT16 T16;
    UINT32 T32;
    
    T32 = Read_Ext_EEPDW(0x4a0 + (MetricNumber * 4));                                                //Load Sensor ID
    Serialize32BitMSB(LogTempBuff, T32);
    LogTempBuff += 4;
    T16 = Read_Ext_EEPW(0x670 + (MetricNumber * 2));                                                 //Load Metric ID
    Serialize16BitMSB(LogTempBuff, T16);
    LogTempBuff += 2; NoofBytes = 6;
    
    return NoofBytes;
}

/* Function UpdateAnalog() - Updates all analog values */
void UpdateAnalog(void)
{	unsigned char i;
    UINT16 T16;
    UINT32 T32;
	i    = ADCChannel[ADCCounter];
    T16  = ADC(i);                                        		// Read all channels
    T32  = PREVADCVal[ADCCounter];
	T32  = (T32 * (UINT32)7) + (UINT32)T16;
    T32 /= 8; 
    ADCVal[ADCCounter]     = (UINT16)T32;
    PREVADCVal[ADCCounter] = (UINT16)T32;
	if(++ADCCounter > 7)ADCCounter = 0;
}
/* End Function UpdateAnalog() */

void LoadParamTitle(void)
{ 
    BYTE  TitleBuf[10], *TitlePtr, i, j;
    UINT32 StartAddr, Value = 0;
    
    
    StartAddr = 0x100;
    i = 0;
    do{
        Value = (8 *(UINT16)i) + (StartAddr);
        TitlePtr = TitleBuf; 
        *TitlePtr++ = 'A';
        *TitlePtr++ = 'n';
        *TitlePtr++ = '#';
        *TitlePtr++ = i + 0x31;                                                 // To display the number
        *TitlePtr++ = 'b';
        *TitlePtr++ = 'a';
        *TitlePtr++ = 'r';
        *TitlePtr++ = 0;
        
        j = 0;
        do{
            Write_Ext_EEPB(Value++,TitleBuf[j]);
        }while(++j < 9);
    }while(++i < 8);
    
    StartAddr = 0x140;
    i = 0;
    do{
        Value = (8 *(UINT16)i) + (StartAddr);
        TitlePtr = TitleBuf; 
        *TitlePtr++ = 'R';
        *TitlePtr++ = 'F';
        *TitlePtr++ = '#';
        *TitlePtr++ = i + 0x31; 
        *TitlePtr++ = 'm';
        *TitlePtr++ = '3';
        *TitlePtr++ = 'H';
        *TitlePtr++ = 0;
        
        j = 0;
        do{
            Write_Ext_EEPB(Value++,TitleBuf[j]);
        }while(++j < 8);
    }while(++i < 8);    
    
    StartAddr = 0x180;
    i = 0;
    do{
        Value = (8 *(UINT16)i) + (StartAddr);
        TitlePtr = TitleBuf; 
        *TitlePtr++ = 'R';
        *TitlePtr++ = 'S';
        *TitlePtr++ = '#';
        *TitlePtr++ = i + 0x31; 
        *TitlePtr++ = ' ';
        *TitlePtr++ = ' ';
        *TitlePtr++ = ' ';
        *TitlePtr++ = 0;
        
        j = 0;
        do{
            Write_Ext_EEPB(Value++,TitleBuf[j]);
        }while(++j < 8);
    }while(++i < 8);    
    
}

/* Function DispDateTime() - Displays Time on selected line */
void DispDateTime(unsigned char Line, DateTimeStruct *Dt)
{	unsigned char *Ptr8, i;
	if(Line)i = 0xc0;
	else i = 0x80;
	PrtCmd(i);
	Ptr8 = &Dt->Hours;															// To point to Hours
	i = 2;
	do{                                                                         // Display Hours and minutes
		if(i==2){
			if(*Ptr8 > 12)Bin2BCD(*Ptr8-12);
			else Bin2BCD(*Ptr8);
		}
		else Bin2BCD(*Ptr8);
		DspVal(16,1);
		if(i != 1)PrtChr(':');
		Ptr8--;
	}while(--i);
	if(Dt->Hours > 11)PrtChr('P');
	else PrtChr('A');
	PrtChr('M');
	PrtChr(' ');
	Ptr8 = &Dt->Date;                                                            // To Point to Date
	i = 3;
	do{                                                                         // Display Date/Month/Year
		Bin2BCD(*Ptr8);
		DspVal(16,1);
		if(i != 1) PrtChr('/');
		Ptr8++;
	}while(--i);
	PrtChr(' ');
}
/* End Function DispDateTime() */

/* Function ReplyToWrite() - Writes the device parameters sent from server to Flash/EEPROM */
UINT16 ReplyToWrite(BYTE *RawPtrBuf, BYTE *PayloadPtr, UINT16 TotalPayLen)
{
	BYTE T8, *StartBufPtr;
    UINT16 ParamID, i, y, NoofBytes = 0;
    UINT16_VAL ST16;
    UINT32_VAL ST32;
    AppDataStruct DataAddrStruct;
	
    StartBufPtr = PayloadPtr;
    *PayloadPtr++ = 0xa0;                                                       // read reply header
    *PayloadPtr++ = *((BYTE *)&UnitID+3);                                       // unit id
    *PayloadPtr++ = *((BYTE *)&UnitID+2);
    *PayloadPtr++ = *((BYTE *)&UnitID+1);
    *PayloadPtr++ = *((BYTE *)&UnitID);
    *PayloadPtr++ = *((BYTE *)&Read_SeqNo+1);                                   // Seq.no
    *PayloadPtr++ = *((BYTE *)&Read_SeqNo);
    
//    TotalPayLen -= 9;                                                           // Exclude the upper 7 bytes and 2 CRC    
    NoofBytes = 7;
	i = 0;
    y = 7;
	do{
        // Parameter Start ID
        ST16.byte.HB =  RawPtrBuf[y++];                                         // Retrieve the Param to Write
        ST16.byte.LB =  RawPtrBuf[y++];
        ParamID = ST16.Val;
		DataAddrStruct = GetAddressDataType(ParamID - 1);                           // Returns data type and Address of selected param ID
        y++;                                                                 // DataType (2 BYTES)
		if((DataAddrStruct.DataType == C_UINT16) || (DataAddrStruct.DataType == C_SINT16)){                                // Write and Read 16 bit
            ST16.byte.HB = RawPtrBuf[y++];                                      // write value
            ST16.byte.LB = RawPtrBuf[y++];
            ST16.byte.HB = RawPtrBuf[y++];                                      // write value
            ST16.byte.LB = RawPtrBuf[y++];
            Write_Ext_EEPW(DataAddrStruct.Address,ST16.Val);
            *PayloadPtr++ = *((BYTE *)&ParamID+1);
            *PayloadPtr++ = *((BYTE *)&ParamID);
			*PayloadPtr++ = 2;//DataAddrStruct.DataType;
            *PayloadPtr++ = 0;
            *PayloadPtr++ = 0;
            *PayloadPtr++ = ST16.byte.HB;
            *PayloadPtr++ = ST16.byte.LB;
            NoofBytes += 7;            
		}
		else if((DataAddrStruct.DataType == C_UINT32) || (DataAddrStruct.DataType == C_SINT32)){                           // Write and Read 32 bit
            ST32.byte.MB = RawPtrBuf[y++];                                      // write value
            ST32.byte.UB = RawPtrBuf[y++];
            ST32.byte.HB = RawPtrBuf[y++];
            ST32.byte.LB = RawPtrBuf[y++];
            Write_Ext_EEPDW(DataAddrStruct.Address,ST32.Val);
            *PayloadPtr++ = *((BYTE *)&ParamID+1);
            *PayloadPtr++ = *((BYTE *)&ParamID);
			*PayloadPtr++ = DataAddrStruct.DataType;
            *PayloadPtr++ = ST32.byte.MB;
            *PayloadPtr++ = ST32.byte.UB;
            *PayloadPtr++ = ST32.byte.HB;
            *PayloadPtr++ = ST32.byte.LB;
            NoofBytes += 7;
		}        
		else if(DataAddrStruct.DataType == C_String){                           // Read String variable
            *PayloadPtr++ = *((BYTE *)&ParamID+1);
            *PayloadPtr++ = *((BYTE *)&ParamID);
			*PayloadPtr++ = DataAddrStruct.DataType;
            NoofBytes += 3;
            do{
                T8 = RawPtrBuf[y++];
                Write_Ext_EEPB(DataAddrStruct.Address++,T8);
                *PayloadPtr++ = T8;
                NoofBytes++;
            }while(T8);
		}  
	}while(NoofBytes < (TotalPayLen - 2));
    ReadConstants();
	ST16.Val = CalcCRC(StartBufPtr, NoofBytes);
	*PayloadPtr++ = ST16.byte.HB;
	*PayloadPtr++ = ST16.byte.LB;
    
    return (NoofBytes+2);
	
}
/* End Function ReplyToWrite() */

/* Function ReplyToRead() - Forms a reply to read function in GSV protocol */ 
UINT16 ReplyToRead(BYTE *RawPtrBuf, BYTE *PayloadPtr)
{	
	BYTE T8 = 0, *StartBufPtr;
    UINT16 ParamID, NoOfParams, i, j, T16 = 0, NoofBytes = 0;
    UINT16_VAL ST16;
    UINT32 T32 = 0;
    AppDataStruct DataAddrStruct;
    
    StartBufPtr = PayloadPtr;
    *PayloadPtr++ = 0xa0;                                                       // read reply header
    *PayloadPtr++ = *((BYTE *)&UnitID+3);                                       // unit id
    *PayloadPtr++ = *((BYTE *)&UnitID+2);
    *PayloadPtr++ = *((BYTE *)&UnitID+1);
    *PayloadPtr++ = *((BYTE *)&UnitID);
    *PayloadPtr++ = *((BYTE *)&Read_SeqNo+1);                                   // Seq.no
    *PayloadPtr++ = *((BYTE *)&Read_SeqNo);
	// Parameter Start ID
    ST16.byte.HB =  RawPtrBuf[7];                                               // Retrieve the StartParam to read
    ST16.byte.LB =  RawPtrBuf[8];
    ParamID = ST16.Val;
    
    ST16.byte.HB =  RawPtrBuf[9];                                               // total number of param to read
    ST16.byte.LB =  RawPtrBuf[10];
    NoOfParams = ST16.Val;                                                      
    
    NoofBytes = 7;
	i = 0;
	do{
		DataAddrStruct = GetAddressDataType(ParamID - 1);                           // Returns data type and Address of selected param ID
		if((DataAddrStruct.DataType == C_UINT16) || (DataAddrStruct.DataType == C_SINT16)){                                // Read 16 bit
			T16 = Read_Ext_EEPW(DataAddrStruct.Address);
            *PayloadPtr++ = *((BYTE *)&ParamID+1);
            *PayloadPtr++ = *((BYTE *)&ParamID);
            *PayloadPtr++ = DataAddrStruct.DataType;
            *PayloadPtr++ = *((BYTE *)&T16+1);
            *PayloadPtr++ = *((BYTE *)&T16);
            NoofBytes += 5;
		}
		else if((DataAddrStruct.DataType == C_UINT32)||(DataAddrStruct.DataType == C_SINT32)){                           // Read 32 bit
			T32 = Read_Ext_EEPDW(DataAddrStruct.Address);
            *PayloadPtr++ = *((BYTE *)&ParamID+1);
            *PayloadPtr++ = *((BYTE *)&ParamID);
			*PayloadPtr++ = DataAddrStruct.DataType;
            *PayloadPtr++ = *((BYTE *)&T32+3);
            *PayloadPtr++ = *((BYTE *)&T32+2);
            *PayloadPtr++ = *((BYTE *)&T32+1);
            *PayloadPtr++ = *((BYTE *)&T32);
            NoofBytes += 7;
		}        
		else if(DataAddrStruct.DataType == C_String){                           // Read String variable
            *PayloadPtr++ = *((BYTE *)&ParamID+1);
            *PayloadPtr++ = *((BYTE *)&ParamID);
			*PayloadPtr++ = DataAddrStruct.DataType;
            NoofBytes += 3;
            j = 0;
            do{
                T8 = Read_Ext_EEPB(DataAddrStruct.Address++);
                if(((T8 != 0)&&(T8 > 0x20)&&(T8 < 0x7f))){                    // next value should not be a space(0x20) or null
                    *PayloadPtr++ = *((BYTE *)&T8);
                    NoofBytes++;
                }
                else { break;}
            }while(++j < DataAddrStruct.StringLen);  
			*PayloadPtr++ = 0;                                                  // String end with '0' 
            NoofBytes++;
		}        
		ParamID++;
	}while(++i < NoOfParams);
	ST16.Val = CalcCRC(StartBufPtr, NoofBytes);
	*PayloadPtr++ = ST16.byte.HB;
	*PayloadPtr++ = ST16.byte.LB;
    
    return (NoofBytes+2);
}
/* End Function ReplyToRead() */

/* Function AnalyseTheData() - Analyse the data From the server */
UINT16 AnalyseTheData(MQTT_RETURNABLES *Returnables)
{
    BYTE *RawPayloadBuffer;
    UINT16 T16, PayloadLen;
    UINT16_VAL ST16;
    UINT32_VAL ST32;
    
    PayloadLen = 0;
	
    RawPayloadBuffer = Returnables->RxPayloadbuffer;
    ST32.byte.MB     = RawPayloadBuffer[1];                                     // Check UnitID
    ST32.byte.UB     = RawPayloadBuffer[2];
    ST32.byte.HB     = RawPayloadBuffer[3];
    ST32.byte.LB     = RawPayloadBuffer[4];
    if(ST32.Val == UnitID){
        ST16.byte.HB     = RawPayloadBuffer[Returnables->PayloadLen - 2];       // Check CRC
        ST16.byte.LB     = RawPayloadBuffer[Returnables->PayloadLen - 1];
        T16              = CalcCRC(RawPayloadBuffer,(Returnables->PayloadLen - 2));
        if(T16 == ST16.Val){ 
            ST16.byte.HB                  = RawPayloadBuffer[5];
            ST16.byte.LB                  = RawPayloadBuffer[6];
            Read_SeqNo                    = ST16.Val;
            #if(C_ApplicationID == 1)
            if(SystemMode == C_ManualMode){
                if(!Bit_test(Errors[3],5)){
                    Bit_Set(&Errors[3],5);
                }
                else{
                    Bit_Clear(&Errors[3],5);
                }
                ServerSeqNums[3][5] = Read_SeqNo;
            }
            else if(RawPayloadBuffer[0] == 0x20){                               // Read Function
            #else
            if(RawPayloadBuffer[0] == 0x20){                                    // Read Function
            #endif
	            PayloadLen = ReplyToRead(RawPayloadBuffer, &GsmTxBuff[100]);
            }
            else if(RawPayloadBuffer[0] == 0x21){                               // Write Function
	            PayloadLen = ReplyToWrite(RawPayloadBuffer, &GsmTxBuff[100], Returnables->PayloadLen);
            }
            else if(RawPayloadBuffer[0] == 0x30){                               // Command Function
               PayloadLen = PrepareResponseForCommand(RawPayloadBuffer);
            }
        } 
		else{                                                                   // CRC Fail
            //LogAsyncData(ServerAlarmSet,50021);                                // CRC Error
            ST16.byte.HB                  = RawPayloadBuffer[5];
            ST16.byte.LB                  = RawPayloadBuffer[6];
            Read_SeqNo                    = ST16.Val;
            if(!Bit_test(Errors[3],0)){
                Bit_Set(&Errors[3],0);
            }
            else{
                Bit_Clear(&Errors[3],0);
            }
            ServerSeqNums[3][0] = Read_SeqNo;
		}
        return PayloadLen;
    }
    else return 0;
}
/* End of the function AnalyseData() */

/* Function HardwarePulseAlignment() -  Align the Pulse according to the hardware */
BYTE HardwarePulseAlignment(UINT16 Val)
{
    if(Bit_test(Val, 15))Bit_Set((BYTE *)&Val,0);                                       // align the bit according to the bit position
    else if(Bit_test(Val, 14))Bit_Set((BYTE *)&Val,1);
    else if(Bit_test(Val, 13))Bit_Set((BYTE *)&Val,2);
    else if(Bit_test(Val, 12))Bit_Set((BYTE *)&Val,3);
    else if(Bit_test(Val, 8))Bit_Set((BYTE *)&Val,4);
    else if(Bit_test(Val, 9))Bit_Set((BYTE *)&Val,5);
    else if(Bit_test(Val, 10))Bit_Set((BYTE *)&Val,6);
    else if(Bit_test(Val, 11))Bit_Set((BYTE *)&Val,7);
    
    return Val;
}
/* End of the Function HardwarePulseAlignment() */

/* Function HardwareIPAlignment() -  Align the Inputs according to the hardware */
BYTE HardwareIPAlignment(BYTE Val)
{
    BYTE value;
    value = 0;
    if(Bit_test(Val, 7))Bit_Set(&value,0);                                       // align the bit according to the bit position
    if(Bit_test(Val, 6))Bit_Set(&value,1);
    if(Bit_test(Val, 5))Bit_Set(&value,2);
    if(Bit_test(Val, 4))Bit_Set(&value,3);
    if(Bit_test(Val, 0))Bit_Set(&value,4);
    if(Bit_test(Val, 1))Bit_Set(&value,5);
    if(Bit_test(Val, 2))Bit_Set(&value,6);
    if(Bit_test(Val, 3))Bit_Set(&value,7);
    
    return value;
}
/* End of the Function HardwareIPAlignment() */

/* Function GetAddress() -  Return the address and DataType of the Param Id*/
AppDataStruct GetAddressDataType(UINT16 ParamNo)
{
    AppDataStruct DataAddrStruct;
    
    if(ParamNo < 32){
        DataAddrStruct.Address = ParamNo * 2;
        DataAddrStruct.DataType = C_SINT16;
        DataAddrStruct.StringLen = 2;
    }
    else if(ParamNo < 128){
        ParamNo -= 32;
        DataAddrStruct.Address = 0x40 + (ParamNo * 2);
        DataAddrStruct.DataType = C_UINT16;
        DataAddrStruct.StringLen = 2;
    }
    else if (ParamNo < 360){
        ParamNo -= 128;
        DataAddrStruct.Address = 0x0100 +(ParamNo * 4);                           // unit and title
        DataAddrStruct.DataType = C_String;    
        DataAddrStruct.StringLen = 4;
    }
    else if(ParamNo < 476){
        ParamNo -= 360;
        DataAddrStruct.Address = 0x4a0 +(ParamNo *4);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT32;        
        DataAddrStruct.StringLen = 4;
    }   
    else if(ParamNo < 592){
        ParamNo -= 476;
        DataAddrStruct.Address = 0x670 +(ParamNo *2);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT16;
        DataAddrStruct.StringLen = 2;
    }
    else if(ParamNo < 612){
        ParamNo -= 592;
        DataAddrStruct.Address =  0x758 +(ParamNo *4);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT32;
        DataAddrStruct.StringLen = 4;
    }
    else if(ParamNo < 712){
        ParamNo -= 612;
        DataAddrStruct.Address = 0x7a8 +(ParamNo *2);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT16;
        DataAddrStruct.StringLen = 2;
    }
    else if(ParamNo < 720){
        ParamNo -= 712;
        DataAddrStruct.Address = 0x870 +(ParamNo *4);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT32;
        DataAddrStruct.StringLen = 4;
    }
    else if(ParamNo < 742){
        ParamNo -= 720;
        DataAddrStruct.Address = 0x890 +(ParamNo * 16);                           // unit and title
        DataAddrStruct.DataType = C_String;    
        DataAddrStruct.StringLen = 16;
    }
    else if(ParamNo < 746){
        ParamNo -= 742;
        DataAddrStruct.Address = 0x9f0 +(ParamNo *4);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT32;
        DataAddrStruct.StringLen = 4;
    }
    else if(ParamNo < 810){
        ParamNo -= 746;
        DataAddrStruct.Address = 0xa00 +(ParamNo * 16);                           // unit and title
        DataAddrStruct.DataType = C_String;    
        DataAddrStruct.StringLen = 16;
    }
    else if((ParamNo < 814)){
        ParamNo -= 810;
        DataAddrStruct.Address = 0xe00 +(ParamNo *4);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT32;
        DataAddrStruct.StringLen = 4;
    }
    //else{
     //   ParamNo = 0;
    //    DataAddrStruct.Address = 0x0Da4;                           // Sensor ID
    //    DataAddrStruct.DataType = C_UINT32;
    //}
//    else if((ParamNo > 471)&&(ParamNo < 588)){
//        ParamNo -= 476;
//        DataAddrStruct.Address = 0x668 +(ParamNo *2);                           // Metric ID
//        DataAddrStruct.DataType = C_UINT16;        
//    }
//    else if((ParamNo > 587) && (ParamNo < 609)){
//        ParamNo -= 588;
//        DataAddrStruct.Address = 0x750 +(ParamNo *4);                           // queries ID
//        DataAddrStruct.DataType = C_UINT32;        
//    }
//    else if(){
//        
//    }
//    else if((ParamNo > 608) && (ParamNo < 710)){
//        ParamNo -= 609;
//        DataAddrStruct.Address = 0x7a0 +(ParamNo * 2);
//        DataAddrStruct.DataType = C_UINT16;           
//    }
//    else if(ParamNo == 710){                                                    // UNIT ID
//        DataAddrStruct.Address = 0x800;                           
//        DataAddrStruct.DataType = C_UINT32;        
//    }
//    else if((ParamNo == 711) || (ParamNo == 712)){
//        ParamNo -= 711;
//        DataAddrStruct.Address = 0x804 +(ParamNo * 4);
//        DataAddrStruct.DataType = C_UINT32;
////        DataAddrStruct.StringLen = 12;
//    }
//    else if((ParamNo > 712)&&(ParamNo < 718)){
//        ParamNo -= 713;
//        DataAddrStruct.Address = 0x80c +(ParamNo * 2);
//        DataAddrStruct.DataType = C_UINT16;        
//    }
//    else if(((ParamNo > 717)&&(ParamNo < 740))||((ParamNo > 741)&&(ParamNo < 806))){
//        if(ParamNo < 740){
//            ParamNo -= 718;
//            DataAddrStruct.Address = 0x820 +(ParamNo * 16);
//        }
//        else {
//            ParamNo -= 742;
//            DataAddrStruct.Address = 0x9B0 + (ParamNo * 16);
//        }
//        DataAddrStruct.DataType = C_String;
//        DataAddrStruct.StringLen = 16;        
//    }
//    else if ((ParamNo == 740)||(ParamNo == 741)||(ParamNo == 806)){
//        if(ParamNo == 806){
//            DataAddrStruct.Address = 0xD00;
//        }
//        else{
//            ParamNo -= 740;
//            DataAddrStruct.Address = 0x990 +(ParamNo * 4);                           
//        }
//        DataAddrStruct.DataType = C_UINT32;        
//    }
//    else if((ParamNo > 808)&&(ParamNo < 817)){
//        DataAddrStruct.DataType = C_UINT32;                
//    }
    else{
        DataAddrStruct.DataType = C_UINT32;                                            //  for not asign value
    }
    return DataAddrStruct;  
}
/* End of the Function GetAddress()*/

/* Function DispAlarms() - Displays Alarms and messages in a scrolling fashion */
void DispAlarms(BYTE LineNo)
{	BYTE i, ErrCount, T8;
    UINT16 MsgAddr;
    
	ErrCount = CheckMessageCount();                                             // Get total # of messages to display
	if(!ErrCount)DMsg(LineNo, 0, 6);											// All Systems Normal
	else{                                                                       // Display One Alarm after the other
		FindNextAlarm();														// Start from the next alarm
        MsgAddr = 0xa00 +(CurAlarm * 16);                                       // 2 Byte unique alarm msg 
        i = 0;
        PrtCmd(LineAddr[LineNo]);
        do{
            T8 = Read_Ext_EEPB(MsgAddr++);
            PrtChr(T8);
        }while(++i < 16);	
	}
}
/* End Function DispAlarms() */

/* Function FindNextAlarm() - Finds the next Alarm from current Alarm */
void FindNextAlarm(void)
{	BYTE i, ByteID, BitID, ErrByte;
	i = CurAlarm;
	do{
		if(++i > 35)i = 0;														// 35 Bytes of alarms
		ByteID = i/8;															// Byte corresponding to alarm
		BitID = i%8;															// Bit Position in selected byte
		ErrByte = Alarms[ByteID] & 0xff;
		if(Bit_test(ErrByte, BitID))CurAlarm = i;
	}while(i != CurAlarm);
}
/* End Function FindNextAlarm */

/* Function CheckMessageCount() - Checks and displays messages count to be displayed */
BYTE CheckMessageCount(void)
{	BYTE ErrCount, i, j, ErrByte;
    ErrCount = 0;
	i = 0;																		// 5 Bytes to check
	do{
		ErrByte = Alarms[i] & 0xff;
    	j = 0;
	    do{
			if(Bit_test(ErrByte, j))ErrCount++;
	    }while(++j < 8);
	}while(++i < 6);
	return ErrCount;
}
/* End Function CheckMessageCount */

/* Function ShowIO() - shows Inputs and outputs */
void ShowIO(void)
{	BYTE i, cflag;

    PrtCmd(LineAddr[0] + 5);
    i = 0;
    do{
        cflag = 0;
        if(Bit_test(Inputs, i))cflag = 1;
        if(cflag)PrtChr('1');													// ON
		else PrtChr('O');														// OFF
    }while(++i < 8);
    PrtCmd(LineAddr[1] + 5);
    i = 0;
    do{
        cflag = 0;
        if(Bit_test(Outputs, (7-i)))cflag = 1;
        if(cflag)PrtChr('1');													// ON
		else PrtChr('O');														// OFF
    }while(++i < 8);
}
/* End Function ShowIO() */

///* Function PgmMode() - Programming Mode Functions */
//void PgmMode(void)
//{
//    BYTE i, MenuMin, T8[16], MaxVal, MinVal, BrightnessFlag,ClearPrevDisplay, ExitCounter,ExitFlag,Value, UpdateDisplay, Flag; 
//    UINT16  MenuMax, T16;
//    UINT32 T32;
//    AppDataStruct DataAddrStruct;
//    
//    DMsg(0,1,10);                                                               // Enter the Param Number (Dsp)
//    ClearLine(1);
//    PrtCmd(LineAddr[0]+10);
//    UpdateDisplay = 1;
//    MenuMax = 817;                                                             
//    ExitFlag = ExitCounter = ClearPrevDisplay = BrightnessFlag = Value = Flag = T16 = MenuMin = 0;
//    while(!ExitFlag){
//        if(KeyIn){
//            KeyIn = ExitCounter = 0;
//            if(KeyPressed == DKey){
//                ExitFlag = 1;
//            }
//            else if(KeyPressed == UpKey){
//                if(++Menu > MenuMax) Menu = MenuMin;
//                UpdateDisplay = 1;
//            }
//            else if(KeyPressed == DwnKey){
//                if(--Menu == 0xffff) Menu = MenuMax;
//                UpdateDisplay = 1;
//            }
//            else if(KeyPressed == ExtUpKey){
//                Menu += 5;
//                if(++Menu > MenuMax) Menu = MenuMin; 
//                UpdateDisplay = 1;
//            }
//            else if(KeyPressed == ExtDwnKey){
//                Menu -= 5;
//                if(--Menu == 0xffff) Menu = MenuMax;
//                UpdateDisplay = 1;
//            }
//            else if(KeyPressed == PKey){
//                DataAddrStruct = GetAddressDataType(Menu);
//                if(DataAddrStruct.DataType == C_String){
//                    MinVal = 0x20; MaxVal = 0x7E;
//                }
//                else{
//                    MinVal = 0x30; MaxVal = 0x39; 
//                }
//                if((Menu > 107)&&(Menu < 124)){
//                    CalibrateMenu(Menu);
//                    ClearPrevDisplay = 1;
//                }
//               else if((Menu == 711)||(Menu == 712)){
//                    ProgramIP(Menu);
//                    ClearPrevDisplay = 1;                                       // To clear and display the prev menu
//                }
//                else if(Menu == 807) {
//                    SetRTC();
//                    ClearPrevDisplay = 1;                                       // To clear and display the prev menu
//                }
//                else if(Menu == 809){ EraseRecord(); ClearPrevDisplay = 1; }
//                else {
//                    PgmCx(DataAddrStruct.DataType,Menu,MinVal,MaxVal);
//                }
//                ClearLine(1);
//                if(++Menu > MenuMax)Menu = MenuMax;
//                UpdateDisplay = 1;
//            }
//        }
//        if(UpdateDisplay){
//            UpdateDisplay = 0;
//            if(ClearPrevDisplay){
//                ClearPrevDisplay = 0;
//                DMsg(0,1,10);                                                   // Param Number (Dsp)
//                PrtCmd(LineAddr[0]+10);
//            }
//            ClearLine(1);
//            PrtCmd(LineAddr[0]+0x0f);
//            PrtChr(' ');
//            PrtCmd(LineAddr[0]+10);
//            Bin2BCD(Menu+1);
//            DspVal(0,3);
//            DataAddrStruct = GetAddressDataType(Menu);
//            T32 = 0;
//            if(DataAddrStruct.DataType == C_UINT16){
//                T32 = Read_Ext_EEPW(DataAddrStruct.Address);
//                Flag = 1;
//            }
//            else if(DataAddrStruct.DataType == C_UINT32){
//                T32 = Read_Ext_EEPDW(DataAddrStruct.Address);   
//                Flag = 1;
//            }
//            else if(DataAddrStruct.DataType == C_String){
//                if((Menu == 711) || (Menu == 712)){
//                    i = 0; Flag = 0; T16 = DataAddrStruct.Address; ClearLine(1);
//                    PrtCmd(LineAddr[1]);
//                    do{
//                        T8[i] = Read_Ext_EEPB(T16++);
//                        Bin2BCD(T8[i]);
//                        DspVal(0,2);
//                        PrtChr('.');                        
//                    }while(++i < 4);
//                }
//                else{
//                    i = 0; Flag = 0; T16 = DataAddrStruct.Address; ClearLine(1);
//                    do{
//                        T8[i] = Read_Ext_EEPB(T16++);
//                        PrtCmd(0xc0 + i);
//                        PrtChr(T8[i]); 
//                    }while(++i < DataAddrStruct.StringLen);
//                }
//            }
//            if(Flag == 1){                                                      // Only for the unsigned value 
//                Flag = 0;
//                Bin2BCD(T32);
//                i = 0;
//                do{
//                    T8[i] = BCDValue[i] ;
//                    PrtCmd(0xcf - i);
//                    PrtChr(T8[i]);                                              // to display the digit 
//                }while(++i < 10);
//            }
//        }
//      if(Refresh_1sFlag){
//         Refresh_1sFlag = 0;
//         if(++ExitCounter > 30)ExitFlag = 1;
//      } 
//    }
//}   
///* End of the function PgmMode() */     


//#if(C_ApplicationID == 1)
//UINT16 const ExtMenu[] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,48,49,50,51,52,53,54,55,56,57,58,60,61,62,63,64,65,66,67,68,69,70,71,74,75,77,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,
/* Function PgmMode() - Programming Mode Functions */
void PgmMode(void)
{
    BYTE i, MenuMin, T8[16], ClearPrevDisplay, ExitCounter, ExitFlag, Value, Flag, UpdateDisplay, dp = 0;
    #if(C_ApplicationID == 0)
    BYTE TempBuf[700]; 
    #endif
    UINT16  MenuMax, T16;
    INT16 ST16 = 0;
    UINT32 T32;
    AppDataStruct DataAddrStruct;
    
    DMsg(0,1,10);                                                               // Enter the Param Number (Dsp)
    ClearLine(1);
    PrtCmd(LineAddr[0]+10);
    UpdateDisplay = 1;
    MenuMax = 825;                                                             
    ExitFlag = ExitCounter = ClearPrevDisplay = Value = T16 = Flag = MenuMin = 0;
    while(!ExitFlag){
        if(KeyIn){
            KeyIn = 0; ExitCounter = 0;
            if(KeyPressed == DKey){
                ExitFlag = 1;
            }
            else if(KeyPressed == UpKey){
                if(++Menu > MenuMax) Menu = MenuMin;
                UpdateDisplay = 1;
            }
            else if(KeyPressed == DwnKey){
                if(--Menu == 0xffff) Menu = MenuMax;
                UpdateDisplay = 1;
            }
            else if(KeyPressed == ExtUpKey){
                Menu += 10;
                if(++Menu > MenuMax) Menu = MenuMin; 
                UpdateDisplay = 1;
            }
            else if(KeyPressed == ExtDwnKey){
                Menu -= 10;
                if(--Menu > MenuMax) Menu = MenuMax;
                UpdateDisplay = 1;
            }
            else if(KeyPressed == PKey){
                if((Menu > 111)&&(Menu < 128)){
                    CalibrateMenu(Menu);
                    ClearPrevDisplay = 1;
                }
               else if((Menu == 713)||(Menu == 714)){
                    GetIPAddress(Menu);
                    ClearPrevDisplay = 1;                                       // To clear and display the prev menu
                }
                else if(Menu == 814) {
                    SetRTC();
                    ClearPrevDisplay = 1;                                       // To clear and display the prev menu
                }
                else if(Menu == 815){ EraseRecord(); ClearPrevDisplay = 1; }
                else if(Menu == 824){  ModemDiag(); ClearPrevDisplay = SET; }
                else if(Menu == 825){
                    #if(C_ApplicationID == 0)
                    GetUSBData(TempBuf,GsmTxBuff);
                    #else
                    TestZigMode();
                    #endif
                }
                else {
                    DataAddrStruct = GetAddressDataType(Menu);
                    if(DataAddrStruct.DataType < 2){
                        GetUserNum16(Menu , dp);
                        ClearPrevDisplay = 1;
                    }
                    else if(DataAddrStruct.DataType < 4){
                        GetUserNum32(Menu , dp);
                        ClearPrevDisplay = 1;
                    }
                    else if(DataAddrStruct.DataType == C_String){
                        GetText(Menu);
                    }
                }                
                ClearLine(1);
                if(++Menu > MenuMax)Menu = MenuMax;
                UpdateDisplay = 1;
            }
        }
        if(UpdateDisplay){
            UpdateDisplay = 0;
            if(ClearPrevDisplay){
                ClearPrevDisplay = 0;
                DMsg(0,1,10);                                                   // Param Number (Dsp)
                PrtCmd(LineAddr[0]+10);
            }
            ClearLine(1);
            PrtCmd(LineAddr[0]+0x0E);
            PrtChr(' ');
            PrtCmd(LineAddr[0]+9);
            Sign = 0;
            Bin2BCD(Menu);
            DspVal(0,2);
            DataAddrStruct = GetAddressDataType(Menu);
            T32 = 0;
            if(DataAddrStruct.DataType == C_UINT16){
                T16 = Read_Ext_EEPW(DataAddrStruct.Address);
                Flag = 1;
                Sign = 0;
            }
            else if(DataAddrStruct.DataType == C_UINT32){
                T32 = Read_Ext_EEPDW(DataAddrStruct.Address);   
                Flag = 1;
                Sign = 0;
                if((Menu == 713) || (Menu == 714)){
                    i = 0; Flag = 0; 
                    T16 = DataAddrStruct.Address; 
                    ClearLine(1);
                    PrtCmd(LineAddr[1]);
                    do{
                        T8[i] = Read_Ext_EEPB(T16++);
                        Bin2BCD(T8[i]);
                        DspVal(0,2);
                        PrtChr('.');                       
                    }while(++i < 4);
                }                
            }
            else if(DataAddrStruct.DataType == C_SINT16){                                               // 0-unsigned, 1-signed
                ST16 = (INT16)Read_Ext_EEPW(DataAddrStruct.Address);
                if(ST16 < 0){
                    T16 = (UINT16)(0 - ST16);
                    Sign = 1;
                }
                else T16 = ST16;
                Flag = 1;
            }
            
            else if(DataAddrStruct.DataType == C_String){
                Sign = 0;
//                if((Menu == 713) || (Menu == 714)){
//                    i = 0; Flag = 0; 
//                    T16 = DataAddrStruct.Address; 
//                    ClearLine(1);
//                    PrtCmd(LineAddr[1]+0x0c);
//                    do{
//                        T8[i] = Read_Ext_EEPB(T16++);
//                        Bin2BCD(T8[i]);
//                        DspVal(0,2);
//                        PrtChr('.');
//                        PrtCmd(0xcc-((i+1)*4));                        
//                    }while(++i < 4);
//                }
//                else{
                    i = 0; Flag = 0; T16 = DataAddrStruct.Address; ClearLine(1);
                    do{
                        T8[i] = Read_Ext_EEPB(T16++);
                        PrtCmd(0xc0 + i);
                        if(T8[i] == 0)PrtChr(' ');
                        else PrtChr(T8[i]); 
                    }while(++i < DataAddrStruct.StringLen);
//                }
            }
            if(Flag == 1){                                                      // Only for the unsigned value 
                Flag = 0;
                dp = GetDPFrmParamID(Menu);
                if(DataAddrStruct.DataType < 2){
                    PrtCmd(LineAddr[1]+5);
                    if(DataAddrStruct.DataType == C_SINT16)SBin2BCD(ST16);
                    else Bin2BCD(T16);
                    DspVal(dp, 4);
                }
                else {
                    PrtCmd(LineAddr[1]+3);
                    Bin2BCD(T32);
                    DspVal(dp,9);
                }
            }
        }
      if(Refresh_1sFlag){
         Refresh_1sFlag = 0;
         if(++ExitCounter > 30)ExitFlag = 1;
      } 
    }
}   
/* End of the function PgmMode() */ 

BYTE const OPVal[9] = {0,1,2,4,8,16,32,64,128};
/*Function TestZigMode() - */
void TestZigMode(void)
{
    BYTE Eflag, Val, LEDflag, i, cflag;
    Eflag = SET;Val = CLEAR;LEDflag = CLEAR;
    ClearLine(0);
    ClearLine(1);
    DMsg(0,1,16);
    while(Eflag){
        if(KeyIn){
            KeyIn = 0;
            if(KeyPressed == DKey){
                Eflag = CLEAR;
            }
            else{
                if(++Val > 8)Val = CLEAR;
                Outputs = OPVal[Val];
            }
            SetOutputs();
        }
        if(Refresh_1sFlag){
            Refresh_1sFlag = CLEAR;
            if(LEDflag){
                LEDBuf[0] = LEDBuf[1] = 0XFF;
                LEDflag = 0;
            }
            else{
                LEDBuf[0] = LEDBuf[1] = 0X00;
                LEDflag = 1;
            }
            
            // Show io
             PrtCmd(LineAddr[1] + 5);
            i = 0;
            do{
                cflag = 0;
                if(Bit_test(Inputs, i))cflag = 1;
                if(cflag)PrtChr('1');													// ON
                else PrtChr('O');														// OFF
            }while(++i < 8);
//            PrtCmd(LineAddr[1]);
//            Bin2BCD(Inputs);
//            DspVal(0, 3);
        }
    }
    
    
}
/*END Function TestZigMode() */

BYTE GetDPFrmParamID(UINT16 Menu){
    BYTE dp;
    
//    if((Menu < 4)||(Menu == 80)||(Menu == 81)){
//        dp = DP[0];
//    }
//    else if(((Menu > 3)&&(Menu < 8))||(Menu == 82)||(Menu == 83)){
//        dp = DP[1];
//    }
//    else if(((Menu > 7)&&(Menu < 12))||(Menu == 84)||(Menu == 85)){
//        dp = DP[2];
//    }
//    else if(((Menu > 11)&&(Menu < 16))||(Menu == 86)||(Menu == 87)){
//        dp = DP[3];
//    }
//    else if(((Menu > 15)&&(Menu < 20))||(Menu == 88)||(Menu == 89)){
//        dp = DP[4];
//    }
//    else if(((Menu > 19)&&(Menu < 24))||(Menu == 90)||(Menu == 91)){
//        dp = DP[5];
//    }
//    else if(((Menu > 23)&&(Menu < 28))||(Menu == 92)||(Menu == 93)){
//        dp = DP[6];
//    }
//    else if(((Menu > 27)&&(Menu < 32))||(Menu == 94)||(Menu == 95)){
//        dp = DP[7];
//    }
//    else if((Menu == 48)||(Menu == 49)){
//        dp = DP[8];
//    }
//    else if((Menu == 50)||(Menu == 51)){
//        dp = DP[9];
//    }
//    else if((Menu == 52)||(Menu == 53)){
//        dp = DP[10];
//    }
//    else if((Menu == 54)||(Menu == 55)){
//        dp = DP[11];
//    }
//    else if((Menu == 56)||(Menu == 57)){
//        dp = DP[12];
//    }
//    else if((Menu == 58)||(Menu == 59)){
//        dp = DP[13];
//    }
//    else if((Menu == 60)||(Menu == 61)){
//        dp = DP[14];
//    }
//    else if((Menu == 62)||(Menu == 63)){
//        dp = DP[15];
//    }    
//    else{
//        dp = 0;
//    }
    dp = 0;
    return dp;
}
/*End Function GetDpFrmParam */

/* Function GetUserNum16() - Edit the 16bit signed/unsigned number */
void GetUserNum16(UINT16 ParamID, BYTE DP)
{
    bool Eflag, ExitCounter, DSign;
    unsigned char i, j, DspPos, CurVal[5], MaxVal;
    INT16 ST16;
    UINT16 T16 = 0, Tmp16;
    AppDataStruct ParamProperties;

	// Param.Address, DataType, MinVal, MaxVal
	// Display the current value    
    PrtCmd(0x8e);
    PrtChr('E');                                                                // To denote it is in editable mode
    ClearLine(1);
    ParamProperties = GetAddressDataType(ParamID);   
	DP = 0;
    DSign = 0;                                                                   // Positive
	if(ParamProperties.DataType){                                               // 0-unsigned, 1-signed
		ST16 = (INT16)Read_Ext_EEPW(ParamProperties.Address);
		if(ST16 < 0){
			T16 = (UINT16)(0 - ST16);
			DSign = 1;
		}
        else{
            T16 = (UINT16)(ST16);
        }
    }
	else T16 = Read_Ext_EEPW(ParamProperties.Address);
	Bin2BCD(T16);
	i = 0;
	do{
		CurVal[i] = BCDValue[i];
	}while(++i < 5);
	PrtCmd(0xc5);
	if(DSign)PrtChr('-');
	else PrtChr('+');
    Sign = 0;
	DspVal(16, 4);                                                              // Starting from C6
	if(ParamProperties.DataType){ 
        DspPos = 0xc5; j = 5;
    }
	else { DspPos = 0xc6; j = 4;}
	PrtCmd(DspPos);
    PrtCmd(0x0e);                                                               // Cursor ON   
    Eflag = 1;
    ExitCounter = 0;
	// Now manipulate one charcter after other
    while(Eflag){
//    Scan();
	if(KeyIn){
            KeyIn = 0;
            if(KeyPressed == UpKey){                                                // Increment Digit at selected location
                if(j == 5){                                                         // +- sign
                    if(DSign){
                        DSign = 0;
                        PrtChr('+');
                    }
                    else{
                        DSign = 1;
                        PrtChr('-');
                    }
                    PrtCmd(DspPos);
                }
                else{
                    if(ParamProperties.DataType && (j==4))MaxVal = 0x33;
                    else if((!ParamProperties.DataType) && (j==4))MaxVal = 0x36;
                    else MaxVal = 0x39;
                    CurVal[j] = SetDigitVal(1, MaxVal, 0x30, CurVal[j]);
                    PrtChr(CurVal[j]);
                    PrtCmd(DspPos);
                }
            }
            else if(KeyPressed == DwnKey){
                if(j == 5){
                    if(DSign){
                        DSign = 0;
                        PrtChr('+');
                    }
                    else{
                        DSign = 1;
                        PrtChr('-');
                    }
                    PrtCmd(DspPos);                    
                }
                else{
                    if(ParamProperties.DataType && (j==4))MaxVal = 0x33;
                    else if((!ParamProperties.DataType) && (j==4))MaxVal = 0x36;
                    else MaxVal = 0x39;
                    CurVal[j] = SetDigitVal(0 ,MaxVal, 0x30, CurVal[j]);
                    PrtChr(CurVal[j]);
                    PrtCmd(DspPos);
                }
            }
            else if(KeyPressed == PKey){                            				// Next Digit
                if(--j == 0xff){
                    if(!ParamProperties.DataType){
                        j = 4;
                    }
                    else{
                        j = 5;
                    }
                }
                
                //if(++DspPos == (0xcb))DspPos++;
                if(++DspPos == 0xcb)DspPos = 0xc5;
                if((!ParamProperties.DataType)&&(DspPos == 0xc5)){
                    DspPos = 0xc6;
                }
                PrtCmd(DspPos);
            }
            else if(KeyPressed == DKey){
                // Discard and exit
                Eflag = 0;
            }
            else if(KeyPressed == ExtPKey){
                Tmp16 = 1;
                i = T16 = 0;
                do{
                    T16 += ((UINT16)(CurVal[i] - 0x30) * Tmp16);
                    Tmp16 *= 10;
                }while(++i < 5);
                if(ParamID == 79){
                    Write_Ext_EEPW(0x9e,(T16*100));
                    OC1R = T16 * 100;
                }
                else{
                // Form 16 bit number
                    if(DSign)ST16 = 0 - (INT16)T16;
                    // Save Number & Exit
                    if(DSign){
                        Write_Ext_EEPW(ParamProperties.Address,(INT16)ST16);        
                    }
                    else Write_Ext_EEPW(ParamProperties.Address, T16);
                }
                Eflag = 0;
                DMsg(1,1,9);                                                    // Saving
                Delay_ms(300);
                KeyIn = 0;
            }
            Delay_ms(100);
        }
        if(Refresh_1sFlag){
            Refresh_1sFlag = 0;
            if(++ExitCounter > 30){
                 ExitCounter = 0;
                 Eflag = 0;
            }
        }    
    }
    PrtCmd(0x0c);                                                               // Cursor OFF	
}
/* End function GetUserNum16() */ 



/* Function SetDigitVal- To Increment or Decrement the Selected Digit within the User Limit */               
BYTE SetDigitVal(BYTE FunType, BYTE MaxVal, BYTE MinVal, BYTE CurVal)
{
    if(FunType == 1){                                                           // FunType 1: Increment  0: Decrement
        if(++CurVal > MaxVal) CurVal = MinVal;
    }
    else{
        if(--CurVal == 0xff) CurVal = MinVal;
        if(CurVal < MinVal) CurVal = MinVal;
    }
    return CurVal;
}   
/* End Function SetDigitVal() */

/* Function GetUserNum32() - Edit the 16bit signed/unsigned number */
void GetUserNum32(UINT16 ParamID, BYTE DP)
{
    bool Eflag, ExitCounter, DSign;
    unsigned char i, j, DspPos, CurVal[10], MaxVal;
    INT32 ST32;
    UINT32 T32 = 0, Tmp32;
    AppDataStruct ParamProperties;

	// Param.Address, DataType, MinVal, MaxVal
	// Display the current value    
    PrtCmd(0x8e);
    PrtChr('E');                                                                // To denote it is in editable mode
    ClearLine(1);
    ParamProperties = GetAddressDataType(ParamID);   
	DSign = 0;                                                                   // Positive
	DP = 0;
    if((Menu > 815)&&(Menu < 824)){
        T32 = 0;
    }
    else if(ParamProperties.DataType == 3){                                          // 2-unsigned, 3-signed
		ST32 = (INT16)Read_Ext_EEPDW(ParamProperties.Address);
		if(ST32 < 0){
			T32 = (UINT16)(0 - ST32);
			DSign = 1;
		}
        else T32 = (UINT16)(ST32);
    }
	else T32 = Read_Ext_EEPDW(ParamProperties.Address);
    
	Bin2BCD(T32);
	i = 0;
	do{
		CurVal[i] = BCDValue[i];
	}while(++i < 10);
	PrtCmd(0xc2);
	if(DSign)PrtChr('-');
	else PrtChr('+');
    Sign = 0;
	DspVal(16, 9);                                                              // Starting from C6
	if(ParamProperties.DataType == 3){                                          // signed value
        DspPos = 0xc2; j = 10;
    }
	else { DspPos = 0xc3; j = 9;}                                               // unsigned value
	PrtCmd(DspPos);
    PrtCmd(0x0e);                                                               // Cursor ON   
    Eflag = 1;
    ExitCounter = 0;
	// Now manipulate one charcter after other
    while(Eflag){
//    Scan();
	if(KeyIn){
            KeyIn = 0;
            if(KeyPressed == UpKey){                                                // Increment Digit at selected location
                if(j == 10){                                                         // +- sign
                    if(DSign){
                        DSign = 0;
                        PrtChr('+');
                    }
                    else{
                        DSign = 1;
                        PrtChr('-');
                    }
                    PrtCmd(DspPos);
                }
                else{
                    if((ParamProperties.DataType == 3)&& (j==9))MaxVal = 0x32;
                    else if((ParamProperties.DataType == 2) && (j==9))MaxVal = 0x34;
                    else MaxVal = 0x39;
                    CurVal[j] = SetDigitVal(1, MaxVal, 0x30, CurVal[j]);
                    PrtChr(CurVal[j]);
                    PrtCmd(DspPos);
                }
            }
            else if(KeyPressed == DwnKey){
                if(j == 10){
                    if(DSign){
                        DSign = 0;
                        PrtChr('+');
                    }
                    else{
                        DSign = 1;
                        PrtChr('-');
                    }
                    PrtCmd(DspPos);                    
                }
                else{
                    if((ParamProperties.DataType == 3)&& (j==9))MaxVal = 0x32;
                    else if((ParamProperties.DataType == 2) && (j==9))MaxVal = 0x34;
                    else MaxVal = 0x39;
                    CurVal[j] = SetDigitVal(0 ,MaxVal, 0x30, CurVal[j]);
                    PrtChr(CurVal[j]);
                    PrtCmd(DspPos);
                }
            }
            else if(KeyPressed == PKey){                            				// Next Digit
                if(--j == 0xff){
                    if(ParamProperties.DataType == 2){
                        //unsigned value
                        j = 9;
                    }
                    else{
                        //signed value
                        j = 10;
                    }
                }                
                //if(++DspPos == (0xcd-DP))DspPos++;
                //DspPos++;
                if(++DspPos == 0xcd)DspPos = 0xc2;
                if((ParamProperties.DataType == 2)&&(DspPos == 0xc2)){
                    DspPos = 0xc3;
                }
                PrtCmd(DspPos);
            }
            else if(KeyPressed == DKey){
                // Discard and exit
                Eflag = 0;
            }
            else if(KeyPressed == ExtPKey){
                Tmp32 = 1;
                i = T32 = 0;
                do{
                    T32 += ((UINT32)(CurVal[i] - 0x30) * Tmp32);
                    Tmp32 *= 10;
                }while(++i < 10);
                if((Menu > 815)&&(Menu < 824)){                               // Set Total Flow
                    //f  = T32;
                    //f /= (float)Pow10[DP];
                    if(Menu == 816){
                        TF[0] = T32;
                        TFDec[0] = 0;
                    }
                    else if(Menu == 817){
                        TF[1]  = T32;
                        TFDec[1] = 0;
                    }
                    else if(Menu == 818){
                        TF[2]  = T32;
                        TFDec[2] = 0;
                    }
                    else if(Menu == 819){
                        TF[3]  = T32;
                        TFDec[3] = 0;
                    }
                    else if(Menu == 820){
                        TF[4]  = T32;
                        TFDec[4] = 0;
                    }
                    else if(Menu == 821){
                        TF[5]  = T32;
                        TFDec[5] = 0;
                    }
                    else if(Menu == 822){
                        TF[6]  = T32;
                        TFDec[6] = 0;
                    }
                    else if(Menu == 823){
                        TF[7]  = T32;
                        TFDec[7] = 0;
                    }
                }
                else{
                    // Form 16 bit number
                    if(DSign)ST32 = 0 - (INT32)T32;
                    // Save Number & Exit
                    if(DSign){
                        Write_Ext_EEPDW(ParamProperties.Address,(INT32)ST32);        
                    }
                    else Write_Ext_EEPDW(ParamProperties.Address, T32);
                }
                Eflag = 0;
                DMsg(1,1,9);                                                    // Saving
                Delay_ms(300);
                KeyIn = 0;
            }
            Delay_ms(100);
        }
        if(Refresh_1sFlag){
            Refresh_1sFlag = 0;
            if(++ExitCounter > 30){
                 ExitCounter = 0;
                 Eflag = 0;
            }
        }    
    }
    PrtCmd(0x0c);                                                               // Cursor OFF	
}
/* End function GetUserNum32() */ 

/* Function GetText() - Programs the various settings and parameters in the system */
void GetText(UINT16 ParamID)
{
    bool cflag, ExitFlag ;
    BYTE i, T8[16], Index, ExitCounter, MinVal, MaxVal;
	UINT32 j;
    AppDataStruct DataAddrStruct;
	
    cflag = 1; MinVal = 0x20; MaxVal = 0x7e;
  	ExitFlag = 0; ExitCounter = 0; Index = 0;
    PrtCmd(0x8E);
    PrtChr('E');                                                                // To denote it is in editable mode
    PrtCmd(LineAddr[1]);
	PrtCmd(0x0e);                                                               // Cursor ON                                                              // Cursor ON
    DataAddrStruct = GetAddressDataType(ParamID);
    i = 0; j = DataAddrStruct.Address;
    do{
        T8[i] = Read_Ext_EEPB(j++);
        PrtCmd(0xc0 + i);
        if(T8[i] < MinVal)T8[i] = MinVal;
        PrtChr(T8[i]); 
    }while(++i < DataAddrStruct.StringLen);
    while(!ExitFlag){
//        Scan();
		ClrWdt();
		if(KeyIn){
			KeyIn = 0; ExitCounter = 0;
			if(KeyPressed == PKey){                                             // Move the position of the digit
                if(++Index > (DataAddrStruct.StringLen - 1))Index = 0;
                cflag = 1;
			}
            else if(KeyPressed == ExtPKey){                                     // Save and Exit
                i = 0;
                do{
                    if(T8[i] == MinVal)T8[i] = 0;
                    Write_Ext_EEPB(DataAddrStruct.Address++,T8[i]);
                }while(++i < DataAddrStruct.StringLen);
                ExitFlag = 1;
                PrtCmd(0x0c);                                                   // Cursor OFF
                ClearLine(1);
                DMsg(1,1,9);                                                    // Saving
                Delay_ms(500);
                KeyIn = 0;
            }
            else if(KeyPressed == UpKey){
                if(++T8[Index] > MaxVal) T8[Index] = MaxVal;
                if(T8[Index] < MinVal) T8[Index] = MinVal; 
                cflag = 1;
            }
            else if(KeyPressed == ExtUpKey){
                T8[Index] += 5;
                if(T8[Index] > MaxVal) T8[Index] = MaxVal;
                cflag = 1;
            }
            else if(KeyPressed == ExtDwnKey){
                T8[Index] -= 5;
                if(T8[Index] < MinVal)T8[Index]= MinVal;
                cflag = 1;                
            }
            else if(KeyPressed == DwnKey){
                if(--T8[Index] < MinVal) T8[Index]= MinVal;                      //if(--T8[Index] == 0xff) T8[Index]= MaxVal;
                if(T8[Index] > MaxVal)T8[Index] = MaxVal; 
                cflag = 1;
            }
			else if(KeyPressed == DKey){
				ExitFlag = 1;
                PrtCmd(0x0c);                                                   // Cursor OFF
			}
		}
		if(cflag){
			cflag = 0;
            PrtCmd(0xc0 + Index);                                               // Where to display
            PrtChr(T8[Index]);                                                   // Display Digit
            PrtCmd(0xc0 + Index);                                               // Where to display
		}
		if(Refresh_1sFlag){
			Refresh_1sFlag = 0;
			if(++ExitCounter > 30){
				ExitFlag = 0;
			}
		}
	} 
}
/* End Function Gettext() */

/* Function PgmCx() - Programs the various settings and parameters in the system */
void PgmCx(BYTE DataTyp, UINT16 ParamID, BYTE MinVal, BYTE MaxVal)
{
    bool Flag, cflag, ExitFlag ;
    BYTE i, T8[16], Index, ExitCounter;
	UINT32 j,T32, M32;
    AppDataStruct DataAddrStruct;
	

    cflag = 1;
  	ExitFlag = 0; ExitCounter = 0; Flag = 0; Index = 0;
    PrtCmd(0x8f);
    PrtChr('E');                                                                // To denote it is in editable mode
    PrtCmd(LineAddr[1]);
	PrtCmd(0x0e);                                                               // Cursor ON                                                              // Cursor ON
    DataAddrStruct = GetAddressDataType(ParamID);
    T32 = 0;
    if(DataAddrStruct.DataType == C_UINT16){
        T32 = Read_Ext_EEPW(DataAddrStruct.Address);
        Flag = 1;
    }
    else if(DataAddrStruct.DataType == C_UINT32) {
        T32 = Read_Ext_EEPDW(DataAddrStruct.Address);
        Flag = 1;        
    }
    else if(DataAddrStruct.DataType == C_String) {
        i = 0; j = DataAddrStruct.Address;
        do{
            T8[i] = Read_Ext_EEPB(j++);
            PrtCmd(0xc0 + i);
            PrtChr(T8[i]); 
        }while(++i < DataAddrStruct.StringLen);
    }    
    if(Flag == 1){                                                              // Only for the unsigned value 
        Bin2BCD(T32);
        i = 0;
        do{
            T8[i] = BCDValue[i] ;
            PrtCmd(0xcf - i);
            PrtChr(T8[i]);                                                      // to display the digit 
        }while(++i < 10);
    }
    while(!ExitFlag){
		ClrWdt();
		if(KeyIn){
			KeyIn = 0; ExitCounter = 0;
			if(KeyPressed == PKey){                                             // Move the position of the digit
                if(DataAddrStruct.DataType == C_String){
                    if(++Index > 15)Index = 0;
                }
                else {
                    if(++Index > 9)Index = 0;
                }
                cflag = 1;
			}
            else if(KeyPressed == ExtPKey){                                     // Save and Exit
                if(Flag == 1){                                                  // Only for the unsigned value
                    M32 = 1;
                    T32 = 0;
                    i=0;
                    do{
                        T32 += ((UINT32)(T8[i]-0x30) * M32);
                        M32 *= 10;
                    }while(++i < 10);
                    if(ParamID == 808){
                        Write_Ext_EEPW(0x9e,(T32*100));
                        OC1R = T32 * 100;
                    }
                    if((ParamID > 810)&&(ParamID < 819)){
                        if(ParamID == 811) TF[0] = T32;
                        if(ParamID == 812) TF[1] = T32;
                        if(ParamID == 813) TF[2] = T32;
                        if(ParamID == 814) TF[3] = T32;
                        if(ParamID == 815) TF[4] = T32;
                        if(ParamID == 816) TF[5] = T32;
                        if(ParamID == 817) TF[6] = T32;
                        if(ParamID == 818) TF[7] = T32;
                    }
                    else{
                        if(DataTyp == C_UINT16){
                            Write_Ext_EEPW(DataAddrStruct.Address,(UINT16)T32);
                        }
                        else if(DataAddrStruct.DataType == C_UINT32){
                            Write_Ext_EEPDW(DataAddrStruct.Address,T32);   
                        }
                    }
                }
                else{
                    i = 0;
                    do{
                        Write_Ext_EEPB(DataAddrStruct.Address++,T8[i]);
                    }while(++i < DataAddrStruct.StringLen);
                }
                ExitFlag = 1;
                PrtCmd(0x0c);                                                   // Cursor OFF
                ClearLine(1);
                DMsg(1,1,9);                                                    // Saving
                Delay_ms(500);
            }
            else if(KeyPressed == UpKey){
                if(++T8[Index] > MaxVal) T8[Index] = MinVal;
                if(T8[Index] < MinVal) T8[Index] = MinVal; 
                cflag = 1;
            }
            else if(KeyPressed == ExtUpKey){
                T8[Index] += 5;
                cflag = 1;
            }
            else if(KeyPressed == ExtDwnKey){
                T8[Index] -= 5;
                cflag = 1;                
            }
            else if(KeyPressed == DwnKey){
                if(--T8[Index] < MinVal) T8[Index]= MaxVal;                      //if(--T8[Index] == 0xff) T8[Index]= MaxVal;
                cflag = 1;
            }
			else if(KeyPressed == DKey){
				ExitFlag = 1;
                PrtCmd(0x0c);                                                   // Cursor OFF
			}
		}
		if(cflag){
			cflag = 0;
            if(DataAddrStruct.DataType == C_String){
                PrtCmd(0xc0 + Index);                                           // Where to display
                PrtChr(T8[Index]);                                              // Display Digit
                PrtCmd(0xc0 + Index);                                           // Where to display
            }
            else{
                PrtCmd(0xcf - Index);                                           // Where to display
                PrtChr(T8[Index]);                                              // Display Digit
                PrtCmd(0xcf - Index);                                           // Where to display
            }
		}
		if(Refresh_1sFlag){
			Refresh_1sFlag = 0;
			if(++ExitCounter > 30){
				ExitFlag = 1;
                ExitCounter = 0;
			}
		}
	} 
}
/* End Function Pgmcx() */ 

/* Function GetPassword() - Gets a 4 digit password to enter Programming menu */
BYTE const Passwor[4] = {DKey, UpKey, DKey, DwnKey};
BYTE GetPassword(void)
{	BYTE i, cflag, eflag;
	BYTE ExitCounter;
	DMsg(0, 0, 22);
	ClearLine(1);
	PrtCmd(0xc7);
	cflag = 1;                                    // To Check Password
	i = 0;
	eflag = 1;
	ExitCounter = 0;
	while(eflag){
		ClrWdt();
		if(KeyIn){
			ExitCounter = 0;
			KeyIn = 0;
			if(Passwor[i] != KeyPressed) cflag = 0;      // User Password
			if(++i > 3) eflag = 0;
			PrtChr('*');
		}
		if(Refresh_1sFlag){
			Refresh_1sFlag = 0;
			if(++ExitCounter > 20)eflag = 0;
		}
	}
	if(cflag) return 1;
	else return 0;									
}
/* End Function GetPassword() */

/* Function GetMeATopic() - Switches the Topic based on the Type  */
void GetMeATopic(BYTE TopicFun)
{                                                                               //TopicFun  0 - Subscribe : 1- Publish
    BYTE i, Val;
    UINT32 Ptr;

    TopicFun--;                                                                 // Need to sub the topic from first
    Ptr = 0x980 + (TopicFun * 16);
    Val = Read_Ext_EEPB(Ptr++);
    if(Val){
        i = 0;
        do{
            SubTopic[i] = Val; 
            Val = Read_Ext_EEPB(Ptr++);
            if(Val == 0x20){
                SubTopic[i] = 0;
                break;
            }
            
        }while(++i < 12);
        SubTopic[11] = 0;
    }
}
/* END Function GetMeATopic() */

/* Function GetMeATopic() - Switches the Topic based on the Type  */
void GetMeATopicPub(BYTE TopicFun)
{                                                                               //TopicFun  0 - Subscribe : 1- Publish
    BYTE i, Val;
    UINT32 Ptr;

    TopicFun--;                                                                 // Need to sub the topic from first
    Ptr = 0x980 + (TopicFun * 16);
    Val = Read_Ext_EEPB(Ptr++);
    if(Val){
        i = 0;
        do{
            PublishTopic[i] = Val; 
            Val = Read_Ext_EEPB(Ptr++);
            if(Val == 0x20){
                PublishTopic[i] = 0;
                break;
            }
        }while(++i < 12);
        PublishTopic[11] = 0;
    }
}
/* END Function GetMeATopic() */

/* Function SetDefaultComParam()- set the default communication param for starting time */
void SetDefaultComParam()
{
    BYTE i, k, l, *WritePtr = 0, T8, Buf[4];
    UINT16 StAddr, Val_16, T16, StartAddr;
    UINT32 P1_T32, P2_T32;
    
    k = 0;            T8 = 0;l = 0;
    while(k < 84){
        if(k == 0) WritePtr = (BYTE *)C_MobileNo1;
        else if(k == 1) WritePtr = (BYTE *)C_MobileNo2;
        else if(k == 2) WritePtr = (BYTE *)C_MobileNo3;
        else if(k == 3) WritePtr = (BYTE *)C_MobileNo4;
        else if(k == 4) WritePtr = (BYTE *)C_MobileNo5;
        else if(k == 5) WritePtr = (BYTE *)C_MobileNo6;
        else if(k == 6) WritePtr = (BYTE *)C_MobileNo7;
        else if(k == 7) WritePtr = (BYTE *)C_MobileNo8;
        else if(k == 8) WritePtr = (BYTE *)C_MobileNo9;
        else if(k == 9) WritePtr = (BYTE *)C_MobileNo10;
        else if(k == 10) WritePtr = (BYTE *)C_APN1;
        else if(k == 11) WritePtr = (BYTE *)C_APN2;
        else if(k == 12) WritePtr = (BYTE *)C_Domain1;
        else if(k == 13) WritePtr = (BYTE *)C_Domain2;
        else if(k == 14) WritePtr = (BYTE *)C_MqttTopic1;
        else if(k == 15) WritePtr = (BYTE *)C_MqttTopic2;
        else if(k == 16) WritePtr = (BYTE *)C_MqttTopic3;
        else if(k == 17) WritePtr = (BYTE *)C_MqttTopic4;
        else if(k == 18) WritePtr = (BYTE *)C_MqttTopic5;
        else if(k == 19) WritePtr = (BYTE *)C_ClientUserID;
        else if(k == 20) WritePtr = (BYTE *)C_ClientPwd;        
        #if(C_ApplicationID == 0)
        else if((k > 20)&& (k < 29)) WritePtr = (BYTE *)C_Alarm1SMS;
        else if((k > 28)&&(k < 37)) WritePtr = (BYTE *)C_Alarm2SMS;
        else WritePtr = (BYTE *)C_AlarmSMS;
        #else
        else if(k == 21){WritePtr = (BYTE *)C_Alarm0;}
        else if(k == 22){WritePtr = (BYTE *)C_Alarm1;}
        else if(k == 23){WritePtr = (BYTE *)C_Alarm2;}
        else if(k == 24){WritePtr = (BYTE *)C_Alarm3;}
        else if(k == 25){WritePtr = (BYTE *)C_Alarm4;}
        else if(k == 26){WritePtr = (BYTE *)C_Alarm5;}
        else if(k == 27){WritePtr = (BYTE *)C_Alarm6;}
        else if(k == 28){WritePtr = (BYTE *)C_Alarm7;}
        else if(k == 29){WritePtr = (BYTE *)C_Alarm8;}
        else if(k == 30){WritePtr = (BYTE *)C_Alarm9;}
        else if(k == 31){WritePtr = (BYTE *)C_Alarm10;}
        else if(k == 32){WritePtr = (BYTE *)C_Alarm11;}
		else if(k == 33){WritePtr = (BYTE *)C_Alarm12;}
        else{WritePtr = (BYTE *)C_Error;}
                
        #endif
        if(k < 14) {
            T8 = k;
            StAddr = 0x890 + (T8 * 16);
            i = 0;
            do{                                                    // Loading Mobile, APN, Domain, Topic
                Write_Ext_EEPB(StAddr++, *WritePtr++);
            }while(++i < 16);
            k++;
        }
        else if(k < 21) {
            T8 = k - 14;
            StAddr = 0x980 + (T8 * 16);
            i = 0;
            do{                                                    // Loading Mobile, APN, Domain, Topic
                Write_Ext_EEPB(StAddr++, *WritePtr++);
            }while(++i < 16);
            k++;
        }        
        else{
            #if(C_ApplicationID == 0)
            i = 0;
            T8 = k - 21;
            StAddr = 0xa00 + ((UINT16)T8 * (UINT16)16);
            do{                                                    // Loading Other values
                Write_Ext_EEPB(StAddr++, *WritePtr++);
            }while(++i < 15);
            Write_Ext_EEPB(StAddr++, (l+0x30));
//            if(++l >= 8)l = 0; 
            ++l;
            #else
            T8 = k - 21;
            StAddr = 0xa00 + (T8 * 16);
            i = 0;
            if(k <= 33){
                do{                                                    // Loading Mobile, APN, Domain, Topic
                    Write_Ext_EEPB(StAddr++, *WritePtr++);
                }while(++i < 16);
            }
            else{
                do{                                                    // Loading Mobile, APN, Domain, Topic
                    Write_Ext_EEPB(StAddr++, *WritePtr++);
                }while(++i < 14);
                Write_Ext_EEPB(StAddr++, ((l / 10)+0x30));
                Write_Ext_EEPB(StAddr++, ((l % 10)+0x30));
                ++l;
            }
            #endif
            k++;
        }
    }
    LoadParamTitle();
    Write_Ext_EEPDW(0x870,C_UnitID);
    
    P1_T32 = P2_T32 = 0;    
    k = 0;
    do{
        i = 4; T16 = 1000;
        if(k == 0){ P1_T32 = C_DefaultServerIP1_1; P2_T32 = C_DefaultServerIP1_2; StartAddr = 0x874;}
        else { P1_T32 = C_DefaultServerIP2_1; P2_T32 = C_DefaultServerIP2_2; StartAddr = 0x878; }
        Val_16 = P1_T32 % T16;
        Buf[1] = Val_16;
        Val_16 = P1_T32 / T16;   
        Buf[0] = Val_16;
        Val_16 = P2_T32 % T16;
        Buf[3] = Val_16;
        Val_16 = P2_T32 / T16;     
        Buf[2] = Val_16;
        i = 0;
        do{
            Write_Ext_EEPB(StartAddr++,Buf[i]);
        }while(++i < 4);
    }while(++k < 2);    
    
    Write_Ext_EEPDW(0x087c, C_DefaultServerPort1); 
    Write_Ext_EEPDW(0x0880, C_DefaultServerPort2);
    
}
/* End of the function SetDefaultComParam()*/

/* Function CalibrateMenu() - Calibrate the i/p value */
void CalibrateMenu(UINT16 ParamID)
{
    BYTE i, Calibration, ExitCounter,ExitFlag, UpdateDisplay; 
    UINT32 T32 = 0;
    AppDataStruct DataAddrStruct;
    
    ClearLine(1);
    Calibration = UpdateDisplay = 1;
    ExitFlag = ExitCounter = i = 0;
    DataAddrStruct = GetAddressDataType(ParamID);
    
    if(Menu < 114) i = 1;
    else if(Menu < 116) i = 2;
    else if(Menu < 118) i = 3;
    else if(Menu < 120) i = 4;
    else if(Menu < 122) i = 5;
    else if(Menu < 124) i = 6;
    else if(Menu < 126) i = 7;
    else if(Menu < 128) i = 8;
    
    PrtCmd(LineAddr[0]);
    PrtChr('A');
    PrtChr('N');
    PrtChr('#');
    PrtChr(i + 0x30);
    PrtChr(' ');
    if(!(Menu % 2)){
        PrtChr('4');
        PrtChr('m');
        PrtChr('A');
        PrtChr(':');
        PrtChr(' ');
        PrtChr('8');
        PrtChr('3');
        PrtChr('9');
    }
    else{
        PrtChr('2');
        PrtChr('0');
        PrtChr('m');
        PrtChr('A');
        PrtChr(':');
        PrtChr(' ');
        PrtChr('3');
        PrtChr('5');
        PrtChr('0');
        PrtChr('0');
    }
    while(!ExitFlag){
        if(Calibration == 1){
                if(Menu < 114){ 
                    //i = ADCChannel[0];
                    T32 = ADCVal[0];
                }
                else if(Menu < 116){ 
                    //i = ADCChannel[1];
                    T32 = ADCVal[1];
                }
                else if(Menu < 118){ 
                    //i = ADCChannel[2];
                    T32 = ADCVal[2];
                }
                else if(Menu < 120){ 
                    //i = ADCChannel[3];
                    T32 = ADCVal[3];
                }
                else if(Menu < 122){ 
                    //i = ADCChannel[4];
                    T32 = ADCVal[4];
                }
                else if(Menu < 124){ 
                    //i = ADCChannel[5];
                    T32 = ADCVal[5];
                }
                else if(Menu < 126){ 
                    //i = ADCChannel[6];
                    T32 = ADCVal[6];
                }
                else if(Menu < 128){ 
                    //i = ADCChannel[7];
                    T32 = ADCVal[7];
                }
                UpdateDisplay = 1;
        }
        if(KeyIn){
            KeyIn = 0; ExitCounter = 0;
            if(KeyPressed == DKey){
                ExitFlag = 1;
                ClearLine(0);
            }
            else if(KeyPressed == UpKey){
                ++T32;
                UpdateDisplay = 1;
                Calibration = 0;
            }
            else if(KeyPressed == DwnKey){
                --T32;
                UpdateDisplay = 1;
                Calibration = 0;
            }
            else if(KeyPressed == ExtPKey){
                Write_Ext_EEPW(DataAddrStruct.Address,T32);
                UpdateDisplay = 1; 
                ExitFlag = 1;
                //ClearLine(0);
                DMsg(1,1,9);                                                    // Saving
                Delay_ms(300);
                //ClearLine(0);
                Delay_ms(100);
                 KeyIn = 0;
            }
        }
        if(UpdateDisplay){
            UpdateDisplay = 0;
            PrtCmd(LineAddr[1]+10);
            Bin2BCD(T32);
            DspVal(0,3);
        }
      if(Refresh_1sFlag){
         Refresh_1sFlag = 0;
         if(++ExitCounter > 30)ExitFlag = 1;
      } 
    }
}
/* End Function CalibrateMenu() */


/*Function CreateSMSToSend() - Create the the SMS according to the alarm / periodic  */
void CreateSMSToSend(BYTE *UserSmsBuff){
    BYTE i, j, k, dp, T8, *Ptr8, Index, RS485DataType;
    UINT16 MsgAddr;
    float Value;
    UINT32 T32;
    
    UserSmsBuff += sprintf((char *)UserSmsBuff,"ID:%02ld",UnitID); 
    *UserSmsBuff++ = '\r';
    *UserSmsBuff++ = '\n';  
    UserSmsBuff += sprintf((char *)UserSmsBuff, "%02d/%02d/%02d,%02d:%02d:%02d",DateTime.Date, DateTime.Month, DateTime.Year, DateTime.Hours, DateTime.Minutes, DateTime.Seconds); //Preparing Date and Time
    *UserSmsBuff++ = '\r';
    *UserSmsBuff++ = '\n';    

    if(PeriodicSMSFlag){                                                        // Schedule based SMS
        PeriodicSMSFlag = CLEAR;
       i = 0;
        do{
            if(Bit_test(PeriodicSMSConfig,i)){
                //if(Bit_test(ConfiguredANChannels,i)){                         // To Load the analog value
                    MsgAddr = 0x100 + (i * 8);
                    j = 0; T8 = 0;
                    do{
                        T8 = Read_Ext_EEPB(MsgAddr++);                          // To display the title 
                        if(!T8) *UserSmsBuff++ = 0x20;
                        else *UserSmsBuff++ = T8;                        
                    }while(++j < 4);
                    *UserSmsBuff++ = ':';
                    *UserSmsBuff++ = 0x20;
                    dp = ANDP[i];
                    if(dp > 3) dp = 3;
                    Value = Analog[i];
                    Value *= (float)Pow10[dp];
                    T32 = (UINT32)Value;
                    Bin2BCD(T32);
                    DspSMSVal(dp,4,UserSmsBuff);
                    UserSmsBuff += 5;
                    if(dp)UserSmsBuff++;
                    j = 0; T8 = 0;
                    do{
                        T8 = Read_Ext_EEPB(MsgAddr++);                          // To display the unit of the param
                        if(!T8) *UserSmsBuff++ = 0x20;
                        else *UserSmsBuff++ = T8;
                    }while(++j < 4);
                    *UserSmsBuff++ = '\r';
                    *UserSmsBuff++ = '\n';                
               // }
            }
            if(Bit_test(PeriodicSMSConfig,(i+8)))
            {
               // if(Bit_test(i)){                                              // To Load the digital input value
                    MsgAddr = 0x140 + (i * 8);
                    j = 0; T8 = 0;
                    do{
                        T8 = Read_Ext_EEPB(MsgAddr++);                          // To display the unit of the param
                        if(!T8) *UserSmsBuff++ = 0x20;
                        else *UserSmsBuff++ = T8;
                    }while(++j < 4);
                    *UserSmsBuff++ = ':';   
                    *UserSmsBuff++ = 0x20;
                    dp = RFDP[i];
                    if(dp > 3) dp = 3;
                    Value = RF[i];
                    Value *= (float)Pow10[dp];
                    T32 = (UINT32)Value;
                    Bin2BCD(T32);
                    DspSMSVal(dp,4,UserSmsBuff);
                    UserSmsBuff += 5;
                    if(dp)UserSmsBuff++;
                    j = 0; T8 = 0;
                    do{
                        T8 = Read_Ext_EEPB(MsgAddr++);                      // To display the unit of the param
                        if(!T8) *UserSmsBuff++ = 0x20;
                        else *UserSmsBuff++ = T8;
                    }while(++j < 4);
//                    *UserSmsBuff++ = 0x20;
//                    *UserSmsBuff++ = 0x20;
//                    *UserSmsBuff++ = 0x20;
//                    *UserSmsBuff++ = 0x20;
                    *UserSmsBuff++ = '\r';
                    *UserSmsBuff++ = '\n'; 
                    *UserSmsBuff++ = 'T';
                    *UserSmsBuff++ = 'F';
                    *UserSmsBuff++ = '#';
                    *UserSmsBuff++ = ':';
                    *UserSmsBuff++ = 0x20;
                    dp = TFDP[i];
                    if(dp > 3) dp = 3;
                    //Value = TF[i];
                    //Value *= (float)Pow10[dp];
                    //T32 = (UINT32)Value;
                    Bin2BCD(TF[i]);	
                    DspSMSVal(0,9,UserSmsBuff);
                    UserSmsBuff += 10;
                    if(dp){
                        *UserSmsBuff++ = '.';
                        Bin2BCD(TFAdp[i]);
                        *UserSmsBuff++ =  BCDValue[2];
                        if(dp >= 2){
                            *UserSmsBuff++ = BCDValue[1];
                        }
                        if(dp == 3){
                            *UserSmsBuff++ = BCDValue[0];
                        }
                        //DspSMSVal(0,(dp - 1),UserSmsBuff);
                        //UserSmsBuff += (dp);
                    }
                    *UserSmsBuff++ = ' ';
                    *UserSmsBuff++ = 'm';
                    *UserSmsBuff++ = '3';
                    *UserSmsBuff++ = '\r';
                    *UserSmsBuff++ = '\n';
                //}
            } 
        }while(++i < 8);
        
        i = 0;
        do{
        // RS485
            if(PeriodicSMSRS485Config[i]){
                j = 0;
                do{
                    if(Bit_test(PeriodicSMSRS485Config[i],j)){
                        Index    = (i * 8) + j;
                        MsgAddr  = Index * 8;
                        MsgAddr += 0x180;
                        k = 0; 
                        do{
                            T8 = Read_Ext_EEPB(MsgAddr++);                          // To display the title 
                            if(!T8) *UserSmsBuff++ = 0x20;
                            else *UserSmsBuff++ = T8;                        
                        }while(++k < 4);
                        *UserSmsBuff++ = ':';
                        *UserSmsBuff++ = 0x20;        
                        
                        if(RS485DisplayIndex[Index] < 255){
                            Ptr8          = &RS485Param[RS485DisplayIndex[Index]];
                            RS485DataType = RS485DisplayType[Index];
                            if(RS485DataType == C_Uint16){
                                Index = SMSUnsigned16(Ptr8,UserSmsBuff);
                            }
                            else if(RS485DataType == C_Uint32){
                                Index = SMSUnsigned32(Ptr8,UserSmsBuff);
                            }
                            else if(RS485DataType == C_Float){
                                Index = SMSFloat(Ptr8,UserSmsBuff);
                            }
                            else{
                                Index = SMSDouble(Ptr8, UserSmsBuff);
                            }
                            UserSmsBuff += (Index);
                        }
                        k = 0; 
                        do{
                            T8 = Read_Ext_EEPB(MsgAddr++);                          // To display the unit of the param
                            if(!T8) *UserSmsBuff++ = 0x20;
                            else *UserSmsBuff++ = T8;
                        }while(++k < 4);
                        *UserSmsBuff++ = '\r';
                        *UserSmsBuff++ = '\n';
                    }
                    
                }while(++j < 8);
            }
        }while(++i < 4);
        *UserSmsBuff++ = 0;
    }    
    else{                                                                       // Event Based SMS
		// Handle AlarmsON first
		if(AlarmsONSMSFlag[0] || AlarmsONSMSFlag[1] || AlarmsONSMSFlag[2] || AlarmsONSMSFlag[3] || ErrorsONSMSFlag[0] || ErrorsONSMSFlag[1] || ErrorsONSMSFlag[2] || ErrorsONSMSFlag[3]){
            *UserSmsBuff++ = 'A';
            *UserSmsBuff++ = '/';
            *UserSmsBuff++ = 'E';
            *UserSmsBuff++ = ' ';
            *UserSmsBuff++ = 'O';
            *UserSmsBuff++ = 'N';
            *UserSmsBuff++ = ':';
            i = 0;
            do{
                if(AlarmsONSMSFlag[i]){												// Alarm ON present
                    j = 0;
                    do{
                        if(Bit_test(AlarmsONSMSFlag[i], j)){						// Alarm Present - Load the user defined message
                            *UserSmsBuff++ = '\r';
                            *UserSmsBuff++ = '\n';
                            MsgAddr = i;
                            MsgAddr *= 128;											// 8 * 16 characters per block
                            MsgAddr += (j * 16);									// Position within the block
                            MsgAddr += 0xa00;										// 16 chr per message, 8 messages per byte 
                            k = 0;
                            do{
                                T8 = Read_Ext_EEPB(MsgAddr++);
                                if(!T8) *UserSmsBuff++ = 0x20;
                                else *UserSmsBuff++ = T8;
                            }while(++k < 16);										// 16 Characters per alarm
                        }
                    }while(++j < 8);												// 8 bits per byte
                }
                if(ErrorsONSMSFlag[i]){												// Alarm ON present
                    j = 0;
                    do{
                        if(Bit_test(ErrorsONSMSFlag[i], j)){						// Alarm Present - Load the user defined message
                            *UserSmsBuff++ = '\r';
                            *UserSmsBuff++ = '\n';
                            MsgAddr = i + 4;
                            MsgAddr *= 128;											// 8 * 16 characters per block
                            MsgAddr += (j * 16);									// Position within the block
                            MsgAddr += 0xa00;										// 16 chr per message, 8 messages per byte 
                            k = 0;
                            do{
                                T8 = Read_Ext_EEPB(MsgAddr++);
                                if(!T8) *UserSmsBuff++ = 0x20;
                                else *UserSmsBuff++ = T8;
                            }while(++k < 16);										// 16 Characters per alarm
                        }
                    }while(++j < 8);												// 8 bits per byte
                }
                
            }while(++i < 4);														// 64 bits organized as 8 octets
            *UserSmsBuff++ = '\r';
            *UserSmsBuff++ = '\n';
        }
        if(AlarmsOFFSMSFlag[0] || AlarmsOFFSMSFlag[1] || AlarmsOFFSMSFlag[2] || AlarmsOFFSMSFlag[3] || ErrorsOFFSMSFlag[0] || ErrorsOFFSMSFlag[1] || ErrorsOFFSMSFlag[2] || ErrorsOFFSMSFlag[3]){
            // Handle AlarmsOFF next
            *UserSmsBuff++ = 'A';
            *UserSmsBuff++ = '/';
            *UserSmsBuff++ = 'E';
            *UserSmsBuff++ = ' ';
            *UserSmsBuff++ = 'O';
            *UserSmsBuff++ = 'F';
            *UserSmsBuff++ = 'F';
            *UserSmsBuff++ = ':';
            i = 0;
            do{
                if(AlarmsOFFSMSFlag[i]){											// Alarm ON present
                    j = 0;
                    do{
                        if(Bit_test(AlarmsOFFSMSFlag[i], j)){						// Alarm Present - Load the user defined message
                            *UserSmsBuff++ = '\r';
                            *UserSmsBuff++ = '\n';
                            MsgAddr = i;
                            MsgAddr *= 128;											// 8 * 16 characters per block
                            MsgAddr += (j * 16);									// Position within the block
                            MsgAddr += 0xa00;										// 16 chr per message, 8 messages per byte 
                            k = 0;
                            do{
                                T8 = Read_Ext_EEPB(MsgAddr++);
                                if(!T8) *UserSmsBuff++ = 0x20;
                                else *UserSmsBuff++ = T8;
                            }while(++k < 16);
                        }
                    }while(++j < 8);												// 8 bits per byte
                }
                
                if(ErrorsOFFSMSFlag[i]){											// Alarm ON present
                    j = 0;
                    do{
                        if(Bit_test(ErrorsOFFSMSFlag[i], j)){						// Alarm Present - Load the user defined message
                            *UserSmsBuff++ = '\r';
                            *UserSmsBuff++ = '\n';
                            MsgAddr = i + 4;
                            MsgAddr *= 128;											// 8 * 16 characters per block
                            MsgAddr += (j * 16);									// Position within the block
                            MsgAddr += 0xa00;										// 16 chr per message, 8 messages per byte 
                            k = 0;
                            do{
                                T8 = Read_Ext_EEPB(MsgAddr++);
                                if(!T8) *UserSmsBuff++ = 0x20;
                                else *UserSmsBuff++ = T8;
                            }while(++k < 16);
                        }
                    }while(++j < 8);												// 8 bits per byte
                }
            }while(++i < 4);														// 64 bits organized as 8 octets
        }
		*UserSmsBuff = 0;														// End of message (null)
        SendSMSAlertsFlag = 0;
	}
}
/* End of the CreateUsrSMS()*/

/* Function SetRTC() - Sets the RTC */
void SetRTC(void) 
{	unsigned char i, j, Tmp8[6], ExitCounter, eflag, cflag;
	ExitCounter = 0;
	DMsg(0, 0, 13);                                                             // Time    xx:xx:xx      0:1:2
	DMsg(1, 0, 14);                                                             // Date    xx:xx:xx      3:4:5
	i = 3;                                                                      // RTC
	ReadRTC_ISL1208(&DateTime);
	Tmp8[0] = DateTime.Hours;
	Tmp8[1] = DateTime.Minutes;
	Tmp8[2] = DateTime.Seconds;
	Tmp8[3] = DateTime.Date;
	Tmp8[4] = DateTime.Month;
	Tmp8[5] = DateTime.Year;
	eflag = cflag = 1;
	i = KeyIn = 0;
	while(eflag){
		ClrWdt();
		if(KeyIn){
			KeyIn = 0; ExitCounter = 0;
			if(KeyPressed == UpKey){
				j = Tmp8[i] + 1;
				if(i == 0){ if(j>24) j = 24;}
				else if(i < 3){ if(j>59) j = 59;}
				else if(i == 3){ if(j > 31) j = 31;}
				else if(i == 4){ if(j > 12) j = 12;}
				else {if(j>99) j = 99;}
				Tmp8[i] = j;
				cflag = 1;
			}
			else if(KeyPressed == DwnKey){
				if(--Tmp8[i] == 0xff) Tmp8[i] = 0;
				cflag = 1;
			}
			else if(KeyPressed == PKey){
				if(++i > 5) i = 0;
				cflag = 1;
			}
			else if(KeyPressed == ExtPKey){									// Set RTC Values
				i = 0;
				do{
					Bin2BCD(Tmp8[i]);
					j = (BCDValue[1] - 0x30) * 16 + (BCDValue[0] - 0x30);	// Convert to Packed BCD
					if(i == 0)Bit_Set(&j, 7);
					if(i < 3)WriteI2C1(0xde,2-i, j);						// Write back to RTC
					else WriteI2C1(0xde, i, j);								// Date registers
				}while(++i < 6);
				eflag = 0;
                DMsg(1,1,9);                                                    // Saving
                Delay_ms(500);

			}
            else if(KeyPressed == DKey){
                eflag = 0;
                cflag = 1;
            }
		}
		if(cflag){
			cflag = 0;
			PrtCmd(0x0c);													// Turn OFF Cursor
			PrtCmd(0x87);													// Print Time first
			j = 0;
			do{
				if(j == 3)PrtCmd(0xc7);										// Next Date Line
				Bin2BCD(Tmp8[j]);
				DspVal(0,1);												// Display 2 Characters
				if((j!=2)&&(j!=5)) PrtChr(':');
			}while(++j < 6);
			// Set Cursor at correct position
			if(i < 3)j = 0x87 + i*3;
			else j = 0xc7 + (i*3) - 9;										// ((i-3)*3);
			PrtCmd(j);
			PrtCmd(0x0e);													// Cursor ON
		}
		// Timeout Functions
		if(Refresh_1sFlag){
			Refresh_1sFlag = 0;												// Line#1: BTS, IPM Bat. Voltages
			if(++ExitCounter > 10)eflag = 0;
		}
	}
	PrtCmd(0x0c);       	
}
/* End Function SetRTC() */


/* Function GetIPAddress() - Edit the IP Address */
void GetIPAddress(UINT16 ParamID)
{
	bool Eflag, ExitCounter;
    unsigned char i, l, j, k, /**Ptr8, T8,*/ DspPos, CurVal[12], Result[4], CurIP[4];
    UINT16 Tmp8, T16;
//	UINT32 T32;
    AppDataStruct ParamProperties;
    
    ParamProperties = GetAddressDataType(ParamID); 
    i = 0; T16 = ParamProperties.Address;
    do{
        CurIP[i] = Read_Ext_EEPB(T16++); 
    }while(++i < 4);
    PrtCmd(0x8E); 
    PrtChr('E');
	// Display the current value
	DMsg(1,0,10);                                                               // xxx.xxx.xxx.xxx (x space)
	DspPos = 0xcc;                                                              // Position of LSB in display
	i = 0; k = 3;
	do{
        Sign = 0;
		Bin2BCD(CurIP[k]);
		j = i * 3;
		CurVal[j++] = BCDValue[0];                                              // For Value in each location
		CurVal[j++] = BCDValue[1];
		CurVal[j] = BCDValue[2];
		PrtCmd(DspPos);
		DspVal(0, 2);
		DspPos -= 4;                                                            // For next byte
        k--;
	}while(++i < 4);
    
    PrtCmd(LineAddr[1]+3);
    PrtChr('.');
    PrtCmd(LineAddr[1]+7);
    PrtChr('.');
    PrtCmd(LineAddr[1]+11);
    PrtChr('.');
	
    Eflag = ExitCounter = 0;
	// Now manipulate one charcter after other
    PrtCmd(LineAddr[1]);
	PrtCmd(0x0e);
    PrtCmd(LineAddr[1]);
	DspPos = 0xc0;
	j = 11;
    while(!Eflag){
//        Scan();
        if(KeyIn){
            KeyIn = 0;
            if(KeyPressed == UpKey){                                            // Increment Digit at selected location
                CurVal[j] = SetDigitVal(1,0x39, 0x30, CurVal[j]);
                PrtChr(CurVal[j]);
                PrtCmd(DspPos);
            }
            else if(KeyPressed == DwnKey){
                CurVal[j] = SetDigitVal(0,0x39, 0x30, CurVal[j]);               // Decrement Digit at Selected location
                PrtChr(CurVal[j]);			
                PrtCmd(DspPos);
            }
            else if(KeyPressed == PKey){				// Next Digit
                if(--j > 254)j = 11;
                DspPos++;
                if((DspPos == 0xc3) || (DspPos == 0xc7) || (DspPos == 0xcb))DspPos++;
                else if(DspPos == 0xcf)DspPos = 0xc0;
                PrtCmd(DspPos);
            }
            else if(KeyPressed == DKey){
                // Discard and exit
                Eflag = 1;
            }
            else if(KeyPressed == ExtPKey){
                i = 0;
                l = 3; 
                do{
                    Tmp8 = 1;
                    j = i * 3;
                    k = Result[i] = 0;
                    do{
                        Result[i] += (CurVal[j++] - 0x30) * Tmp8;
                        Tmp8 *= 10; 
                    }while(++k < 3);
                    l--;
                }while(++i < 4);
                // Form 32 bit number
                i = 0;
                do{
                    Write_Ext_EEPB(ParamProperties.Address++,Result[3-i]);
                }while(++i < 4);
//                DeSerialize32Bit(Result, &T32);                                  // Form the 32bit Variable
                // Save Number & Exit
//                Write_Ext_EEPDW(ParamProperties.Address,T32);
                Eflag = 1;
            }
            Delay_ms(100);
        }
        if(Refresh_1sFlag){
            Refresh_1sFlag = 0;
            if(++ExitCounter > 30){
                 ExitCounter = 0;
                 Eflag = 1;
            }
        }
    }
    PrtCmd(0x0c);                                                               // Cursor OFF	    
}
/* End function SetIPAddress() */

/* Function Erase Record - Erase the Record Stored in the EEPROM */
void EraseRecord(){
   bool eflag; 
//   BYTE DummyBuf[];
   UINT32 Address, Length;
    
   DMsg(0,0,25);                                                                // Display Resetting menu
   DMsg(1,0,21);
   eflag = 1;
   while(eflag){
       if(KeyIn){
           KeyIn = 0;
           if(KeyPressed == PKey){
               ClearLine(0);
               ClearLine(1);
               DMsg(0,0,17);
               
//               EepromPageWrite(Address,Length,)
               //To Erase the TF Record
                Address = TFRecStruct.StartAddr;
                Length = TFRecStruct.RecSize;
                do{
                    Write_Ext_EEPDW(Address,0xffffffff);
                    Address +=  Length;       
                }while(Address < TFRecStruct.EndAddr);
                
                // To Erase the Day Record
//                Address = DayRecStruct.StartAddr;
//                Length = DayRecStruct.RecSize;
//                do{
//                    Write_Ext_EEPW(Address,0xffff);
//                    Address +=  Length;       
//                }while(Address < DayRecStruct.EndAddr); 
                
                // To Erase the Alarm Record
                Address = AlarmErrorServerfailRespRecStruct.StartAddr;
                Length = AlarmErrorServerfailRespRecStruct.RecSize;
                do{
                    Write_Ext_EEPDW(Address,0xffffffff);
                    Address +=  Length;       
                }while(Address < AlarmErrorServerfailRespRecStruct.EndAddr);
                
                // To Erase the Periodic Record
                Address = PerRecStruct.StartAddr;
                Length = PerRecStruct.RecSize;
                do{
                    Write_Ext_EEPDW(Address,0xffffffff);
                    Address +=  Length;       
                }while(Address < PerRecStruct.EndAddr);
                
                
                Init_Buffer_handling();                                                     // Re-Init the Buffer Handling
                eflag = 0;
           }
           else if(KeyPressed == DKey){
               eflag = 0;
           }
       }
   }
}
/* End of the function EraseRecord() */


/* Function HandleRS485Msg() - Handle the msg from the master device */
void HandleRS485Msg(void){
    BYTE i, T8;
    UINT16 T16, StAddress, Length, ST16;
    UINT16_VAL CRC, Addr, Len, ParamData, Quantity;
    BYTE *fPtr;
    
    if((R485MsgStatus == 1)&&(RS485SlaveID != 0)){
        if(RS485RcvBuf[0] == RS485SlaveID){                                     // Check the Device Salve ID
            if((RS485RcvBuf[1] == 0x03)||(RS485RcvBuf[1] == 0x06)||(RS485RcvBuf[1] == 0x55)){             // Check Read and Write Function is Rcved
                CRC.byte.LB = RS485RcvBuf[6];
                CRC.byte.HB = RS485RcvBuf[7];
                T16 = CalcCRC(RS485RcvBuf,6);
                if(CRC.Val == T16){                                             // CRC check
                    R485MsgStatus = C_MsgRcved;
                }
                else {
                    R485MsgStatus = CLEAR;
                }
            }
            else if(RS485RcvBuf[1] == 0x10){
                T8 = RS485RcvBuf[6];
                if(RS485RcvCount >= (T8 + 8)){
                    CRC.byte.LB = RS485RcvBuf[7 + T8];
                    CRC.byte.HB = RS485RcvBuf[8 + T8];
                    T16 = CalcCRC(RS485RcvBuf,(6 + T8));
                    if(CRC.Val == T16){                                             // CRC check
                        R485MsgStatus = C_MsgRcved;
                    }
                    else {
                        R485MsgStatus = CLEAR;
                    }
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
                if(RS485SlaveID != C_TestModeID)fPtr = (BYTE *)Analog;
                else fPtr = (BYTE *)TSZStatus.ANVal;
                fPtr += StAddress;
                do{
                    RS485RcvBuf[i++] = *fPtr++; 
                    RS485RcvBuf[i++] = *fPtr++;                		
                }while(--Length);
            }
            else if(StAddress >= 0x1000){                                       // ROM Variables
				StAddress -= 0x01000;
				StAddress *= 2;
				do{                                                                
					ST16 = Read_Ext_EEPW(StAddress);
					RS485RcvBuf[i++] = Make8(ST16, 1);
					RS485RcvBuf[i++] = Make8(ST16, 0);
					StAddress += 2;                                             // No Response
				}while(--Length);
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
                if(RS485SlaveID != C_TestModeID)fPtr = (BYTE *)Analog;
                else fPtr = (BYTE *)TSZStatus.ANVal;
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
                StAddress -= 0x1000;
                StAddress *= 2;
                ParamData.byte.HB = RS485RcvBuf[4];
                ParamData.byte.LB = RS485RcvBuf[5];
                Write_Ext_EEPW(StAddress, ParamData.Val);
                CRC.Val = CalcCRC(RS485RcvBuf,6);
                RS485RcvBuf[6] = CRC.byte.LB; 
                RS485RcvBuf[7] = CRC.byte.HB; 
                RS485_Enable = 1;
                SendData_UART2_24Series(RS485RcvBuf,8);                         // RS485 Data Send 
                RS485_Enable = 0;
                ReadConstants();
            }
        }
        else if(RS485RcvBuf[1] == 0x55){
            if(RS485SlaveID == C_TestModeID){
                if(RS485RcvBuf[5]){
                    TSZStatus.Calibrate420MA = 1;
                }
                else{
                    TSZStatus.Calibrate420MA = 0;
                }
                TSZStatus.CalibrateNOW = SET;
                RS485_Enable = 1;
                SendData_UART2_24Series(RS485RcvBuf,8);                         // RS485 Data Send 
                RS485_Enable = 0;
            }
        }
        else if(RS485RcvBuf[1] == 0x10){
            if(StAddress >= 0x1000){
                StAddress -= 0x1000;
                StAddress *= 2;
                Quantity.byte.HB = RS485RcvBuf[4];
                Quantity.byte.LB = RS485RcvBuf[5];
                T8 = 7;
                i = 0;
                do{
                    ParamData.byte.HB = RS485RcvBuf[T8++];
                    ParamData.byte.LB = RS485RcvBuf[T8++];
                    Write_Ext_EEPW((StAddress + (i * 2)), ParamData.Val);
                }while(++i < Quantity.Val);
                CRC.Val = CalcCRC(RS485RcvBuf,6);
                RS485RcvBuf[6] = CRC.byte.LB; 
                RS485RcvBuf[7] = CRC.byte.HB; 
                RS485_Enable = 1;
                SendData_UART2_24Series(RS485RcvBuf,8);                         // RS485 Data Send 
                RS485_Enable = 0;
                ReadConstants();
            }
//            else if(StAddress == 0x0123){                                       // TestZig supportive code to check individual eeprom
//                StAddress *= 2;
//                Quantity.byte.HB = RS485RcvBuf[4];
//                Quantity.byte.LB = RS485RcvBuf[5];
//                T16 = Read_Ext_EEPW(0x00);
//                T8  = 7;
//                i   = 0;
//                do{
//                    ParamData.byte.HB = RS485RcvBuf[T8++];
//                    ParamData.byte.LB = RS485RcvBuf[T8++];
//                    if(i == 0)Write_Ext_EEPW(0, ParamData.Val);
//                    if(i == 1)Write_Ext_EEPW(0x8000, ParamData.Val);
//                    if(i == 2)Write_Ext_EEPW(0x10000, ParamData.Val);
//                    if(i == 3)Write_Ext_EEPW(0x18000, ParamData.Val);
//                }while(++i < Quantity.Val);
//                
//                CRC.Val = CalcCRC(RS485RcvBuf,6);
//                RS485RcvBuf[6] = CRC.byte.LB; 
//                RS485RcvBuf[7] = CRC.byte.HB; 
//                RS485_Enable = 1;
//                SendData_UART2_24Series(RS485RcvBuf,8);                         // RS485 Data Send 
//                RS485_Enable = 0;
//                ReadConstants();
//            }
        }
        R485MsgStatus = CLEAR;
    }
}
/* End Function HandleRS485Msg() */


/* Function HandleMQTTCommunication() - Handles modem communication to the server / user  (Need to Edit For all record send ) */
BYTE HandleMQTTCommunication()
{   
    BYTE Response, RecordReturn = 0, i;
    UINT16 PayLoadLen = 0, StAddr;
    Mqtt_Returns.Response = Response = 0;
//    EventType EvntType;
    
    switch(HandlerState)
    {
        case LoadConnectionCredits:                                             // Load the Connection credital for mqtt connection
            MQTTConnect.ClientID = UnitID;
            i = 0; StAddr = 0x11c;
            do{
                MQTTConnect.Username[i] = Read_Ext_EEPB(StAddr++);
            }while(++i < 12);
            MQTTConnect.Username[11] = 0;
            i = 0; StAddr = 0x128;
            do{
                MQTTConnect.Password[i] = Read_Ext_EEPB(StAddr++);
            }while(++i < 12);
            MQTTConnect.Password[11] = 0;
            MQTT_TxParameters.ConnectData    = &MQTTConnect;   
            MQTT_TxParameters.TopicTOPublish = &PublishTopic[0];      
            MQTT_TxParameters.TxPayload      = &GsmTxBuff[100];                      // Export Payload buff
            MQTT_TxParameters.Settings       = 0;
            MQTT_TxParameters.BlockSubScrb   = CLEAR;
            MQTT_TxParameters.Txbuff         = GsmTxBuff;                               // Actual Buff to send 
            
            MQTT_SubParameters.ConnectData         = &MQTTConnect;
            MQTT_SubParameters.SubscribeTopic      = &SubTopic[0];
            MQTT_SubParameters.Txbuff              = GsmTxBuff;
            
            SubscriptionIndex = 0;                                              // 1 first topic to subscribe

        case NeedForSubscription:
            if(++SubscriptionIndex <= C_MaxNumOfSubTopics){                                        // first 2 topic on EEPROM layout for Subscription
                GetMeATopic(SubscriptionIndex);
                HandlerState                            = SetPropertyForImport;
                SubscriptionDone                        = 0;
                SubscriptionFlag[SubscriptionIndex - 1] = 0;
                NewSubscription                         = 1;                                            // new topic to sub
                SubTimeout                              = 0;
                break;
            }
            else{
                SubscriptionIndex = C_MaxNumOfSubTopics;
                NewSubscription   = 0;
                SubscriptionDone  = 1;                                           // Export the communication record
                HandlerState      = CheckForComFlag;
            }

        case CheckForComFlag:
            if((PeriodicSMSFlag || SendSMSAlertsFlag)&&(MaxPhNos)){
                MQTT_Disconnect();
                HandlerState = EndUpCommunication;
                break;
            } 
            else if(SendHealthStatusToServerFlag){
                HeaderByte = C_HealthStatus;
                HandlerState = SetPropertyForExport;
            }
            else if(SendModeOfOperationFlag){
                HeaderByte = C_OperationalStatus;
                HandlerState = SetPropertyForExport;
            }
            else{
                if(AlarmErrorServerfailRespRecStruct.SaveAddr != AlarmErrorServerfailRespRecStruct.ReadAddr){
                    NoOfRecords = GetStoredData(&AlarmErrorServerfailRespRecStruct,&GsmTxBuff[200]);
                    if(NoOfRecords){
                        if(GsmTxBuff[206] < OutPutSet){
                            HeaderByte = C_AlarmRecord;
                        }
                        else{
                            HeaderByte = C_OutputStatus;
                        }
                        HandlerState = SetPropertyForExport;
                    }
                    else{
                        if(PerRecStruct.SaveAddr != PerRecStruct.ReadAddr){
                            RecordSequenceNumber = PerRecStruct.ReadAddr;
                            HeaderByte           = C_PeriodicRecord;
                            HandlerState         = SetPropertyForExport;
                        }
                        else{
                            HandlerState = SetPropertyForImport;
                            break;
                        }
                    }
                }
                else{
//                    NoOfRecords = GetStoredData(&PerRecStruct,&GsmTxBuff[200]);
//                    if(NoOfRecords){
//                        RecordSequenceNumber = PerRecStruct.ReadAddr;
//                        HeaderByte           = C_PeriodicRecord;
//                        HandlerState         = SetPropertyForExport;
//                    }
//                    else{
//                        HandlerState = SetPropertyForImport;
//                        break;
//                    }
                    if(PerRecStruct.SaveAddr != PerRecStruct.ReadAddr){
                        RecordSequenceNumber = PerRecStruct.ReadAddr;
                        HeaderByte           = C_PeriodicRecord;
                        HandlerState         = SetPropertyForExport;
                    }
                    else{
                        HandlerState = SetPropertyForImport;
                        break;
                    }
                }
            }
      //}

        case SetPropertyForExport:
            MQTT_TxParameters.TopicTOPublish = &PublishTopic[0];      
            MQTT_TxParameters.TxPayload = &GsmTxBuff[100];                      // Export Payload buff
            MQTT_TxParameters.Settings = 0;
            MQTT_TxParameters.BlockSubScrb = CLEAR;
            MQTT_TxParameters.Txbuff = GsmTxBuff;                               // Actual Buff to send 
            if(HeaderByte > 1){                                                 // If periodic record and Day record it will Load the Header for Data
                HandlerState = LoadPayload;
                GetMeATopicPub(3);                                              // Topic for AsyncData
                break;
            }
            else{
                GetMeATopicPub(4);                                              // Periodic and Day Record Topic
                HandlerState = CheckHeaderResponse;
            }

        case LoadHeader:                                                        // Load Header for Periodic and Day Record
            if(HeaderByte == C_PeriodicRecord){
                PayLoadLen = LoadPeriodicHeader(&GsmTxBuff[100], RecordSequenceNumber);
            }
            else{
//                PayLoadLen = LoadDayHeader(&GsmTxBuff[100], RecordSequenceNumber);
            }
            MQTT_TxParameters.ActualPayloadlen = PayLoadLen;

        case CheckHeaderResponse: 
            SendDataToServer(&MQTT_TxParameters, &Mqtt_Returns);        
            if(Mqtt_Returns.Response == SUCCESS){
                NoOfRecords = GetStoredData(&PerRecStruct,&GsmTxBuff[200]);
                if(NoOfRecords){
                    HandlerState = LoadPayload;
                }
                else{
                    HandlerState = SetPropertyForImport;
                    break;
                }
                    
                //HandlerState = LoadPayload; 
            }
            else if(Mqtt_Returns.Response == C_DataReceived){
                HandlerState =  SetPropertyForReplyGeneration;
                break;
            }
            else if(Mqtt_Returns.Response == C_TimeOutOccured){
                HandlerState = EndUpCommunication;
                break;                
            }
            else{
                break;
            }

        case LoadPayload:
            if(HeaderByte == C_PeriodicRecord){
                PayLoadLen = LoadPerData(&GsmTxBuff[100],&GsmTxBuff[200],NoOfRecords);
            }
            else if(HeaderByte == C_DayRecord){
//                PayLoadLen = LoadDayData(&GsmTxBuff[100],&GsmTxBuff[200],NoOfRecords);
            }
            else if(HeaderByte > 2){
                PayLoadLen = PreparePacketise(HeaderByte,&GsmTxBuff[100], &GsmTxBuff[200]);
                NoOfRecords = 1;
            }
            if(NoOfRecords == 0){                                               // no more record to send
                HandlerState = CheckForComFlag;
                ConnectionFlag = CLEAR;
                break;
            }
            else{
                MQTT_TxParameters.ActualPayloadlen = PayLoadLen;
                HandlerState = CheckPayloadResponse;
            }        

        case CheckPayloadResponse:
            SendDataToServer(&MQTT_TxParameters, &Mqtt_Returns);        
            if(Mqtt_Returns.Response == SUCCESS){               
                if(HeaderByte == C_PeriodicRecord){
                    RecordReturn = AckBlock(&PerRecStruct);                     // For Filling Point 
                    NoOfRecords = GetStoredData(&PerRecStruct,&GsmTxBuff[200]);
                    if(NoOfRecords){
                        HandlerState  = LoadPayload;
                    }
                    else{
                        HandlerState  = CheckForComFlag;
                    }
                    break;
                        
                }
//                else if(HeaderByte == C_DayRecord){
//                    RecordReturn = AckBlock(&DayRecStruct);                     // For Filling Point 
//                    NoOfRecords = GetStoredData(&DayRecStruct,&GsmTxBuff[200]);
//                    if(NoOfRecords){
//                        HandlerState  = LoadPayload;
//                    }
//                    else{
//                        HandlerState  = CheckForComFlag;
//                    }
//                    break;
//                }
                else if(HeaderByte > 1) {
                    if(HeaderByte == C_OperationalStatus){
                        SendModeOfOperationFlag = CLEAR;
                        HandlerState  = CheckForComFlag;
                        break;
                    }
                    else if(HeaderByte == C_HealthStatus){
                        SendHealthStatusToServerFlag = CLEAR;
                        HandlerState  = CheckForComFlag;
                        break;
                    }
                    else{
                        RecordReturn = AckBlock(&AlarmErrorServerfailRespRecStruct);                     // For Filling Point 
                        HandlerState  = CheckForComFlag;
                        break;
                    }
                }         
            }
            else if(Mqtt_Returns.Response == C_DataReceived){
                HandlerState =  SetPropertyForReplyGeneration;
                break;
            }
            else if(Mqtt_Returns.Response == C_TimeOutOccured){
                HandlerState = EndUpCommunication;
                break;                
            }
            else{
                break;
            }

        case SetPropertyForImport:
            MQTT_SubParameters.NeedForSubscription = 0;//NewSubscription;           // For new subscription the topic set 1 or set 0
            MQTT_TxParameters.BlockSubScrb = CLEAR;
            HandlerState = RcvDatafromserver; 

        case RcvDatafromserver:
            GetDataFromServer(&MQTT_SubParameters, &Mqtt_Returns);        
            if(Mqtt_Returns.Response == C_DataReceived){
//                if(SystemMode == C_EmergencyMode){
//                    HandlerState = CheckForComFlag;
//                    AlarmsON[2] = Bit_Set(AlarmsON[2],2);
//                    AlAlarmON  = 1;
//                    SendAlarmStatusFlag = SET;
//                }
//                else {
//                HandlerState = SetPropertyForReplyGeneration;
//                }
               if(!SubscriptionDone){
                    HandlerState = NeedForSubscription;
                    SubscriptionFlag[SubscriptionIndex - 1] = SET;
                    break;
               }
               else{
                   HandlerState = SetPropertyForReplyGeneration;
               }
            }
            else if(Mqtt_Returns.Response == SubscriptionSuccessfully){
                if(!SubscriptionDone){
                    HandlerState = NeedForSubscription;
                    SubscriptionFlag[SubscriptionIndex - 1] = SET;
                    //NewSubscription = 0;
                }
                else{
                    HandlerState = CheckForComFlag;
                }
                break;
            }
            else if(Mqtt_Returns.Response == C_TimeOutOccured){
//                if(!SubscriptionDone){
//                    if(SubscriptionFlag[SubscriptionIndex - 1]){
//                        HandlerState = NeedForSubscription;
//                        break;
//                     }
//                }
//                else{
                HandlerState     = EndUpCommunication;
                break;
//                }
            }
            else{
                if(!SubscriptionDone){
                    if(++SubTimeout > 60){
//                        HandlerState     = EndUpCommunication;
                        HandlerState = NeedForSubscription;
                        SubscriptionFlag[SubscriptionIndex - 1] = SET;
                        break;
                    }
//                    if(SubscriptionFlag[SubscriptionIndex - 1] == 1){
//                        HandlerState = NeedForSubscription;
//                    }
                }
                else{
                    HandlerState = CheckForComFlag;
                }
                break;
            }

        case SetPropertyForReplyGeneration:
            GetMeATopicPub(3);
//            MQTT_TxParameters.TopicTOPublish = &PublishTopic[0];
            MQTT_TxParameters.BlockSubScrb = 2;
            PayLoadLen = AnalyseTheData(&Mqtt_Returns);                         // Analyse the data from server and create the response
            if(PayLoadLen > 2){                                                 // valid msg
                MQTT_TxParameters.ActualPayloadlen = PayLoadLen; 
                HandlerState = CheckReplyResponse;
            }
            else{
//                if(!SubscriptionDone){
//                    HandlerState = SetPropertyForImport;
//                }
//                else{
                HandlerState = CheckForComFlag;
//                }
                break;
            }

        case CheckReplyResponse:
            SendDataToServer(&MQTT_TxParameters, &Mqtt_Returns);
            if(Mqtt_Returns.Response == SUCCESS){               
//                if(!SubscriptionDone){
//                    HandlerState = SetPropertyForImport;
//                }
//                else{
                HandlerState = CheckForComFlag;
//                }
                break;
            }           
            else if(Mqtt_Returns.Response == C_TimeOutOccured){
                HandlerState = EndUpCommunication;
            }
            else{  break;}                                                      

        case EndUpCommunication:
            ReInItMQTTStack();
            Response = 1;                                                        // Close TCP
            break;

        default:
            break;
//
    }
    if(Mqtt_Returns.Response >= 199){
        Response = 100;                                                         // modem reinit
        ReInItMQTTStack();
    }
    else { /* do nothing */ }
    
    return Response;        
}
/* End of HandleMQTTCommunication() */


/* Function PreparePacketise() -  Prepare the Export Packetization for MQTT */
UINT16 PreparePacketise(BYTE HB, BYTE *DestinationBuffer, BYTE *SourceBuffer)
{
	UINT16 PayloadLen = 0;
    UINT16 T16;
    UINT32 T32;
    
    switch(HB){
        case C_AlarmRecord:
            DestinationBuffer[0] = 18;                                          // Message identifier
            Serialize32BitMSB(&DestinationBuffer[1], UnitID);                   // Unit ID 32 bit
            memcpy(&DestinationBuffer[5],&SourceBuffer[4],2);                   // sequence id
            memcpy(&T32,&SourceBuffer[0],4);
            Serialize32BitMSB(&DestinationBuffer[7], T32);                      // Date & time
            DestinationBuffer[11] = 1;                                          // number of alarms
            if((SourceBuffer[6] == AlarmSet)||(SourceBuffer[6] == ServerAlarmSet)){
                DestinationBuffer[12] = 1;                                      // Alarm/Error SET
            }
            else{
                DestinationBuffer[12] = 0;                                      // Alarm/Error RESET
            }
            memcpy(&DestinationBuffer[13],&SourceBuffer[7],2);
            PayloadLen = 15;
            T16 = PocketiseEventSnapshot(&SourceBuffer[9],&DestinationBuffer[15]);
            PayloadLen += T16;
            T16 = CalcCRC(DestinationBuffer,PayloadLen);
            Serialize16BitMSB(&DestinationBuffer[PayloadLen],T16);
            PayloadLen += 2;
            break;
            
        case C_OutputStatus:
            DestinationBuffer[0] = 16;                                          // Message identifier
            Serialize32BitMSB(&DestinationBuffer[1], UnitID);                   // Unit ID 32 bit
            memcpy(&DestinationBuffer[5],&SourceBuffer[4],2);                   // sequence id
            memcpy(&T32,&SourceBuffer[0],4);
            Serialize32BitMSB(&DestinationBuffer[7], T32);                      // Date & time
            DestinationBuffer[11] = 1;                                          // number of Outputs
            if((SourceBuffer[6] == OutPutSet)||(SourceBuffer[6] == ServerOutPutSet)){
                DestinationBuffer[12] = 1;                                      // Outputs SET
            }
            else{
                DestinationBuffer[12] = 0;                                      // Outputs RESET
            }
            DestinationBuffer[13] = SourceBuffer[8];
            PayloadLen = 14;
            #if(C_ApplicationID == 1)
            if((ValveMODE == 0)&&(SourceBuffer[8] == 3)){                                                 // 
                GetMeATopicPub(5);                                          // Periodic and Day Record Topic
                T16 = PocketiseEventSnapshot(&SourceBuffer[9],&DestinationBuffer[14]);
                PayloadLen += 10;
                T16 = CalcCRC(DestinationBuffer,PayloadLen);
                Serialize16BitMSB(&DestinationBuffer[PayloadLen],T16);
                PayloadLen += 2;
            }
            else{
                PayloadLen += PocketiseEventSnapshot(&SourceBuffer[9],&DestinationBuffer[14]);
                T16 = CalcCRC(DestinationBuffer,PayloadLen);
                Serialize16BitMSB(&DestinationBuffer[PayloadLen],T16);
                PayloadLen += 2;
            }
            #endif
            break;
            
            
            
        case C_HealthStatus:
            PayloadLen = CreateHealthReport(DestinationBuffer);
            break;
            
        case C_OperationalStatus:
            DestinationBuffer[0] = 0x13;                                             // RTU Status
            Serialize32BitMSB(&DestinationBuffer[1], UnitID); 
            Serialize16BitMSB(&DestinationBuffer[5], RTUStatusChangeSeqId);
            Serialize32BitMSB(&DestinationBuffer[7], RTUStatusChangeDateTime);
            DestinationBuffer[11] = PrevOperationalStatus;
            Serialize16BitMSB(&DestinationBuffer[12], CalcCRC(DestinationBuffer,12));
            ServerModeSeqNum = CLEAR;
            PayloadLen = 14;
            break;   
            
    }
	return PayloadLen;
}
/* End Function PreparePacketise() */

/* Function PocketiseEventSnapshot() - Creates the user defined snapshot of variables to be captured */
UINT16 PocketiseEventSnapshot(BYTE *SourcePtr,BYTE *DestPtr)
{	BYTE i, j, k,l;
    UINT16 RetVal = 0;
	if(SnapshotDef[0]){															// Analog Parameters
		i = 0;
		do{
			if(Bit_test(SnapshotDef[0], i)){									// Analog Channel was included
				CreateCriticalParamSnap(DestPtr, i);                            // packs Sensor id & metric id
                DestPtr   += 6;
                memcpy(DestPtr,SourcePtr,4);                                    // packs analog values
				SourcePtr += 4;
                DestPtr   += 4;
                RetVal    += 10;
			}
		}while(++i < 8);
	}
	if(SnapshotDef[1]){															// Flow Parameters
		i = 0;
		do{
			if(Bit_test(SnapshotDef[1], i)){									// Digital Channel was included
				CreateCriticalParamSnap(DestPtr, (i+8));                        // packs Sensor id & metric id
                DestPtr += 6;
                memcpy(DestPtr,SourcePtr,8);                                   // packs digital values
				SourcePtr += 8;
                DestPtr   += 8;
                RetVal    += 14;
			}
		}while(++i < 8);
	}
	i = 0;k = 0;																		// RS485 Parameters
	do{
		j = 0;
		do{
			if(Bit_test(SnapshotDef[i + 2], j)){									// Selected RS485 Parameter
                CreateCriticalParamSnap(DestPtr, (((i * 8) + j) + 16));     // packs Sensor id & metric id
                DestPtr   += 6;
                RetVal    += 6;
                if ((RSMetric[k] == 0)||(RSMetric[k] == 0xFFFF))break;      // End of metrics
                else{
                    if(RSMetric[k] == 2){                                   // RF,TF
                        memcpy(DestPtr,SourcePtr,8);                        // packs digital values
                        SourcePtr += 8;
                        DestPtr   += 8;
                        RetVal    += 8;
						if(++j > 7){
							j = 0;
							++i;
						}
                    }
                    else if(RSMetric[k] == 13){                             // POWER
                        memcpy(DestPtr,SourcePtr,44);                       // packs digital values
                        SourcePtr += 44;
                        RetVal    += 44;
                        DestPtr   += 44;
						l = 0;
						do{
							if(++j > 7){
								j = 0;
								++i;
							}
						}while(++l < 11);
                    }
                    else if((RSMetric[k] == 8) || (RSMetric[k] == 16)){     // 16 BIT flag
                        memcpy(DestPtr,SourcePtr,2);                        // packs digital values
                        SourcePtr += 2;
                        RetVal    += 2;
                        DestPtr   += 2;
                    }
                    else if((RSMetric[k] == 9) || (RSMetric[k] == 1)){      // 32 BIT flag
                        memcpy(DestPtr,SourcePtr,4);                        // packs digital values
                        SourcePtr += 4;
                        RetVal    += 4;
                        DestPtr   += 4;
                    }				
                    else if((RSMetric[k] > 15) && (RSMetric[k] < 21)){      // 16 bit flag
                        memcpy(DestPtr,SourcePtr,2);                        // packs digital values
                        SourcePtr += 2;
                        RetVal    += 2;
                        DestPtr   += 2;
                    }
                    else if(RSMetric[k] == 22){                             // 10 byte card id
                        memcpy(DestPtr,SourcePtr,10);                       // packs digital values
                        SourcePtr += 10;
                        RetVal    += 10;
                        DestPtr   += 10;
                    }
                    else if(RSMetric[k] == 23){                             // RF , TF(Double))
                        memcpy(DestPtr,SourcePtr,12);                       // packs digital values
                        SourcePtr += 12;
                        RetVal    += 12;
                        DestPtr   += 12;
						if(++j > 7){
							j = 0;
							++i;
						}
                    }
                    else if(RSMetric[k] == 24){                             // TF Double 
                        memcpy(DestPtr,SourcePtr,8);                        // packs digital values
                        SourcePtr += 8;
                        RetVal    += 8;
                        DestPtr   += 8;
                    }
                    else{                                                   // float
                        memcpy(DestPtr,SourcePtr,4);                        // packs digital values
                        SourcePtr += 4;
                        RetVal    += 4;
                        DestPtr   += 4;
                    }
                }
                k++;
			}			
		}while(++j < 8);
	}while(++i < 6);
    return RetVal;
}
/* End Function PocketiseEventSnapshot() */


/* Function PrepareResponseForCommand() -  For the prepare the packetization for server command routine*/
BYTE PrepareResponseForCommand(BYTE *RawPtrBuf)
{
	BYTE CmdID, TotalParam, OutputID[8], i, T8, AlrmErrStat,OperationMode = 0;
    UINT16_VAL ST16;
	AlrmErrStat = 0;
    
    ST16.byte.HB = RawPtrBuf[7];                                                // Command ID
    ST16.byte.LB = RawPtrBuf[8];
    CmdID = ST16.Val;
    ST16.byte.HB = RawPtrBuf[9];                                                // Total No Of Param
    ST16.byte.LB = RawPtrBuf[10];
    TotalParam = ST16.Val;
    i = 0; T8 = 11;
    do{
        ST16.byte.HB = RawPtrBuf[T8++];                                         // Output Param
        ST16.byte.LB = RawPtrBuf[T8++];
        if((!ST16.Val)||(ST16.Val > 7)) {
            //LogAsyncData(ServerAlarmSet,50023);                                 // Invalid Parameter
            if(!Bit_test(Errors[3],3)){
                Bit_Set(&Errors[3],3);
            }
            else{
                Bit_Clear(&Errors[3],3);
            }
            ServerSeqNums[3][3] = Read_SeqNo;
            AlrmErrStat = 1;
            break;
        }
        OutputID[i] = ST16.Val - 1;
    }while(++i < (TotalParam));
    if(!AlrmErrStat){ 
        if(CmdID == 0x01){
            if(SystemMode != C_ManualMode){
                ST16.byte.HB = RawPtrBuf[11];                                       // Total No Of Param
                ST16.byte.LB = RawPtrBuf[12];  
                OperationMode = ST16.Val;
                if(OperationMode == C_AutoMode){
                    SystemMode = C_AutoMode;
                    ServerModeSeqNum = Read_SeqNo;
                }
                else if(OperationMode == C_ServerMode){
                    SystemMode = C_ServerMode;
                    ServerModeSeqNum = Read_SeqNo;
                }
                else{
                    //LogAsyncData(ServerAlarmSet,50023);                            // Invalid Parameter 
                    if(!Bit_test(Errors[3],4)){
                        Bit_Set(&Errors[3],4);
                    }
                    else{
                        Bit_Clear(&Errors[3],4);
                    }
                    ServerSeqNums[3][4] = Read_SeqNo;
                }
            }
            else{
                if(!Bit_test(Errors[3],5)){
                    Bit_Set(&Errors[3],5);
                }
                else{
                    Bit_Clear(&Errors[3],5);
                }
                ServerSeqNums[3][5] = Read_SeqNo;
            }
        }
        else if((CmdID == 0x02)||(CmdID == 0x03)){
            if(TotalParam < 9){
                if(CmdID == 0x02){                                              // Set the output
                    if(SystemMode == C_ServerMode){
                        i = 0;
                        do{
                            #if(C_ApplicationID == 0)
                            if(Bit_test(RemoteRelayCtrl,OutputID[i])){
                                Bit_Set(&Outputs,OutputID[i]);                  // sever op set
                                LogAsyncData(ServerOutPutSet,(OutputID[i] + 1));
                            }
                            else{
                                //LogAsyncData(ServerAlarmSet,50024);             // Cannot execute due to Process violation
                                if(!Bit_test(Errors[3],6)){
                                    Bit_Set(&Errors[3],6);
                                }
                                else{
                                    Bit_Clear(&Errors[3],6);
                                }
                                ServerSeqNums[3][6] = Read_SeqNo;
                            }
                            #else 
                            if(OutputID[i] == 0/*Pump1OPNum*/){
                                //if(ActivePumpNumber == 0){
                                if(1/*Bit_test(Alarms[0],5)*/){                 // SumpLevel >= PumpStartLevel   
                                    Bit_Set(&ServerOPStat,0/*OutputID[i]*/);          // sever op set
                                    if((AutomationSchemeSelection == C_Scheme1) || (AutomationSchemeSelection == C_Scheme2)){
                                        ServerPumpTriggerFlag = 1;
                                        ServerSetCounter      = 0;
                                        ServerON              = 1;
                                        PrevPump1ServerStat   = Bit_test(OutputStatus,0);
                                        PrevPump2ServerStat   = Bit_test(OutputStatus,1);
                                    }
                                    else{
                                        LogAsyncData(ServerOutPutSet,1);
                                    }
                                }
                                else{
                                    //LogAsyncData(ServerAlarmSet,);        // Cannot execute due to Process violation
                                    if(!Bit_test(Errors[3],6)){
                                        Bit_Set(&Errors[3],6);
                                    }
                                    else{
                                        Bit_Clear(&Errors[3],6);
                                    }
                                    ServerSeqNums[3][6] = Read_SeqNo;
                                }
                                //}
//                                else{
//                                    //LogAsyncData(ServerAlarmSet,);            // Cannot execute due to Process violation
//                                    if(Bit_test(Errors[3],6)){
//                                        Bit_Set(&Errors[3],6);
//                                    }
//                                    else{
//                                        Bit_Clear(&Errors[3],6);
//                                    }
//                                    ServerSeqNums[3][6] = Read_SeqNo;
//                                }
                            }
                            else if(OutputID[i] == 1/*Pump2OPNum*/){
                                //if(ActivePumpNumber == 1){
                                if(1/*Bit_test(Alarms[0],5)*/){                 // SumpLevel >= PumpStartLevel   
                                    Bit_Set(&ServerOPStat,1);          // sever op set
                                    if((AutomationSchemeSelection == C_Scheme1) || (AutomationSchemeSelection == C_Scheme2)){
                                        ServerPumpTriggerFlag = 1;
                                        ServerSetCounter      = 0;
                                        ServerON              = 1;
                                        PrevPump1ServerStat   = Bit_test(OutputStatus,0);
                                        PrevPump2ServerStat   = Bit_test(OutputStatus,1);
                                    
                                    }
                                    else{
                                        LogAsyncData(ServerOutPutSet,2);
                                    }
                                }
                                else{
                                    //LogAsyncData(ServerAlarmSet,);        // Cannot execute due to Process violation
                                    if(!Bit_test(Errors[3],6)){
                                        Bit_Set(&Errors[3],6);
                                    }
                                    else{
                                        Bit_Clear(&Errors[3],6);
                                    }
                                    ServerSeqNums[3][6] = Read_SeqNo;
                                }
                                //}
//                                else{
//                                    //LogAsyncData(ServerAlarmSet,);            // Cannot execute due to Process violation
//                                    if(Bit_test(Errors[3],6)){
//                                        Bit_Set(&Errors[3],6);
//                                    }
//                                    else{
//                                        Bit_Clear(&Errors[3],6);
//                                    }
//                                    ServerSeqNums[3][6] = Read_SeqNo;
//                                }
                            }
                            else if(OutputID[i] == 2/*ValveOpenOPNum*/){
                                if(ValveMODE){ 
                                    if(1/*Bit_test(Alarms[0],4)*/){                     // Level exceeds Valve Start Level
                                        Bit_Set(&ServerOPStat,2);              // sever op set
                                        LogAsyncData(ServerOutPutSet,3);
                                    }
                                    else{
                                        //LogAsyncData(ServerAlarmSet,);            // Cannot execute due to Process violation
                                        if(!Bit_test(Errors[3],6)){
                                            Bit_Set(&Errors[3],6);
                                        }
                                        else{
                                            Bit_Clear(&Errors[3],6);
                                        }
                                        ServerSeqNums[3][6] = Read_SeqNo;
                                    }
                                }
                                else{
                                    if(!Bit_test(Errors[3],6)){
                                        Bit_Set(&Errors[3],6);
                                    }
                                    else{
                                        Bit_Clear(&Errors[3],6);
                                    }
                                    ServerSeqNums[3][6] = Read_SeqNo;
                                }
                            }
//                            else if(OutputID[i] == ValveCloseOPNum){
//                                if(ValveMODE){ 
//                                    if(!Bit_test(Alarms[0],4)){                    // Level fall short of Valve Stop Level
//                                        Bit_Set(&Outputs,OutputID[i]);              // sever op set
//                                        LogAsyncData(ServerOutPutSet,(OutputID[i] + 1));
//                                    }
//                                    else{
//                                        //LogAsyncData(ServerAlarmSet,);            // Cannot execute due to Process violation
//                                        if(Bit_test(Errors[3],6)){
//                                            Bit_Set(&Errors[3],6);
//                                        }
//                                        else{
//                                            Bit_Clear(&Errors[3],6);
//                                        }
//                                        ServerSeqNums[3][6] = Read_SeqNo;
//                                    }
//                                }
//                                else{
//                                    if(Bit_test(Errors[3],6)){
//                                        Bit_Set(&Errors[3],6);
//                                    }
//                                    else{
//                                        Bit_Clear(&Errors[3],6);
//                                    }
//                                    ServerSeqNums[3][6] = Read_SeqNo;
//                                }
//                            }
                            
                            #endif
                        }while(++i < TotalParam);
                    }
                    else{
                        //LogAsyncData(ServerAlarmSet,50026);                   // Could not execute due to mode
                        if(!Bit_test(Errors[3],5)){
                            Bit_Set(&Errors[3],5);
                        }
                        else{
                            Bit_Clear(&Errors[3],5);
                        }
                        ServerSeqNums[3][5] = Read_SeqNo;
                    }
                }
                else if(CmdID == 0x03){                                         // Clear the Output
                    if(SystemMode == C_ServerMode){
                        i = 0;		
                        do{
                            #if(C_ApplicationID == 0)
                            if(Bit_test(RemoteRelayCtrl,OutputID[i])){          
                                Bit_Clear(&Outputs,OutputID[i]);                // server op reset
                                LogAsyncData(ServerOutPutReSet,(OutputID[i] + 1));
                            }
                            else{
                                //LogAsyncData(ServerAlarmSet,50024);           // Cannot execute due to Process violation
                                if(!Bit_test(Errors[3],6)){
                                    Bit_Set(&Errors[3],6);
                                }
                                else{
                                    Bit_Clear(&Errors[3],6);
                                }
                                ServerSeqNums[3][6] = Read_SeqNo;
                            }
                            #else
                            if(OutputID[i] == 0/*Pump1OPNum*/){
                                //if(ActivePumpNumber == 0){
                                if(1/*!Bit_test(Alarms[0],5)*/){                // SumpLevel <= PumpStopLevel  
                                    Bit_Clear(&ServerOPStat,0);        // sever op set
                                    if((AutomationSchemeSelection == C_Scheme1) || (AutomationSchemeSelection == C_Scheme2)){
                                        ServerPumpTriggerFlag = 1;
                                        ServerSetCounter      = 0;
                                        ServerON              = 0;
                                        PrevPump1ServerStat   = Bit_test(OutputStatus,0);
                                        PrevPump2ServerStat   = Bit_test(OutputStatus,1);
                                    
                                    }
                                    else{
                                        LogAsyncData(ServerOutPutReSet,1);
                                    }
                                }
                                else{
                                    //LogAsyncData(ServerAlarmSet,);        // Cannot execute due to Process violation
                                    if(!Bit_test(Errors[3],6)){
                                        Bit_Set(&Errors[3],6);
                                    }
                                    else{
                                        Bit_Clear(&Errors[3],6);
                                    }
                                    ServerSeqNums[3][6] = Read_SeqNo;
                                }
                                //}
//                                else{
//                                    //LogAsyncData(ServerAlarmSet,);            // Cannot execute due to Process violation
//                                    if(Bit_test(Errors[3],6)){
//                                        Bit_Set(&Errors[3],6);
//                                    }
//                                    else{
//                                        Bit_Clear(&Errors[3],6);
//                                    }
//                                    ServerSeqNums[3][6] = Read_SeqNo;
//                                }
                            }
                            else if(OutputID[i] == 1/*Pump2OPNum*/){
                                //if(ActivePumpNumber == 2){
                                if(1/*!Bit_test(Alarms[0],5)*/){                // SumpLevel <= PumpStopLevel  
                                    Bit_Clear(&ServerOPStat,1);        // sever op set
                                    if((AutomationSchemeSelection == C_Scheme1) || (AutomationSchemeSelection == C_Scheme2)){
                                        ServerPumpTriggerFlag = 1;
                                        ServerSetCounter      = 0;
                                        ServerON              = 0;
                                        PrevPump1ServerStat   = Bit_test(OutputStatus,0);
                                        PrevPump2ServerStat   = Bit_test(OutputStatus,1);
                                    
                                    }
                                    else{
                                        LogAsyncData(ServerOutPutReSet,2);
                                    }
                                }
                                else{
                                    //LogAsyncData(ServerAlarmSet,);         // Cannot execute due to Process violation
                                    if(!Bit_test(Errors[3],6)){
                                        Bit_Set(&Errors[3],6);
                                    }
                                    else{
                                        Bit_Clear(&Errors[3],6);
                                    }
                                    ServerSeqNums[3][6] = Read_SeqNo;
                                }
                                //}
//                                else{
//                                    //LogAsyncData(ServerAlarmSet,);            // Cannot execute due to Process violation
//                                    if(Bit_test(Errors[3],6)){
//                                        Bit_Set(&Errors[3],6);
//                                    }
//                                    else{
//                                        Bit_Clear(&Errors[3],6);
//                                    }
//                                    ServerSeqNums[3][6] = Read_SeqNo;
//                                }
                            }
                            else if(OutputID[i] == 2/*ValveOpenOPNum*/){
                                if(ValveMODE){ 
                                    Bit_Clear(&ServerOPStat,2);              // sever op set
                                    LogAsyncData(ServerOutPutReSet,3);
                                }
                                else{
                                    if(!Bit_test(Errors[3],6)){
                                        Bit_Set(&Errors[3],6);
                                    }
                                    else{
                                        Bit_Clear(&Errors[3],6);
                                    }
                                    ServerSeqNums[3][6] = Read_SeqNo;
                                }
                            }
//                            else if(OutputID[i] == ValveCloseOPNum){
//                                if(ValveMODE){ 
//                                    Bit_Clear(&Outputs,OutputID[i]);              // sever op set
//                                    LogAsyncData(ServerOutPutReSet,(OutputID[i] + 1));
//                                }
//                                else{
//                                    if(Bit_test(Errors[3],6)){
//                                        Bit_Set(&Errors[3],6);
//                                    }
//                                    else{
//                                        Bit_Clear(&Errors[3],6);
//                                    }
//                                    ServerSeqNums[3][6] = Read_SeqNo;
//                                }
//                            }
                            #endif
                        }while(++i < TotalParam);
                    }
                    else{
                        //LogAsyncData(ServerAlarmSet,50026);                    // Could not execute due to mode
                        if(!Bit_test(Errors[3],5)){                               
                            Bit_Set(&Errors[3],5);
                        }
                        else{
                            Bit_Clear(&Errors[3],5);
                        }
                        ServerSeqNums[3][5] = Read_SeqNo;
                    }
                }
            }
            else {
                //LogAsyncData(ServerAlarmSet,50023);                            // Invalid Parameter
                if(!Bit_test(Errors[3],2)){
                    Bit_Set(&Errors[3],2);
                }
                else{
                    Bit_Clear(&Errors[3],2);
                }
                ServerSeqNums[3][2] = Read_SeqNo;
            }
        }
        else {
            //LogAsyncData(ServerAlarmSet,50025);                                // Invalid Server Cmd 
            if(!Bit_test(Errors[3],4)){
                Bit_Set(&Errors[3],4);
            }
            else{
                Bit_Clear(&Errors[3],4);
            }
            ServerSeqNums[3][4] = Read_SeqNo;
        }
    }
    return 0;
}
/* End Function PrepareResponseForCommand() */


/* Function  DisplayModemResText() - it is used to display the response return from the modem *       
 void DisplayModemResText()        
 {     
     BYTE *StringToDisp = 0, Buf[16], i ;
     
     PrtCmd(LineAddr[0]);
     i = CurStat;
     do{
         if(++i > 6)i = 0;
         if(Bit_test(ModemReturn.StatusFlags.Val,i)) {
             CurStat = i;
             break;
         }
     }while(i != CurStat);
     if(GSMEntryState == C_Open_Modem){
         switch(CurStat)
         {
             case 0:
                 StringToDisp = (BYTE*)" Modem is Fault ";
                 break;
             case 1:
                 StringToDisp = (BYTE*)"  SIM NOT FOUND ";
                 break;
             case 2:
                 StringToDisp = (BYTE*)"SIM NETWORK FAIL";
                 break;
             case 3:
                 StringToDisp = (BYTE*)"    CME ERROR   ";
                 break;
             case 4:
                 StringToDisp = (BYTE*)"   MODEM ERROR  ";
                 break;
             case 5:
                 StringToDisp = (BYTE*)"NETWORK REG FAIL";
                 break;
             case 6:
                 StringToDisp = (BYTE*)"NetworkSearching";
                 break;
             default:
                 break;                 
         }
     }
     else{
         switch(CurStat)
         {
             case 0:
                 StringToDisp = (BYTE*)" Modem is Fault ";
                 break;
             case 1:
                 StringToDisp = (BYTE*)" Connection Fail";
                 break;
             case 2:
                 StringToDisp = (BYTE*)"SIM NETWORK FAIL";
                 break;
             case 3:
                 StringToDisp = (BYTE*)" Clock Received ";
                 break;
             case 4:
                 StringToDisp = (BYTE*)"NetworkActivated";
                 break;
             case 5:
                 StringToDisp = (BYTE*)"NETWORK REG FAIL";
                 break;
             case 6:
                 StringToDisp = (BYTE*)"SIM REG Success";
                 break;
             default:
                 break;                 
         }      
     }     
     i = 0;
     do{
         Buf[i] = *StringToDisp++;
         PrtChr(Buf[i]);
     }while(++i < 16);     
 }
 * End Function  DisplayModemResText()*
 
 * Function DisplayMQTTResText() - Display the Mqtt status to the user screen *
 void DisplayMQTTResText()
{   
     BYTE *StringToDisp = 0, Buf[16], i ;
     
     PrtCmd(LineAddr[1]);
 
     switch(Mqtt_Returns.Response)
     {
         case 20:
             StringToDisp = (BYTE*)"ConnetSuccessful";
             break;
         case 21:
             StringToDisp = (BYTE*)"PubSuccessfully";
             break;
         case 22:
             StringToDisp = (BYTE*)"SubscribedMsage";
             break;
         case 23:
             StringToDisp = (BYTE*)"SubSuccessfully";
             break;
         case 199:
             StringToDisp = (BYTE*)"MqttError";
             break;
         case 200:
             StringToDisp = (BYTE*)"ConnectPktLenErr";
             break;
         case 201:
             StringToDisp = (BYTE*)"ConnectingError";
             break;
         case 202:
             StringToDisp = (BYTE*)"PubPktLenError";
             break;
         case 203:
             StringToDisp = (BYTE*)"SubPktLrnError";
             break;
         case 205:
             StringToDisp = (BYTE*)"InvalidCmdFrmSer";
             break;
         case 206:
             StringToDisp = (BYTE*)"ConnectionClose";
             break;
         case 250:
             StringToDisp = (BYTE*)"C_InvalidState";
         default:
             break;                 
     }    
     i = 0;
     do{
         Buf[i] = *StringToDisp++;
         PrtChr(Buf[i]);
     }while(++i < 16);          
     
 }   
 * End Function DisplayMQTTResText() */
 
  
 /* Function HandleCommunication - Handle the communication sequence */
 void HandleCommunication(void)
 {
    ModemNetwork = CLEAR;
    switch(ModemStatus1){
        case InitModemState:                                                // Power on the modem
            EnableUART();
            PowerWaitingState = 0;
            GSMResetCounter   = 0;
            SMSTimeOutFlag    = 0;
            ModemStatus1 = WaitForTheStatus1;
        case WaitForTheStatus1:                                             // waiting for power on
            if(PowerOnModem()){
                PowerWaitingState = 0;
                ModemStatus1 = ModemCommState;
                GSMEntryState = C_Open_Modem;
                ModemOnFLAG   = SET;
            }
            else break;
        case ModemCommState:
            HandleModemCommunication();
            if((!GSMCommunicateFlag) && (!SMSFlag)){

            }
            else break;
        case PowerDown:                                                     // Disable the modem power when communication is done
            ComTime = TimeTakenForLastCom;
            TimeTakenForLastCom = CLEAR;
            GSMConnTime         =  CLEAR;
            GPRSConnTime        = CLEAR;
            DisableUART();
            ModemOnFLAG         = CLEAR;
            ModemStatus1        = WaitForTheStatus2;
        case WaitForTheStatus2:
            if(PowerOFFModem()){
                ModemStatus1 = InitModemState;
                GSMEntryState = C_Open_Modem;
            }
            break;
        default:
            break;
    }     
 }
 /* End Function HandleCommunication() */
 
 /* Function Load_GPRSParam() - Load the gprs credential to load the gprs */
 void Load_GPRSParam()
 {
     BYTE i, j, ServPart[4];
     UINT16 T16, StAddr;
     
    GPRS_Credentials.UsrConfig.bits.DomainNameServer = CLEAR;
     
    if(Bit_test(SystemSettings,5)){
        T16 = 0x878;
    }
    else T16 = 0x874;
    ServPart[0] = Read_Ext_EEPB(T16++);
    ServPart[1] = Read_Ext_EEPB(T16++);
    ServPart[2] = Read_Ext_EEPB(T16++);
    ServPart[3] = Read_Ext_EEPB(T16++);
    
    sprintf((char*)OpenGprsCredential.ServerAddr, (C_Ch)"%d.%d.%d.%d", ServPart[0],ServPart[1],ServPart[2],ServPart[3]);
    
    if(Bit_test(SystemSettings,5)){
        T16 = 0x880;
    }
    else T16 = 0x87c;

    OpenGprsCredential.ServerPort = Read_Ext_EEPW(T16);
   
    T16 = 0x930;
    i = 0;
    do{
        OpenGprsCredential.AccessPointName[i] = Read_Ext_EEPB(T16++);
    }while(++i < 16);
    OpenGprsCredential.AccessPointName[15] = 0;
    
    i = 0; MaxPhNos = 0;
    do
    {
        j = 0; 
        StAddr = 0x890 +(i*16);        
        do{
            PhoneNo[i][j] = Read_Ext_EEPB(StAddr++);            
        }while(++j < 13);
        if((PhoneNo[i][0] == 0)||(PhoneNo[i][0] == 0x20)) break;
        MaxPhNos++;
        PhoneNo[i][13] = 0;
    }while(++i < 10);   
    
 }
 /* End Function Load_GPRSParam() */
 
/* Function LoadNISTServerParam() -  To Load the */ 
void LoadNISTServerParam(void)
 {
    GPRS_Credentials.UsrConfig.bits.DomainNameServer = 1;                   //nist time testing variable
    GPRS_Credentials.UsrConfig.bits.ServerTimeRequest = SET;
    GPRS_Credentials.TimeUpdateData = TimeTempBuffer;
    UpdateTimefromServer = SET;
    OpenGprsCredential.ServerAddr[0] = 't';
    OpenGprsCredential.ServerAddr[1] = 'i';
    OpenGprsCredential.ServerAddr[2] = 'm';
    OpenGprsCredential.ServerAddr[3] = 'e';
    OpenGprsCredential.ServerAddr[4] = '.';
    OpenGprsCredential.ServerAddr[5] = 'n';
    OpenGprsCredential.ServerAddr[6] = 'i';
    OpenGprsCredential.ServerAddr[7] = 's';
    OpenGprsCredential.ServerAddr[8] = 't';
    OpenGprsCredential.ServerAddr[9] = '.';
    OpenGprsCredential.ServerAddr[10] = 'g';
    OpenGprsCredential.ServerAddr[11] = 'o';
    OpenGprsCredential.ServerAddr[12] = 'v';
    OpenGprsCredential.ServerAddr[13] = 0;
    OpenGprsCredential.ServerPort = 13;   
}
/* End Function LoadNISTServerParam() */

/* Function UpdateTotalFlow() - Update the TF stored in the good record */
void UpdateTotalFlow(BYTE RecordRtrn)
{
    BYTE i, Cnt, j;
    UINT32 Address;
//    UINT32_VAL ST32;
    i       = 0;
    if(RecordRtrn){
        Cnt     = DigFlowCount + AnFlowCount;
        j       = Cnt;
        Address = TFRecStruct.SaveAddr;   
        if(Cnt){
            while(j){
                if(i < Cnt){
                    Address     += 4;                                               // Skip datatime
                    TF[i]        = Read_Ext_EEPDW(Address);                         // TF
                    Address     += 4;                                               
                    TFDec[i]     = Read_Ext_EEPDW(Address);                         // TFDEC
                    //Address     += 4;       
                }
                else{
                    TF[i]    = 0;
                    TFDec[i] = 0;
                }
                i++;
                j--;
            }
        }
        else{
            do{
                TF[i]    = 0;
                TFDec[i] = 0;
            }while(++i < 8);
        }
        TFRecStruct.SaveAddr += TFRecStruct.RecSize;
        if(TFRecStruct.SaveAddr >= TFRecStruct.EndAddr) TFRecStruct.SaveAddr = TFRecStruct.StartAddr;
    }
    else {
        do{
            TF[i]    = 0;
            TFDec[i] = 0;
        }while(++i < 8);
    }
    
    #if (C_ApplicationID == 1)
    PumpRunningMinutes = (UINT16)TF[0];
    PrevResetDay       = (BYTE)TFDec[0];
    #endif
}
/*End Function UpdateTotalFlow()*/

/* Function ModemDiag() - Sends and Receive the Data to/from modem */
void ModemDiag()
{
    BYTE Flag, Mode, Data[32], Index, i, UpdateDisplay;
    Index = 0; 
    EnableUART();
    
    PrevDate = 32;
    Delay_ms(1000);
    UpdateDisplay = 1;
    Data[0] = 'A';
    Data[1] = 'T';
    Data[2] = '+';
    Data[3] = 'C';
    Data[4] = 'T';
    Data[5] = 'Z';
    Data[6] = 'U';
    Data[7] = '=';
    Data[8] = '3';
    Data[9] = 32;
    i = 10;
    do{
        Data[i] = 'A';
        GPRS_Credentials.RcvDataBuffer[i] = 0;
    }while(++i < 32);
    Data[16] = Data[32] = 0;
    Mode = 1;
    Flag = 1;
    while(Flag){
        if(Mode){
            if(KeyIn){
                KeyIn = 0;
                if(KeyPressed == UpKey){
                    if(++Data[Index] > 126)Data[Index] = 126;
                    UpdateDisplay = 1;
                }
                else if(KeyPressed == DwnKey){
                    if(--Data[Index] < 32)Data[Index] = 32;
                    UpdateDisplay = 1;
                }
                else if(KeyPressed == PKey){
                    if(++Index >= 32)Index = 0;
                }
                else if(KeyPressed == DKey){
                    Flag = 0;
                }
                else if(KeyPressed == ExtDwnKey){
                    Data[Index] = 32;
                }
                else if(KeyPressed == ExtPKey){
//                    memcpy(&Data[16],&Data[17],15);
//                    memcpy(&Data[31],&Data[33],15);
//                    memcpy(&Data[46],&Data[49],15);
                    i = 0;
                    do{
                        if(Data[i] == 32){
                            break;
                        }
                    }while(++i < 32);
                    Data[i++] = '\r';
                    Data[i++] = '\n';
                    Data[i++] = 0;
                    while(1){
                        if(HalfASecondFlag){
                            HalfASecondFlag = 0;
                            if(PowerOnModem()){
                                break;
                            }
                        }
                    }
                    GPRS_Credentials.RcvCount = 0;
                    SendText_UART1_24Series(Data);
                    Delay_ms(1000);
                    Delay_ms(1000);
                    PrtCmd(0x80);
                    i = 0;
                    do{
                        PrtChr(GPRS_Credentials.RcvDataBuffer[i]);
                        if(i == 15)PrtCmd(0xc0);
                    }while(++i < 32);
                    Delay_ms(1000);
                    Delay_ms(1000);
                    Mode = 0;
                    Flag = CLEAR;
                    
                }
            }
            if(UpdateDisplay){
                UpdateDisplay = 0;
                PrtCmd(LineAddr[0]);
                i = 0; 
                do{
                    PrtChr(Data[i]);                    
                    if(i == 15) PrtCmd(LineAddr[1]);
                }while(++i < 32);
            }
        }
        else{
            if(KeyIn){
                KeyIn = 0;
                if(KeyPressed == ExtPKey){
                    Mode = 0;
                }
                else if(KeyPressed == DKey){
                    Flag = 0;
                } 
            }
            if(Refresh_1sFlag){
                Refresh_1sFlag = 0;
                PrtCmd(0x80);
                i = 0;
                do{
                    PrtChr(GPRS_Credentials.RcvDataBuffer[i]);
                    if(i == 15)PrtCmd(0xc0);
                }while(++i < 32);
            }
        }
    }
    GSMCommunicateFlag = 1;
}
/* END Function ModemDiag() */


///**/
//void RFID(void)
//{
//    BYTE Data;
//  RS485_Enable = 0;
//  Delay_ms(1000);
//  RS485_Enable = 1;
//  Delay_ms(1000);
//  RS485RcvCount = 0;
//  
//  
//  RS485RcvBuf[0] = (TModeReg << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] = (0x8D );//<< 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);// Tauto=1; f(Timer) = 6.78MHz/TPreScaler
//  RS485RcvCount = 0;
//  RS485RcvBuf[0] = (TPrescalerReg << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] = (0x3E);// << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);
//  RS485RcvCount = 0;
//  RS485RcvBuf[0] = (TReloadRegL << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] = (30 );//<< 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);
//  RS485RcvCount = 0;
//  RS485RcvBuf[0] = (TReloadRegH << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] = 0;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);
//  RS485RcvCount = 0;
//  RS485RcvBuf[0] = (TxAutoReg << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] = (0x40);// << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);
//  RS485RcvCount = 0;
//  RS485RcvBuf[0] = (ModeReg << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] = (0x3D);// << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);
//  
//  /*RS485RcvCount = 0;
//  RS485RcvBuf[0] = (TxControlReg << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] = (0x03 << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);
//  */RS485RcvCount = 0;
//  RS485RcvBuf[0] = ((TxControlReg << 1 ) & 0x7e) | 0x80;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  Delay_ms(200);
//  
//  while(!(RS485RcvCount > 0));
//  RS485RcvBuf[0] |= 0x03; 
//  Data = (RS485RcvBuf[0] );//<< 1 ) & 0x7e;
//  
//  RS485RcvCount = 0;
//  RS485RcvBuf[0] = (TxControlReg << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  RS485RcvCount = 0;
//  RS485RcvBuf[0] = (Data );//<< 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  while(!(RS485RcvCount > 0));
//  
//  
//  //RS485RcvBuf[0] = (0x03 << 1 ) & 0x7e;
//  SendData_UART2_24Series(RS485RcvBuf, 1);
//  
//  
//  
//  
//  
//  
//  
//  /**
//  writeToRegister(TPrescalerReg, 0x3E);  // TModeReg[3..0] + TPrescalerReg 
//  delay_ms(20); 
//  writeToRegister(TReloadRegL, 30); 
//  delay_ms(20); 
//  writeToRegister(TReloadRegH, 0); 
//  delay_ms(20); 
//  writeToRegister(TxAutoReg, 0x40);      // 100%ASK 
//  delay_ms(20); 
//  writeToRegister(ModeReg, 0x3D);        // CRC initial value 0x6363 
//  delay_ms(20); 
// //writeToRegister(TxControlReg, 0x82);      
//  delay_ms(20); 
// setBitMask(TxControlReg, 0x03);        // Turn antenna on. 
//    
//    */
//}


/* Function LogAsyncDatas() - Stores the async records *
void LogAsyncDatas(BYTE EventNature, BYTE *PTR, BYTE Length, BYTE MetricNumber, UINT16 EventNumber)
{
    BYTE Buffer[30];
    Serialize32Bit(Buffer,MakeDate32(&DateTime));
    Buffer[4] = EventNature;
    Serialize16Bit(&Buffer[5],EventNumber);
    Serialize16Bit(&Buffer[7],MetricNumber);
    memcpy(&Buffer[9], (BYTE *)&Value,Length);
    // Buffer ready to store, T16 has total length
    SaveRecord(C_AlarmRecord, &AlarmErrorServerfailRespRecStruct, &TFRecStruct, Buffer);        //Save the record in EEPROM
}
 END Function LogAsyncDatas() */

#if (C_ApplicationID == 1)



void UpdateDigital(void)
{
    // Low Level Switch IP
    if(Bit_test(Inputs,LevelLowIPNum))LevelSwitchLowIP = CLEAR;
    else LevelSwitchLowIP = SET;
    
    // High Level Switch IP
    if(Bit_test(Inputs,LevelHighIPNum))LevelSwitchHighIP = CLEAR;
    else LevelSwitchHighIP = SET;
    
    // Pump1 FeedBack IP
    if(Bit_test(Inputs,Pump1FdBkIPNum))Pump1FeedBackIP = CLEAR;
    else Pump1FeedBackIP = SET;
    
    // Pump2 FeedBack IP
    if(Bit_test(Inputs,Pump2FdBkIPNum))Pump2FeedBackIP = CLEAR;
    else Pump2FeedBackIP = SET;
    
    // Valve Open FeedBack IP
    if(Bit_test(Inputs,ValveOpenFdBkIPNum))ValveOpenFeedbackIP = CLEAR;
    else ValveOpenFeedbackIP = SET;
    
    // Valve Close FeedBack IP
    if(Bit_test(Inputs,ValveCloseFdBkIPNum))ValveCloseFeedbackIP = CLEAR;
    else ValveCloseFeedbackIP = SET;
    
    // Auto/Manual Switch IP
    if(!Bit_test(Inputs,AutoManualSWIPNum))AutoManualIP = SET;
    else AutoManualIP = CLEAR;
    
    // AC Input status
    if(!Bit_test(Inputs,ACSinglePhasePreventerIPNum))ACVoltageStatus = SET;
    else ACVoltageStatus = CLEAR;
    
}



/* Function CheckSP() - Checks Analog, Flow setpoints and sets alarm bits */
void CheckSP(void)
{
    BYTE i, j, T8;
    
    // Update Application Specific variables
    SumpLevel      = Analog[SumpLevelCHIndex];
    ACVoltage      = Analog[ACVoltageCHIndex];
    BatteryVoltage = Analog[BatVoltageCHIndex];
    
    // Update Mode
    if(AutoManualIP == 0){                                                      // Manual selector switch input
        SystemMode        = C_ManualMode;
        ServerModeTimeoutCounter = CLEAR;
    }
    else{
        if(SystemMode != C_ServerMode){
            SystemMode = C_AutoMode; 
            ServerModeTimeoutCounter = CLEAR;
        }
        else{
            if(++ServerModeTimeoutCounter >= C_ServerModeTimeout){
                SystemMode = C_AutoMode; 
                ServerModeTimeoutCounter = CLEAR;
            }
        }
    }
    
    // Modes of Operation
    if(!SendModeOfOperationFlag){
        if(SystemMode != PrevOperationalStatus){
            PrevOperationalStatus   = SystemMode;
            RTUStatusChangeDateTime = MakeDate32(&DateTime);
            RTUStatusChangeSeqId    = ServerModeSeqNum;
            SendModeOfOperationFlag = SET;
        }
    }
    
    
    // Reset the parameter for mode change
    if(SystemMode != PrevMode){
        ServerValveTrigger      = CLEAR;
        ServerOPStat            = OutputStatus;
        PrevServerOPStat        = ServerOPStat;
        ModeChangeParamReset    = SET;
        PrevMode                = SystemMode;
        ValveOpenCloseCounter    = CLEAR;
        CheckLevel               = SET;                                         // Go back to level check
        PumpOnDelayCounter       = CLEAR;
    } 
    
    // AC Voltage Check
    if(ACVoltage <= ACLowSetPoint){                                             // AC Voltage fall short of Low setpoint
        //if(ACVoltHysteresisFlag == 0){                                          // Hysteresis check (to avoid jitter)
            Bit_Set(&Alarms[0],6);                                              // Setting alarm bits
        //    ACVoltHysteresisFlag = SET;
            //ACVoltageStatus      = CLEAR;
        //}
        //else{                                                                   // Do nothing

        //}
    }
    else if(ACVoltage >= ACNominalPoint){                                       // AC voltage exceeds exceeds high setpoint
        //if(ACVoltHysteresisFlag == 1){                                          // Hysteresis check (to avoid jitter)
            Bit_Clear(&Alarms[0],6);                                            // Clearing alarm bits
        //    ACVoltHysteresisFlag = CLEAR;
            //ACVoltageStatus      = SET;
        //}
        //else{                                                                   // Do nothing
        //    if(FirstAfterPowerOn)ACVoltHysteresisFlag = SET;
        //}
    }
    else{                                                                       // Do nothing                                                             

    }
    
	// 3-Phase input check
	if(!ACVoltageStatus){
		Bit_Set(&Alarms[1],4);													// Setting alarm bits
	}
	else{
		Bit_Clear(&Alarms[1],4);												// Clearing alarm bits
	}
	
    // Battery LOW Set points check
    if(BatteryVoltage <= BatLowSetPoint){                                       // Battery Voltage fall short of LOW setpoint
        //if(BatVoltLowHysteresisFlag == 0){                                         // Hysteresis check (to avoid jitter)
            Bit_Set(&Alarms[1],1);                                              // Setting alarm bits
       //     BatVoltLowHysteresisFlag = SET;
       // }
       // else{                                                                   // Do nothing

       // }
    }
    else if(BatteryVoltage >= BatLNominalPoint){                                 // Battery voltage exceeds exceeds  high setpoint
        //if(BatVoltLowHysteresisFlag == 1){                                         // Hysteresis check (to avoid jitter)
            Bit_Clear(&Alarms[1],1);                                            // Clearing alarm bits
        //    BatVoltLowHysteresisFlag = CLEAR;
        //}
        //else{                                                                   // Do nothing
        //    if(FirstAfterPowerOn)BatVoltLowHysteresisFlag = SET;
        //}
    }
    else{                                                                       // Do nothing                                                             
        
    }
    
    // Battery High Set points check
    if(BatteryVoltage >= BatHighSetPoint){                                      // Battery Voltage exceeds  high setpoint
       // if(BatVoltHighHysteresisFlag == 0){                                     // Hysteresis check (to avoid jitter)
            Bit_Set(&Alarms[1],2);                                              // Setting alarm bits
        //    BatVoltHighHysteresisFlag = SET;
        //}
        //else{                                                                   // Do nothing

        //}
    }
    else if(BatteryVoltage <= BatHNominalPoint){                              // Battery voltage fall short of high setpoint
       // if(BatVoltHighHysteresisFlag == 1){                                     // Hysteresis check (to avoid jitter)
            Bit_Clear(&Alarms[1],2);                                            // Clearing alarm bits
        //    BatVoltHighHysteresisFlag = CLEAR;
        //}
        //else{                                                                   // Do nothing
        //    if(FirstAfterPowerOn)BatVoltHighHysteresisFlag = SET;
        //}
    }
    else{                                                                       // Do nothing                                                             
        
    }
    
    // Check Pump run during outside time window
    if((Bit_test(Outputs,Pump1OPNum))||(Bit_test(Outputs,Pump2OPNum)) || (ManualModePumpStat)){
        if(TimeSlotStatus == 0){
            Bit_Set(&Alarms[1],0); 
        }
        else{
            Bit_Clear(&Alarms[1],0); 
        }
    }
    
    // Pump Time slot check
    TimeSlotStatus = CLEAR;
    i = 0;
    do{
        if(CheckPumpTiming(PumpStartWindow[i],PumpStopWindow[i])){              // Assigned time slot 
            TimeSlotStatus = SET;
        }
        else{                                                                   // Do nothing
            
        }
    }while(++i < 4);
    
    // Pump Run hour check point
    if(PumpRunningMinutes >= PumpTotalRunMinutes){                        // Total run time exceeds the programmed value
        PumpRunTimeExceeds = SET;
        if(PumpRunningMinutes > PumpTotalRunMinutes)Bit_Set(&Alarms[0],7);
        else Bit_Clear(&Alarms[0],7);
    }
    else{
        PumpRunTimeExceeds = CLEAR;
        Bit_Clear(&Alarms[0],7);
    }
    
    
    
    
    // Level Setpoint check
    if(LevelType == 0){                                                         // Level Sensor Based
        // Alarm Setpoint check
        // High Alarm Setpoint check
        if(SumpLevel >= ANSPHH[0]){                                             // Level exceeds high high setpoint
            //if(LevelHighAlarmHysteresisFlag == 0){                              // Hysteresis check (to avoid jitter)
                Bit_Set(&Alarms[0],3);                                          // Setting alarm bits
            //    LevelHighAlarmHysteresisFlag = SET;
            //}
            //else{                                                               // Do nothing
                
           // }
        }
        else if(SumpLevel <= ANSPH[0]){                                         // Level fall short of high setpoint
            //if(LevelHighAlarmHysteresisFlag == 1){                              // Hysteresis check (to avoid jitter)
                Bit_Clear(&Alarms[0],3);                                        // Clearing alarm bits
            //    LevelHighAlarmHysteresisFlag = CLEAR;
            //}
            //else{                                                               // Do nothing
            //    if(FirstAfterPowerOn)LevelHighAlarmHysteresisFlag = SET;
            //}
        }
        else{                                                                   // Do nothing                                                             
            
        }
      
        // Low Alarm Setpoint check
        if(SumpLevel <= ANSPLL[0]){                                             // Level fall short of low low setpoint
            //if(LevelLowAlarmHysteresisFlag == 0){                               // Hysteresis check (to avoid jitter)
                Bit_Set(&Alarms[0],2);                                          // Setting alarm bits
            //    LevelLowAlarmHysteresisFlag = SET;
            //}
            //else{                                                               // Do nothing
                
            //}
        }
        else if(SumpLevel >= ANSPL[0]){                                         // Level Exceeds low setpoint
            //if(LevelLowAlarmHysteresisFlag == 1){                               // Hysteresis check (to avoid jitter)
                Bit_Clear(&Alarms[0],2);                                        // Clearing alarm bits
//                LevelLowAlarmHysteresisFlag = CLEAR;
            //}
            //else{                                                               // Do nothing
            //    if(FirstAfterPowerOn)LevelLowAlarmHysteresisFlag = SET;
            //}
        }
        else{                                                                   // Do nothing                                                             
            
        }
        
        // High  Setpoint check
        if(SumpLevel >= ANSPH[0]){                                              // Level exceeds high setpoint
            //if(LevelHighHysteresisFlag == 0){                                   // Hysteresis check (to avoid jitter)
                Bit_Set(&Alarms[0],1);                                          // Setting alarm bits
            //    LevelHighHysteresisFlag = SET;
            //}
            //else{                                                               // Do nothing
                
            //}
        }
        else if(SumpLevel <= ValveOpenLevel){                                   // Level fall short of valve open Level setpoint
            //if(LevelHighHysteresisFlag == 1){                                   // Hysteresis check (to avoid jitter)
                Bit_Clear(&Alarms[0],1);                                        // Clearing alarm bits
            //    LevelHighHysteresisFlag = CLEAR;
            //}
            //else{                                                               // Do nothing
            //    if(FirstAfterPowerOn)LevelHighHysteresisFlag = SET;
            //}
        }
        else{                                                                   // Do nothing                                                             
            
        }
        
        // Low Setpoint check
        if(SumpLevel <= ANSPL[0]){                                              // Level fall short of low setpoint
            //if(LevelLowHysteresisFlag == 0){                                    // Hysteresis check (to avoid jitter)
                Bit_Set(&Alarms[0],0);                                          // Setting alarm bits
            //    LevelLowHysteresisFlag = SET;
            //}
           // else{                                                               // Do nothing
                
            //}
        }
        else if(SumpLevel >= PumpStartLevel){                                   // Level Exceeds Pump Start Level setpoint
            //if(LevelLowHysteresisFlag == 1){                                    // Hysteresis check (to avoid jitter)
                Bit_Clear(&Alarms[0],0);                                        // Clearing alarm bits
            //    LevelLowHysteresisFlag = CLEAR;
            //}
            //else{                                                               // Do nothing
            //    if(FirstAfterPowerOn)LevelLowHysteresisFlag = SET;
            //}
        }
        else{                                                                   // Do nothing                                                             
            
        }
        
        // Pump Set points check
        if(SumpLevel >= PumpStartLevel){                                        // Level exceeds Pump Start Level
            //if(PumpHysteresisFlag == 0){                                        // Hysteresis check (to avoid jitter)
                LevelIsPakkaToOperatePump  = SET;                                           
            //    PumpHysteresisFlag         = SET;
                Bit_Set(&Alarms[0],5);
            //}
            //else{                                                               // Do nothing
                
            //}
        }
        else if(SumpLevel <= PumpStopLevel){                                    // Level fall short of Pump Stop Level
            //if(PumpHysteresisFlag == 1){                                        // Hysteresis check (to avoid jitter)
                LevelIsPakkaToOperatePump  = CLEAR;                                         
            //    PumpHysteresisFlag         = CLEAR;
                Bit_Clear(&Alarms[0],5);
            //}
            //else{                                                               // Do nothing
            //    if(FirstAfterPowerOn)PumpHysteresisFlag         = SET;
            //}
        }
        else{                                                                   // Do nothing                                                             
            if(FirstAfterPowerOn || ModeChangeParamReset){
                LevelIsPakkaToOperatePump  = SET;                                           
//                PumpHysteresisFlag         = SET;
                Bit_Set(&Alarms[0],5);
            }
        }
        
        // Valve Set points check
        if(SumpLevel <= ValveOpenLevel){                                        // Level exceeds Valve Start Level
            if(ValveHysteresisFlag == 0){                                       // Hysteresis check (to avoid jitter)
                LevelIsPakkaToOpenValve    = SET;  
                LevelIsPakkaToCloseValve   = CLEAR;
                ValveHysteresisFlag        = SET;
                Bit_Set(&Alarms[0],4);
            }
            else{                                                               // Do nothing
                if(ModeChangeParamReset)ValveHysteresisFlag        = CLEAR;
            }
        }
        else if(SumpLevel >= ValveCloseLevel){                                  // Level fall short of Valve Stop Level
            if(ValveHysteresisFlag == 1){                                       // Hysteresis check (to avoid jitter)
                LevelIsPakkaToCloseValve   = SET;
                LevelIsPakkaToOpenValve    = CLEAR; 
                ValveHysteresisFlag        = CLEAR;
                Bit_Clear(&Alarms[0],4);
            }
            else{                                                               // Do nothing
                if(FirstAfterPowerOn || ModeChangeParamReset)ValveHysteresisFlag        = SET;
            }
        }
        else{                                                                   // Do nothing                                                             
             if(FirstAfterPowerOn || ModeChangeParamReset){
                LevelIsPakkaToOpenValve    = SET;   
                LevelIsPakkaToCloseValve   = CLEAR;
                ValveHysteresisFlag        = SET;
                ValvePresentStat           = CLEAR;
                Bit_Set(&Alarms[0],4);
             }
        }
        
    }
    else{                                                                       // Level Switch Based
        // Alarm Setpoint check
        if(LevelSwitchLowIP){                                                   // Level low hit
            if(LevelSwitchHysteresisFlag == 0){                                 // Hysteresis check (to avoid jitter)
                Bit_Set(&Alarms[0],0);                                          // Low set point alarm
                Bit_Clear(&Alarms[0],1);
                LevelIsPakkaToOpenValve    = SET;                               // Ready to operate valve
                LevelIsPakkaToCloseValve   = CLEAR;
                LevelIsPakkaToOperatePump  = CLEAR; 
                LevelSwitchHysteresisFlag  = SET;
            }
            else{
                if(ModeChangeParamReset)LevelSwitchHysteresisFlag = 0;
            }
        }
        else if(LevelSwitchHighIP){                                             // Level high hit
            if(LevelSwitchHysteresisFlag == 1){                                 // Hysteresis check (to avoid jitter)
                Bit_Set(&Alarms[0],1);                                           // High set point alarm
                Bit_Clear(&Alarms[0],0);  
                LevelIsPakkaToOperatePump  = SET;                               // Ready to operate pump
                LevelIsPakkaToCloseValve   = SET;
                LevelIsPakkaToOpenValve    = CLEAR; 
                LevelSwitchHysteresisFlag  = CLEAR;
            }
            else{
                if(FirstAfterPowerOn || ModeChangeParamReset)LevelSwitchHysteresisFlag  = SET;
            }
        }
        else{                                                                   // Do nothing    
            if(FirstAfterPowerOn || ModeChangeParamReset){
                Bit_Set(&Alarms[0],0);                                          // Low set point alarm
                Bit_Clear(&Alarms[0],1);
                LevelIsPakkaToOpenValve    = SET;                               // Ready to operate valve
                LevelIsPakkaToCloseValve   = CLEAR;
                LevelIsPakkaToOperatePump  = SET; 
                LevelSwitchHysteresisFlag  = SET;
            }
        }
        
    }
    
    
    // Mode of Operation
    if(SystemMode == C_ManualMode){                                             // Manual Mode (Pump and valve status is sensed using feedback)
        ManualModePumpStat = CLEAR;
        if(PumpFeedBackCheck){
        // Pump status
            if(Pump1FeedBackIP){                                                    // Pump #1 is ON
                Bit_Set(&OutputStatus,0);
                ManualModePumpStat = SET;
            }
            else{                                                                   // Pump #1 is OFF
                Bit_Clear(&OutputStatus,0);
            }

            if(Pump2FeedBackIP){                                                    // Pump #2 is ON
                Bit_Set(&OutputStatus,1);
                ManualModePumpStat = SET;
            }
            else{                                                                   // Pump #2 is OFF
                Bit_Clear(&OutputStatus,1);
            }
        }

    //        if(ActivePumpNumber == 0){                                              // Pump #1 is active
    //            if(Pump1FeedBackIP){                                                // Pump #1 is ON
    //                Bit_Set(&Outputs,Pump1OPNum);
    //                ManualModePumpStat = SET;
    //            }
    //            else{                                                               // Pump #1 is OFF
    //                Bit_Clear(&Outputs,Pump1OPNum);
    //                ManualModePumpStat = CLEAR;
    //            }
    //        }
    //        else{                                                                   // Pump #2 is active
    //            if(Pump2FeedBackIP){                                                // Pump #2 is ON
    //                Bit_Set(&Outputs,Pump2OPNum);
    //                ManualModePumpStat = SET;
    //            }
    //            else{                                                               // Pump #2 is OFF
    //                Bit_Clear(&Outputs,Pump2OPNum);
    //                ManualModePumpStat = CLEAR;
    //            }
    //        }
        if(ValveFeedBackCheck){
            // Valve status
            if(ValveOpenFeedbackIP){                                                // Valve is in Open state
                Bit_Set(&OutputStatus,2);
                Bit_Clear(&Alarms[1],3);
                ManualModeValveStat = SET;
            }
            else if(ValveCloseFeedbackIP){                                          // Valve is in close state
                Bit_Set(&Alarms[1],3);
                Bit_Clear(&OutputStatus,2);
                ManualModeValveStat = CLEAR;
            }
            else{                                                                   // Valve is in operation (Switching)

            }
        }
        else{
            ManualModeValveStat = CLEAR;
        }
    }
    else{                                                                       // Auto/Server Mode 
        // Valve FeedBack Check
        if(ValveFeedBackCheck){
            if(ValvePresentStat == 1){                                              // Valve ON
                if(++ValveOpenFeedBackCounter >= ValveOpenFeedBackTimeout){
                    if(ValveOpenFeedBackHysteresisFlag == 0){
                        if(!ValveOpenFeedbackIP){
                            Bit_Set(&Errors[0], 2);
                        }
                        else{
                            Bit_Clear(&Errors[0], 2);
                        }
                        ValveOpenFeedBackHysteresisFlag = SET;
                    }
                    ValveOpenFeedBackCounter = ValveOpenFeedBackTimeout;
                }
                else{

                }
                ValveCloseFeedBackCounter        = CLEAR;
                ValveCloseFeedBackHysteresisFlag = CLEAR;
                Bit_Clear(&Alarms[1],3);                                            // Valve close alarm
            }
            else{
                if(++ValveCloseFeedBackCounter >= ValveCloseFeedBackTimeout){
                    if(ValveCloseFeedBackHysteresisFlag == 0){
                        if(!ValveCloseFeedbackIP){
                            Bit_Set(&Errors[0], 3);
                        }
                        else{
                            Bit_Clear(&Errors[0], 3);
                        }
                        ValveCloseFeedBackHysteresisFlag = SET;
                    }
                    ValveCloseFeedBackCounter = ValveCloseFeedBackTimeout;
                }
                else{

                }
                ValveOpenFeedBackCounter        = CLEAR;
                ValveOpenFeedBackHysteresisFlag = CLEAR;
                Bit_Set(&Alarms[1],3);                                              // Valve close alarm						
            }
        }
        else{                                                                   // No need to check feedback
            
        }
        
		if(AutomationSchemeSelection == C_Scheme0){
			// Pump FeedBack Check
			if(PumpFeedBackCheck){
				if(ActivePumpNumber == 0){
					if(Bit_test(Outputs,Pump1OPNum)){
						if(++PumpOnFeedBackCounter >= PumpOnFeedBackTimeout){
							if(PumpONFeedBackHysteresisFlag == 0){
								if(!Pump1FeedBackIP){
									Bit_Set(&Errors[0], 0);
								}
								else{
									Bit_Clear(&Errors[0], 0);
								}
								PumpONFeedBackHysteresisFlag = SET;
							}
							PumpOnFeedBackCounter = PumpOnFeedBackTimeout;
						}
						else{

						}
						PumpOffFeedBackCounter        = CLEAR;
						PumpOFFFeedBackHysteresisFlag = CLEAR;
					}
					else{
						if(++PumpOffFeedBackCounter >= PumpOffFeedBackTimeout){
							if(PumpOFFFeedBackHysteresisFlag == 0){
								if(Pump1FeedBackIP){
									Bit_Set(&Errors[0], 0);
								}
								else{
									Bit_Clear(&Errors[0], 0);
								}
								PumpOFFFeedBackHysteresisFlag = SET;
							}
							PumpOffFeedBackCounter = PumpOffFeedBackTimeout;
						}
						else{

						}
						PumpOnFeedBackCounter        = CLEAR;
						PumpONFeedBackHysteresisFlag = CLEAR;
					}  
				}
				else{
					if(Bit_test(Outputs,Pump2OPNum)){
						if(++PumpOnFeedBackCounter >= PumpOnFeedBackTimeout){
							if(PumpONFeedBackHysteresisFlag == 0){
								if(!Pump2FeedBackIP){
									Bit_Set(&Errors[0], 1);
								}
								else{
									Bit_Clear(&Errors[0], 1);
								}
								PumpONFeedBackHysteresisFlag = SET;
							}
							PumpOnFeedBackCounter = PumpOnFeedBackTimeout;
						}
						else{

						}
						PumpOffFeedBackCounter        = CLEAR;
						PumpOFFFeedBackHysteresisFlag = CLEAR;
					}
					else{
						if(++PumpOffFeedBackCounter >= PumpOffFeedBackTimeout){
							if(PumpOFFFeedBackHysteresisFlag == 0){
								if(Pump2FeedBackIP){
									Bit_Set(&Errors[0], 1);
								}
								else{
									Bit_Clear(&Errors[0], 1);
								}
								PumpOFFFeedBackHysteresisFlag = SET;
							}
							PumpOffFeedBackCounter = PumpOffFeedBackTimeout;
						}
						else{

						}
						PumpOnFeedBackCounter        = CLEAR;
						PumpONFeedBackHysteresisFlag = CLEAR;
					}
				}
			}
			else{
				
			}
		}
		else{
			if(PumpFeedBackCheck){
			// Pump status
				if(Pump1FeedBackIP){                                                    // Pump #1 is ON
					Bit_Set(&OutputStatus,0);
				}
				else{                                                                   // Pump #1 is OFF
					Bit_Clear(&OutputStatus,0);
				}

				if(Pump2FeedBackIP){                                                    // Pump #2 is ON
					Bit_Set(&OutputStatus,1);
				}
				else{                                                                   // Pump #2 is OFF
					Bit_Clear(&OutputStatus,1);
				}
			}
		}
        ManualModePumpStat  = CLEAR;
        ManualModeValveStat = CLEAR;
    }
    
    if(SystemMode != C_ServerMode){                                             // No need to update status on server mode
        // Status change 
        T8  = OutputStatus ^ PrevOutputs;                                       // capturing the change in status
        T8 &= 0x07; 
        if(FirstAfterPowerOn || ModeChangeParamReset){
            T8                   = 0x07;
            FirstAfterPowerOn    = CLEAR;
            ModeChangeParamReset = CLEAR;
        }
        if(T8){
            i = 0;
            do{
                if(Bit_test(T8, i)){                                            // change in status
                    if(Bit_test(OutputStatus, i)){                              // O/P is switched ON
                        LogAsyncData(OutPutSet, (i + 1));
                    }
                    else{                                                       // O/P is switched OFF
                        LogAsyncData(OutPutReSet, (i + 1));
                    }
                }
                else{                                                           // No change

                }
            }while(++i < 8);
            PrevOutputs = OutputStatus;                                         // Updating the status      
        }
    }
    else{
        PrevOutputs = OutputStatus;                                             // Updating the status    
    }
    
       
    
    // Masking for ValveControl mode
    if(!ValveMODE){                                                             // Don,t control valve
        Bit_Clear(&Alarms[1],3);                                                // Valve Close Alarm
        Bit_Clear(&Errors[0],2);                                                // Valve Open Fail
        Bit_Clear(&Errors[0],3);                                                // Valve Close Fail
    }
    else{                                                                       // Do nothing
        
    } 
    
    // Alarms Status change
    j = 0;
    do{
        T8 = Alarms[j] ^ PrevAlarms[j];
        if(T8){
            i = 0;
            do{
                if(Bit_test(DefinedServerAlarms[j],i)){
                    if(Bit_test(T8,i)){
                        if(Bit_test(Alarms[j],i)){
                            LogAsyncData(AlarmSet, ((j*8+i) + 1));
                        }
                        else{
                            LogAsyncData(AlarmReSet, ((j*8+i) + 1));
                        }
                    }
                    else{

                    }
                }
                else{

                }
            }while(++i < 8);
            PrevAlarms[j] = Alarms[j];
        }
    }while(++j < 2);
    
    // Errors Status change
    j = 0;
    do{
        T8 = Errors[j] ^ PrevErrors[j];
        if(T8){
            i = 0;
            do{
                if(Bit_test(DefinedServerErrors[j],i)){
                    if(Bit_test(T8,i)){
                        if(Bit_test(Errors[j],i)){
                            if(j == 3){
                                Read_SeqNo = ServerSeqNums[j][i];
                                LogAsyncData(ServerAlarmSet, (50000 + (j*8+i) + 1));
                            }
                            else{
                                LogAsyncData(AlarmSet, (50000 + (j*8+i) + 1));
                            }
                        }
                        else{
                            if(j == 3){
                                Read_SeqNo = ServerSeqNums[j][i];
                                LogAsyncData(ServerAlarmReSet, (50000 + (j*8+i) + 1));
                            }
                            else{
                                //LogAsyncData(AlarmReSet, (50000 + (j*8+i) + 1));
                            }
                        }
                    }
                    else{

                    }
                }
                else{

                }
            }while(++i < 8);
            PrevErrors[j] = Errors[j];
        }
    }while(++j < 4);
    
    
    
    // SMS Handler
    if((!SMSFlag)&&(!SendSMSAlertsFlag)){														// Previous SMS sent - currently nothing to send
        i = 0;
		do{
            AlarmsONSMSFlag[i] = AlarmsOFFSMSFlag[i] = ErrorsONSMSFlag[i] = ErrorsOFFSMSFlag[i] = 0x00;
            // Alarms 
            if(DefinedSMSAlarms[i]){
                T8 = Alarms[i] ^ PrevSMSAlarms[i];
                j = 0;
                do{
                    if(Bit_test(DefinedSMSAlarms[i],j)){
                        if(Bit_test(T8,j)){
                            if(Bit_test(Alarms[i],j)){
                                Bit_Set(&AlarmsONSMSFlag[i],j);
                            }
                            else{
                                Bit_Set(&AlarmsOFFSMSFlag[i],j);
                            }
                        }
                    }
                }while(++j < 8);
                PrevSMSAlarms[i] = Alarms[i];
            }
            
            // Errors
            if(DefinedSMSAlarms[i + 4]){
                T8 = Errors[i] ^ PrevSMSErrors[i];
                j = 0;
                do{
                    if(Bit_test(DefinedSMSAlarms[i + 4],j)){
                        if(Bit_test(T8,j)){
                            if(Bit_test(Errors[i],j)){
                                Bit_Set(&ErrorsONSMSFlag[i],j);
                            }
                            else{
                                Bit_Set(&ErrorsOFFSMSFlag[i],j);
                            }
                        }
                    }
                }while(++j < 8);
                PrevSMSErrors[i] = Errors[i];
            }
            if(AlarmsONSMSFlag[i] || AlarmsOFFSMSFlag[i] || ErrorsONSMSFlag[i] || ErrorsOFFSMSFlag[i])
            {
                SendSMSAlertsFlag = 1;                                          // Atleast one transition present - need to send SMS
                SMSFlag = 1;
            }
        }while(++i < 4);
    }    
}
/* END Function CheckSP() */

/* Function ApplicationLogic() - Main application logic to switch ON/OFF pumps */
void ApplicationLogic(void)													    
{
    BYTE T8;
    
    // Mode of Operation
    if(SystemMode == C_ManualMode){                                                      // Manual Mode (No need to control pump and valve)
        Bit_Clear(&Outputs,ValveCloseOPNum);                                    // Valve Close Relay is switched off
        Bit_Clear(&Outputs,ValveOpenOPNum);                                     // Valve open Relay is switched off
        Bit_Clear(&Outputs,Pump1OPNum);                                         // Pump1 Relay is switched off
        Bit_Clear(&Outputs,Pump2OPNum);                                         // Pump2 Relay is switched off
        OutputStatus = CLEAR;ValvePresentStat     = CLEAR;
        if(ValveMODE){
            Bit_Set(&OutputStatus,3);
            // Valve Control
            if(++ValveOpenCloseCounter >= ValveCloseTime){
                ValveOpenCloseCounter = ValveCloseTime;
                Bit_Clear(&Outputs,ValveCloseOPNum);
                Bit_Clear(&Outputs,ValveOpenOPNum);
            }
            else{
                ManualModeValveStat = SET;
                Bit_Set(&Outputs,ValveOpenOPNum);
                Bit_Clear(&Outputs,ValveCloseOPNum);
            }
        }
        if(ResetDailyTripParameters){
            ResetDailyTripParameters              = CLEAR;
            if(PrevResetDay != DateTime.Date){
                
                PumpRunningMinutes                = CLEAR;
                PrevResetDay                      = DateTime.Date;
                
                //Used by Server for Pump Run time Calculation 
                //if(Bit_test(Outputs,Pump1OPNum)){
                //    LogAsyncData(OutPutReSet, 1);
                    
                //}

                //if(Bit_test(Outputs,Pump2OPNum)){
                //    LogAsyncData(OutPutReSet, 2);
                //}
                
                TF[0]                             = CLEAR;
                TFDec[0]                          = PrevResetDay;
                
                //Used by Server for Pump Run time Calculation 
                //if(Bit_test(Outputs,Pump1OPNum)){
                //    LogAsyncData(OutPutSet, 1);
                    
                //}

                //if(Bit_test(Outputs,Pump2OPNum)){
                //    LogAsyncData(OutPutSet, 2);
                //}
                
            }
            if(ACTIVEPumps == 3){
                if(DateTime.Date % 2)ActivePumpNumber = 0;
                else ActivePumpNumber                 = 1;
            }
            else if(ACTIVEPumps == 1){
                ActivePumpNumber = 0;
            }
            else{
                ActivePumpNumber = 1;
            }
        }
    }
    else{                                                                       // Auto/Server Mode 
        if(SystemMode == C_AutoMode){                                           // Auto Mode (Control pump and valve based on logic)
            // Valve Control
            if(CheckLevel == 1){
                if(LevelIsPakkaToOpenValve){
                    ValveOpenCloseCounter = CLEAR;                              // Reset the counter
                    Bit_Set(&OutputStatus,2);                                   // Updating status to send to server
                    if(ValveMODE){
                        Bit_Set(&Outputs,ValveOpenOPNum);
                        Bit_Clear(&Outputs,ValveCloseOPNum);
                    }
                    CheckLevel              = CLEAR;    
                    LevelIsPakkaToOpenValve = CLEAR;
                    ValvePresentStat        = SET;
                }
                else if(LevelIsPakkaToCloseValve){
                    ValveOpenCloseCounter = CLEAR;                              // Reset the counter
                    Bit_Clear(&OutputStatus,2);                                 // Updating status to send to server
                    if(ValveMODE){
                        Bit_Clear(&Outputs,ValveOpenOPNum);
                        Bit_Set(&Outputs,ValveCloseOPNum);
                    }
                    CheckLevel               = CLEAR;
                    LevelIsPakkaToCloseValve = CLEAR;
                    ValvePresentStat         = CLEAR;
                }
                else{                                                           // Do nothing 
             
                }
            }
            else{
                if(++ValveOpenCloseCounter >= ValveCloseTime){
                    if(ValveMODE){
                        Bit_Clear(&Outputs,ValveCloseOPNum);
                        Bit_Clear(&Outputs,ValveOpenOPNum);
                    }
                    ValveOpenCloseCounter    = CLEAR;
                    CheckLevel               = SET;                                // Go back to level check
                    if(ValvePresentStat)LevelIsPakkaToOpenValve  = CLEAR;
                    else LevelIsPakkaToCloseValve = CLEAR;
//                    LevelIsPakkaToOpenValve  = CLEAR;
//                    LevelIsPakkaToCloseValve = CLEAR;
                }
            }
                
            
            
            // Pump Control
            // Pump Run Conditions - 1 -> Level should not be low
            //                     - 2 -> AC Voltage should be there
            //                     - 3 -> Present time should be in between the assigned time slot
            //                     - 4 -> Pump Run minutes should be less than programmed Total Run minutes per day 
            
                                                                  
            if((LevelIsPakkaToOperatePump)&&(ACVoltageStatus)&&(TimeSlotStatus)&&(!PumpRunTimeExceeds)){
                if(++PumpOnDelayCounter >= PumpOnDelay){
                    PumpON = SET;
                    PumpOnDelayCounter = PumpOnDelay;
                }
            }
            else{
                PumpON             = CLEAR;
                PumpOnDelayCounter = CLEAR;
            }
            
            // Daily Trip Reset handler
            if(ResetDailyTripParameters){
                if((!Bit_test(Outputs,Pump1OPNum))&&(!Bit_test(Outputs,Pump2OPNum))){                                                // Checking for pump off
                    ResetDailyTripParameters              = CLEAR;
                    if(PrevResetDay != DateTime.Date){
                        PumpRunningMinutes                = CLEAR;
                        PrevResetDay                      = DateTime.Date;
                        TF[0]                             = CLEAR;
                        TFDec[0]                          = PrevResetDay;
                    }
                    if(ACTIVEPumps == 3){
                        if(DateTime.Date % 2)ActivePumpNumber = 0;
                        else ActivePumpNumber                 = 1;
                    }
                    else if(ACTIVEPumps == 1){
                        ActivePumpNumber = 0;
                    }
                    else{
                        ActivePumpNumber = 1;
                    }
                    PumpOFFFeedBackHysteresisFlag         = CLEAR;
                    PumpONFeedBackHysteresisFlag          = CLEAR;
//                    PumpOffFeedBackCounter                = CLEAR;
//                    PumpOnFeedBackCounter                 = CLEAR;
                }
                else{
                    PumpON                   = CLEAR;
                    PumpOnDelayCounter       = CLEAR;
                }
            }
            else{
                
            }
            if(AutomationSchemeSelection == C_Scheme0){
				// Pump
				if(ActivePumpNumber == 0){                                          // Pump #1 is active
					if(PumpON){                                                     // Pump is ON
						Bit_Set(&Outputs,Pump1OPNum);
						Bit_Clear(&Outputs,Pump2OPNum);                             // Safe Case
						Bit_Set(&OutputStatus,0);                                    // Updating status to send to server
					}
					else{
						Bit_Clear(&Outputs,Pump1OPNum);
						Bit_Clear(&OutputStatus,0);                                  // Updating status to send to server
					}
				}
				else{                                                               // Pump #2 is active
					if(PumpON){                                                     // Pump is ON
						Bit_Set(&Outputs,Pump2OPNum);
						Bit_Clear(&Outputs,Pump1OPNum);                             // Safe Case
						Bit_Set(&OutputStatus,1);                                    // Updating status to send to server
					}
					else{
						Bit_Clear(&Outputs,Pump2OPNum);
						Bit_Clear(&OutputStatus,1);                                  // Updating status to send to server
					}
				}
			}
			else if(AutomationSchemeSelection == C_Scheme1){
				if(PumpON){                                                     // Pump is ON
					Bit_Set(&Outputs,Pump1OPNum);
					Bit_Clear(&Outputs,Pump2OPNum);                             // Safe Case
					Bit_Set(&OutputStatus,0);                                    // Updating status to send to server
                    Bit_Clear(&OutputStatus,1);
				}
				else{
					Bit_Clear(&Outputs,Pump1OPNum);
                    Bit_Clear(&Outputs,Pump2OPNum);                             // Safe Case
					Bit_Clear(&OutputStatus,0);                                  // Updating status to send to server
                    Bit_Clear(&OutputStatus,1);
				}
			}
			else{																	// Scheme 2
				if(PumpON){                                                     // Pump is ON
					Bit_Set(&Outputs,Pump1OPNum);
					Bit_Set(&Outputs,Pump2OPNum);                             // Safe Case
					Bit_Set(&OutputStatus,0);                                    // Updating status to send to server
					Bit_Set(&OutputStatus,1);
				}
				else{
					Bit_Clear(&Outputs,Pump1OPNum);
					Bit_Clear(&Outputs,Pump2OPNum);
					Bit_Clear(&OutputStatus,0);                                  // Updating status to send to server
					Bit_Clear(&OutputStatus,1);
				}
			}
        }
        else if(SystemMode == C_ServerMode){                                                                   // Server Mode (Control comes from server)
            T8  = PrevServerOPStat ^ ServerOPStat;
            T8 &= 0x07;
            if(T8){
                if(AutomationSchemeSelection == C_Scheme0){
					// Pump1
					if(Bit_test(T8,0)){
						if(Bit_test(ServerOPStat,0))Bit_Set(&Outputs,Pump1OPNum);
						else Bit_Clear(&Outputs,Pump1OPNum);
					}
					
					// Pump2
					if(Bit_test(T8,1)){
						if(Bit_test(ServerOPStat,1))Bit_Set(&Outputs,Pump2OPNum);
						else Bit_Clear(&Outputs,Pump2OPNum);
					}
				}
				else if(AutomationSchemeSelection == C_Scheme1){
					// Pump1
					if(Bit_test(T8,0)){
						if(Bit_test(ServerOPStat,0))Bit_Set(&Outputs,Pump1OPNum);
						else Bit_Clear(&Outputs,Pump1OPNum);
					}
					
				}
				else{
					// Pump1
					if(Bit_test(T8,0)){
						if(Bit_test(ServerOPStat,0)){
							Bit_Set(&Outputs,Pump1OPNum);
							Bit_Set(&Outputs,Pump2OPNum);
						}
						else {
							Bit_Clear(&Outputs,Pump1OPNum);
							Bit_Clear(&Outputs,Pump2OPNum);
						}
					}
					
				}
                // Valve
                if(Bit_test(T8,2)){
                    if(Bit_test(ServerOPStat,2)){
                        ServerValveTrigger        = SET;
                        ServerValveState          = SET;
                        ServerValveOperateCounter = CLEAR;
                        ValvePresentStat          = SET;
                    }
                    else{
                        ServerValveTrigger        = SET;
                        ServerValveState          = CLEAR;
                        ServerValveOperateCounter = CLEAR;
                        ValvePresentStat          = CLEAR;
                    }
                }
                PrevServerOPStat = ServerOPStat;
            }
            
            // Valve Trigger
            if(ServerValveTrigger){
                if(++ServerValveOperateCounter < ValveCloseTime){
                    if(ServerValveState){
                        Bit_Set(&Outputs,ValveOpenOPNum);
                        Bit_Clear(&Outputs,ValveCloseOPNum);
                    }
                    else{
                        Bit_Clear(&Outputs,ValveOpenOPNum);
                        Bit_Set(&Outputs,ValveCloseOPNum);
                    }
                }
                else{
                    Bit_Clear(&Outputs,ValveCloseOPNum);
                    Bit_Clear(&Outputs,ValveOpenOPNum);
                    ServerValveTrigger = CLEAR;
                }
            }
            
            if((AutomationSchemeSelection == C_Scheme1) || (AutomationSchemeSelection == C_Scheme2)){
                if(ServerPumpTriggerFlag){
                    if(++ServerSetCounter > 5){
                        if(ServerON){
                            if(Pump1FeedBackIP){
                                LogAsyncData(ServerOutPutSet,1);
                            }
                            if(Pump2FeedBackIP){
                                LogAsyncData(ServerOutPutSet,2);
                            }
                        }
                        else{
                            if(!Pump1FeedBackIP){
                                if(PrevPump1ServerStat){
                                    LogAsyncData(ServerOutPutReSet,1);
                                }
                            }
                            if(!Pump2FeedBackIP){
                                if(PrevPump2ServerStat){
                                    LogAsyncData(ServerOutPutReSet,2);
                                }
                            }
                        }
                        ServerSetCounter      = 0;
                        ServerPumpTriggerFlag = 0;
                    }
                }
            }
            
            
            if(ResetDailyTripParameters){
                ResetDailyTripParameters              = CLEAR;
                if(PrevResetDay != DateTime.Date){
                                        
                    PumpRunningMinutes                = CLEAR;
                    PrevResetDay                      = DateTime.Date;

                    //Used by Server for Pump Run time Calculation 
                    if(Bit_test(Outputs,Pump1OPNum)){
                        LogAsyncData(OutPutReSet, 1);

                    }

                    if(Bit_test(Outputs,Pump2OPNum)){
                        LogAsyncData(OutPutReSet, 2);
                    }

                    TF[0]                             = CLEAR;
                    TFDec[0]                          = PrevResetDay;

                    //Used by Server for Pump Run time Calculation 
                    if(Bit_test(Outputs,Pump1OPNum)){
                        LogAsyncData(OutPutSet, 1);

                    }

                    if(Bit_test(Outputs,Pump2OPNum)){
                        LogAsyncData(OutPutSet, 2);
                    }
                }
                if(ACTIVEPumps == 3){
                    if(DateTime.Date % 2)ActivePumpNumber = 0;
                    else ActivePumpNumber                 = 1;
                }
                else if(ACTIVEPumps == 1){
                    ActivePumpNumber = 0;
                }
                else{
                    ActivePumpNumber = 1;
                }    
            }
            // Updating status
            OutputStatus = ServerOPStat;
        }
        else{
            SystemMode = C_AutoMode;
        }
        
    }    
}
/* End Function ApplicationLogic() */

/* Function CheckPumpTiming() - Checks to see if pump should be ON/OFF */
BYTE CheckPumpTiming(UINT16 PumpStartTime, UINT16 PumpEndTime)
{	UINT16 CTimeSt, CTimeEnd, CTime;
	BYTE Xh, Xl, AvLamp;
	AvLamp = 0;
	Xh = Make8((UINT32)PumpStartTime, 1);											// Pump Start Hours
	Xl = Make8((UINT32)PumpStartTime, 0);											// Pump Start Minutes
	CTimeSt = Xh;
	CTimeSt = CTimeSt * 60 + (UINT16)Xl;
	Xh = Make8((UINT32)PumpEndTime, 1);												// Pump End Hours
	Xl = Make8((UINT32)PumpEndTime, 0);												// Pump End Minutes
	CTimeEnd = Xh;
	CTimeEnd = CTimeEnd * 60 + (UINT16)Xl;
	CTime = DateTime.Hours;
	CTime = CTime * 60 + (UINT16)DateTime.Minutes;
	if(CTimeEnd > CTimeSt){
		if((CTime >= CTimeSt) && (CTime <= CTimeEnd)){
            AvLamp = 1;
        }
	}
	else{
		if((CTime >= CTimeSt) || (CTime <= CTimeEnd)){
            AvLamp = 1;
        }
	}
	return AvLamp;
}
/* End Function CheckPumpTiming() */

/* Function SetOutputs() - Sets output relays and triggers a change response to server */
void SetOutputs(void) {
//    BYTE ChangeByte;
    unsigned char i, RelayOutputs;
	i = RelayOutputs = 0;
    // code here to output relays
    if (Bit_test(Outputs, 7))PORTE |= 0x080;
    else PORTE &= ~0x080;
    if (Bit_test(Outputs, 6))PORTE |= 0x040;
    else PORTE &= ~0x040;
    if (Bit_test(Outputs, 5))PORTE |= 0x020;
    else PORTE &= ~0x020;
    if (Bit_test(Outputs, 4))PORTE |= 0x010;
    else PORTE &= ~0x010;
    if (Bit_test(Outputs, 3))PORTE |= 0x08;
    else PORTE &= ~0x08;
    if (Bit_test(Outputs, 2))PORTE |= 0x04;
    else PORTE &= ~0x04;
    if (Bit_test(Outputs, 1))PORTE |= 0x02;
    else PORTE &= ~0x02;
    if (Bit_test(Outputs, 0))PORTE |= 0x01;
    else PORTE &= ~0x01;
}
/* End Function SetOutputs() */

#elif(C_ApplicationID == 0)
	
void GetUSBData(BYTE *Logbuffer, BYTE *USBTxBuffer)
{
    BYTE i, T8, Temp8,Tmp8, CorruptedRec, *USBStartPtr, *LogStartPtr, k, *Ptr;
    UINT32 RecDate,RecAddr, T32;
    UINT16 LoopCount, len;
	float F32;
    double D64;
    
	LoopCount = CLEAR;
    CorruptedRec = CLEAR;                        								// To Find Max valid date in records stored
	USBStartPtr = USBTxBuffer; LogStartPtr = Logbuffer;
    RecAddr = PerRecStruct.SaveAddr - PerRecStruct.RecSize;
    while(LoopCount < PerRecStruct.TotNumOfRecords){                               // Search entire circular buffer
        len = T8 = 0;
        T8 = CheckRecordisValid(RecAddr, Logbuffer, &PerRecStruct); 
        if(T8){                                                                 // Not a blank Record and Record is OK
            Bit_Clear(&Logbuffer[PerRecStruct.ReadbyteLoc],PerRecStruct.Readbit);
            k = sprintf((char *)USBTxBuffer,(const char *)"%ld,",UnitID);
            Temp8 = k;
            memcpy(&RecDate,Logbuffer,4);                              //Load Record Date from Log buffer
            Temp8 += GetDateString((USBTxBuffer+k), RecDate);
            USBTxBuffer += Temp8; Logbuffer += 4; len += (Temp8);
            
            i = 0;
            while(i < 8){                                                       //Analog values for Pressure, Temp etc..other than Flow.
                if(Bit_test(ConfiguredANChannels, i)){
                    *USBTxBuffer++ = ','; len += 1; 
                    Ptr = (BYTE *)&F32;
					Ptr[0] = Logbuffer[3];
					Ptr[1] = Logbuffer[2];
					Ptr[2] = Logbuffer[1];
					Ptr[3] = Logbuffer[0];
					T8 = ANDP[i];
                    if(T8 > 2)T8 = 2;
                    F32 *= (float)Pow10[T8];
                    T32 = (UINT32)F32;
                    Bin2BCD(T32);
                    DspSMSVal(T8,4,USBTxBuffer);
					USBTxBuffer += 5;len += 5;Logbuffer += 4;
                    if(T8){
						USBTxBuffer++;
						len += 1;
					}
					/*Temp = T16 / Pow10[T8];
                    Temp8 = sprintf(USBTxBuffer, "%u", Temp); USBTxBuffer += Temp8; len += Temp8;
                    Temp = T16 % Pow10[T8];
                    if(Temp){ 
                        *USBTxBuffer++ = '.'; len += 1; 
                        Temp8 = sprintf(USBTxBuffer, "%u", Temp); USBTxBuffer += Temp8; len += Temp8;
                    }*/
                    
                }
                i++;
            }
            Tmp8 = DigFlowCount + AnFlowCount;
            if(Tmp8){
                i = 0; 
                while(i < Tmp8){                                                   //Loading An/Dig Flow Values
                    //if(Bit_test(ConfiguredFlowChannels, i)){
                        *USBTxBuffer++ = ','; len += 1; 
                        Ptr = (BYTE *)&F32;
						Ptr[0] = Logbuffer[3];
						Ptr[1] = Logbuffer[2];
						Ptr[2] = Logbuffer[1];
						Ptr[3] = Logbuffer[0];
						T8 = RFDP[i];
						if(T8 > 2)T8 = 2;
						F32 *= (float)Pow10[T8];
						T32 = (UINT32)F32;
						Bin2BCD(T32);
						DspSMSVal(T8,4,USBTxBuffer);
						USBTxBuffer += 5;len += 5;Logbuffer += 4;
						if(T8){
							USBTxBuffer++;
							len += 1;
						}
						/*DeSerialize16Bit(Logbuffer, &T16); Logbuffer += 2; 
                        T8 = RFDP[i];
                        if(T8 > 2)T8 = 2;
                        Temp = T16 / Pow10[T8];
                        Temp8 = sprintf(USBTxBuffer, "%u", Temp); USBTxBuffer += Temp8; len += Temp8;
                        Temp = T16 % Pow10[T8];
                        if(Temp){  
                            *USBTxBuffer++ = '.'; len += 1; 
                            Temp8 = sprintf(USBTxBuffer, "%u", Temp); USBTxBuffer += Temp8; 
                            len += Temp8;
                        }*/
                        *USBTxBuffer++ = ','; len += 1; 
                        //Total Flow
                        #if(C_ApplicationID == 0)
						Ptr = (BYTE *)&D64;
                        Ptr[0] = Logbuffer[7];
						Ptr[1] = Logbuffer[6];
						Ptr[2] = Logbuffer[5];
						Ptr[3] = Logbuffer[4];
                        Ptr[4] = Logbuffer[3];
						Ptr[5] = Logbuffer[2];
						Ptr[6] = Logbuffer[1];
						Ptr[7] = Logbuffer[0];
                        T32    = (UINT32)D64;
                        Bin2BCD(T32);
                        DspSMSVal(0,9,USBTxBuffer);
						USBTxBuffer    += 10;len += 10;
                        *USBTxBuffer++  = '.';len += 1;
                        D64    = D64 - (double)T32;
                        D64    = (double)D64 * (double)1000;
                        T32    = (UINT32)D64;
                        Bin2BCD(T32);
                        DspSMSVal(0,2,USBTxBuffer);
                        USBTxBuffer += 3;len += 3;Logbuffer += 8;
                        #else
                        Ptr = (BYTE *)&F32;
						Ptr[0] = Logbuffer[3];
						Ptr[1] = Logbuffer[2];
						Ptr[2] = Logbuffer[1];
						Ptr[3] = Logbuffer[0];
						T8 = 3;
						F32 *= (float)Pow10[T8];
						T32 = (UINT32)F32;
						Bin2BCD(T32);	
						DspSMSVal(T8,9,USBTxBuffer);
						USBTxBuffer += 13;len += 13;Logbuffer += 4;
						if(T8){
							USBTxBuffer++;
							len += 1;
						}
                        #endif
						/*DeSerialize32Bit(Logbuffer, &Tmp32); Logbuffer += 4;                      //Total flow
                        Temp8 = sprintf(USBTxBuffer, "%lu", Tmp32); USBTxBuffer += Temp8; len += Temp8;
                        Temp8 = *Logbuffer++;                                                   //CTFDP
                        if(Temp8){ 
                            *USBTxBuffer++ = '.'; len += 1; 
                            Temp8 = sprintf(USBTxBuffer, "%d", Temp8); USBTxBuffer += Temp8; len += Temp8;
                        }*/
                        
                    //}
                    i++; 
                }
            }   
            *USBTxBuffer++ = '\r'; *USBTxBuffer++ = '\n'; len += 2; 
            RS485_Enable = 1;
            SendData_UART2_24Series(USBStartPtr, len);                                      //Send Record Via USB
            RS485_Enable = 0;
        }
        else CorruptedRec++;
        
        USBTxBuffer = USBStartPtr; Logbuffer = LogStartPtr;
        RecAddr -= PerRecStruct.RecSize;
        if(RecAddr == PerRecStruct.SaveAddr)break;
		if(RecAddr > PerRecStruct.EndAddr)RecAddr = PerRecStruct.EndAddr - PerRecStruct.RecSize;
		if(RecAddr < PerRecStruct.StartAddr)RecAddr = PerRecStruct.EndAddr - PerRecStruct.RecSize;
        //if(CorruptedRec >= 10){ AppFlag.bits.RecordCorrupted = SET; break;}
        LoopCount++;
	}
}
         
BYTE GetDateString(BYTE *Tbuffer, UINT32 RecDate)
{
    BYTE stlen;
    DateTimeStruct DT;  
    ReturnDate32(RecDate,&DT);
    stlen = sprintf((char *)Tbuffer, "%d-%d-%d,%d:%d:%d",  DT.Date, DT.Month, DT.Year, DT.Hours, DT.Minutes, DT.Seconds);
    return stlen;
}

#endif


