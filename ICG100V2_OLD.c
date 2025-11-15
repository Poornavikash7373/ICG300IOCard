/****************************************************************************************************************************************/
/* General Purpose PLC																													*/
/* Designed by - GSV																													*/
/* Hardware - 24FJ64GA308                                                                                                               */
/* Display - 2 Line LCD Display, 16 LED's          																						*/
/* Version - 2.0																														*/
/* Date Created - 29/6/2018																												*/
/* Last Updated - 29/6/2018		        		   																						*/
/* Features			 			  																										*/
/*	1. Analog: 4-20mA input 4 nos																										*/
/*	2. Digital Inputs/Outputs: 8 nos each																								*/
/*	3. RTC, EEPROM, Additional flash																									*/
/*  4. Isolated RS485/MODBUS for interfacing additional devices - 100 Words Maximum													*/
/*  5. 2 Line 16 Chr LCD display																										*/
/*  6. GSM/GPRS Modem for communication to server and cell phones																		*/
/*  7. Remote monitoring of Analog and Digital Inputs/Outputs - Outputs can be remotely turned ON										*/
/****************************************************************************************************************************************/

// CONFIG4
#pragma config DSWDTPS = DSWDTPS1F      // Deep Sleep Watchdog Timer Postscale Select bits (1:68719476736 (25.7 Days))
#pragma config DSWDTOSC = LPRC          // DSWDT Reference Clock Select (DSWDT uses LPRC as reference clock)
#pragma config DSBOREN = OFF            // Deep Sleep BOR Enable bit (DSBOR Disabled)
#pragma config DSWDTEN = OFF            // Deep Sleep Watchdog Timer Enable (DSWDT Disabled)
#pragma config DSSWEN = OFF             // DSEN Bit Enable (Deep Sleep operation is always disabled)

// CONFIG3
#pragma config WPFP = WPFP63            // Write Protection Flash Page Segment Boundary (Page 52 (0xFC00))
#pragma config VBTBOR = OFF             // VBAT BOR enable bit (VBAT BOR disabled)
#pragma config SOSCSEL = ON             // SOSC Selection bits (SOSC circuit selected)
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

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.


#include "ICG100V2.h"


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
// (76)0x98:Comm.Interval			(77)0x9a:SMS Interval(Min)    	(78)0x9c:SMS Interval(Hr)       (79)0x9e:Brightness

// System Settings: .0:Send SMS For Alarms, .1:RS485 Master, .2:Time Sync, .3-.4:BaudRate(00:9600, 01:19200, 02:38400, 03:57600)
//					.5-.6:Parity(00:No Parity, 01:Odd, 02:Even, 03:None),  .7:AutoUpdateTime        .8-.9:RS485SlaveID    .10-AlternateGPRSSetting 
//                  .11:Enable the diagnostic screen   .12: TimeUpdateFrmServer .13: TimeUpdateFrmModem .14-15:Reserved

// User Parameters Setting
// (80)0xa0:AN#0 4mA Value			(81)0xa2:AN#0 20mA Value		(82)0xa4:AN#1 4mA Value			(83)0xa6:AN#1 20mA Value
// (84)0xa8:AN#2 4mA Value			(85)0xaa:AN#2 20mA Value		(86)0xac:AN#3 4mA Value			(87)0xae:AN#3 20mA Value
// (88)0xb0:AN#4 4mA Value			(89)0xb2:AN#4 20mA Value		(90)0xb4:AN#5 4mA Value			(91)0xb6:AN#5 20mA Value
// (92)0xb8:AN#6 4mA Value			(93)0xba:AN#6 20mA Value		(94)0xbc:AN#7 4mA Value			(95)0xbe:AN#7 20mA Value
// (96)0xc0:Fl.K#0					(97)0xc2:Fl.K#1					(98)0xc4:Fl.K#2					(99)0xc6:Fl.K#3
// (100)0xc8:Fl.K#4					(101)0xca:Fl.K#5				(102)0xcc:Fl.K#6				(103)0xce:Fl.K#7
// (104)0xd0:Fl.Cnf.(l/p or p/Lt)	(105)0xd2:AnalogDP(2bits each)	(106)0xd4:FlowDP(2 bits each)	(107)0xd6:Max.RS485Metrics

// Analog Calibration
// (108)0xd8:AN#0 Clb 4mA			(109)0xda:AN#0 Clb 20mA			(110)0xdc:AN#1 Clb 4mA			(111)0xde:AN#1 Clb 20mA
// (112)0xe0:AN#2 Clb 4mA			(113)0xe2:AN#2 Clb 20mA			(114)0xe4:AN#3 Clb 4mA			(115)0xe6:AN#3 Clb 20mA
// (116)0xe8:AN#4 Clb 4mA			(117)0xea:AN#4 Clb 20mA			(118)0xec:AN#5 Clb 4mA			(119)0xee:AN#5 Clb 20mA
// (120)0xf0:AN#6 Clb 4mA			(121)0xf2:AN#6 Clb 20mA			(122)0xf4:AN#7 Clb 4mA			(123)0xf6:AN#7 Clb 20mA

// User Title and Units Settings
// (124)0xf8-fb:Title#0				(125)0xfc-ff:Units#0			(126)0x100-103:Title#1			(127)0x104-107:Units#1
// (128)0x108-10b:Title#2			(129)0x10c-10f:Units#2			(130)0x110-113:Title#3			(131)0x114-117:Units#3
// (132)0x118-11b:Title#4			(133)0x11c-11f:Units#4			(134)0x120-123:Title#5			(135)0x124-127:Units#5
// (136)0x128-12b:Title#6			(137)0x12c-12f:Units#6			(138)0x130-133:Title#7			(139)0x134-137:Units#7
// (140)0x138-13b:Fl.Title#0		(141)0x13c-13f:Fl.Units#0		(142)0x140-143:Fl.Title#1		(143)0x144-147:Fl.Units#1
// (144)0x148-14b:Fl.Title#2		(145)0x14c-14f:Fl.Units#2		(146)0x150-153:Fl.Title#3		(147)0x154-157:Fl.Units#3
// (148)0x158-15b:Fl.Title#4		(149)0x15c-15f:Fl.Units#4		(150)0x160-163:Fl.Title#5		(151)0x164-167:Fl.Units#5
// (152)0x168-16b:Fl.Title#6		(153)0x16c-16f:Fl.Units#6		(154)0x170-173:Fl.Title#7		(155)0x174-177:Fl.Units#7
// (156)0x178-17b:RS485.Title#0		(157)0x17c-17f:RS485.Units#0	(158)0x180-183:RS485.Title#1	(159)0x184-187:RS485.Units#1
//	...
// (352)0x488-48b:RS485.Title#98	(353)0x48c-48f:RS485.Units#98	(354)0x490-493:RS485.Title#99	(355)0x494-497:RS485.Units#99

// Analog Sensor ID's
// (356)0x498-49b:An#0 SID			(357)0x49c-49f:An#1 SID			(358)0x4a0-4a3:An#2 SID			(359)0x4a4-4a7:An#3 SID
// (360)0x4a8-4ab:An#4 SID			(361)0x4ac-4af:An#5 SID			(362)0x4b0-4b3:An#6 SID			(363)0x4b4-4b7:An#7 SID
// Flow Sensor ID's
// (364)0x4b8-4bb:Fl#0 SID			(365)0x4bc-4bf:Fl#1 SID			(366)0x4c0-4c3:Fl#2 SID			(367)0x4c4-4c7:Fl#3 SID
// (368)0x4c8-4cb:Fl#4 SID			(369)0x4cc-4cf:Fl#5 SID			(370)0x4d0-4d3:Fl#6 SID			(371)0x4d4-4d7:Fl#7 SID
// RS 485 Sensor ID's (100 Parameters Max)
// (372)0x4d8-4db:RS.#0 SID			(373)0x4dc-4df:RS.#1 SID		(374)0x4e0-4e3:RS.#2 SID		(375)0x4e4-4e7:RS.#3 SID
// ...
// (468)0x658-65b:RS.#96 SID		(469)0x65c-65f:RS.#97 SID		(470)0x660-663:RS.#98 SID		(471)0x664-667:RS.#99 SID

// Metrics
// Analog
// (472)0x668-669:An#0 Metric		(473)0x66a-66b:An#1 Metric		(474)0x66c-66d:An#2 Metric		(475)0x66e-66f:An#3 Metric
// (476)0x670-671:An#4 Metric		(477)0x672-673:An#5 Metric		(478)0x674-675:An#6 Metric		(479)0x676-677:An#7 Metric
// Flow
// (480)0x678-679:Fl#0 Metric		(481)0x67a-67b:Fl#1 Metric		(482)0x67c-67d:Fl#2 Metric		(483)0x67e-67f:Fl#3 Metric
// (484)0x680-681:Fl#4 Metric		(485)0x682-683:Fl#5 Metric		(486)0x684-685:Fl#6 Metric		(487)0x686-687:Fl#7 Metric
// RS485
// (488)0x688-689:RS#0 Metric		(489)0x68a-68b:RS#1 Metric		(490)0x68c-68d:RS#2 Metric		(491)0x68e-68f:RS#3 Metric
// ...
// (584)0x748-749:RS#96 Metric		(585)0x74a-74b:RS#97 Metric		(586)0x74c-74d:RS#98 Metric		(587)0x74e-74f:RS#99 Metric


// RS 485 Queries - 20 Max
// (588)0x750-753: Query#0:	SlaveID#0 and  Read/Write (1Byte) St.Address#0(2Bytes), Length#0(1 Byte)
// (589)0x754-757: Query#1:	SlaveID#1 and  Read/Write (1Byte) St.Address#1(2Bytes), Length#1(1 Byte)
// ...
// (608)0x79c-79f: Query#19:SlaveID#19 and Read/Write (1Byte) St.Address#19(2Bytes), Length#19(1 Byte)

// RS485 Input Datatype
// (609)7a0-7a1-LSB:In/DP#0, MSB:In/DP#1, InputDataType(Bits 2,3,4)[00:UINT16 01:INT16 02:UINT32 03:INT32 04:Float 05:String 06:UINT32MUHL , DP (Bits 0, 1)
// ...
// (709)7d1-7d2:LSB:In/DP#98, MSB:In/DP#99

// Communication Parameters
// (710)0x800-803:UnitID			(711)0x804-807:IPAddr#0			(712)0x808-80b:IPAddr#1			(713)0x80c-80d:Port#0
// (714)0x80e-80f:Port#1			(715)0x810-811:SIM#1,SIM#0		(716)0x812-813:PeriodicSMSConfig(717)0x814-81f:Reserved
// Phone
// (718)0x820-82F:Phone#0			(719)0x830-83F:Phone#1			(720)0x840-84F:Phone#2			(721)0x850-85F:Phone#3
// (722)0x860-86F:Phone#4			(723)0x870-87F:Phone#5			(724)0x880-88F:Phone#6			(725)0x890-89F:Phone#7
// (726)0x8A0-8AF:Phone#8			(727)0x8B0-8BF:Phone#9
// APN
// (728)8C0-8CF:APN#0
// (729)8D0-8DF:APN#1
//Domain
// (730)8E0-8EF: Domain#1
// (731)8F0-8FF: Domain#2
// Site Details
// (732)900-90F:Site Details
// MQTT Topic
// (733)910-91F: Topic#1
// (734)920-92F: Topic#2
// (735)930-93F: Topic#3
// (736)940-94F: Topic#4
// (737)950-95F: Topic#5
// (738)960-96F: Mqtt Username
// (739)970-97F: Mqtt Password
// (740)980-987: Alarm Msg Setting#1
// (741)988-98F: Alarm Msg Setting#2
// (742)990-99F: Alarm Msg#1
// (743)9A0-9AF: Alarm Msg#2
// (744)9B0-9BF: Alarm Msg#3
//.(64 Usr Alarm msgs)
//.
//.
// (805)CF0-CFF: Alarm Msg#64
// (806)D00-D03: Event SMS Config
// (807) SetRTC
// (808) EraseRecord
// (809) Set TF#1
// (810) Set TF#2
// (811) Set TF#3
// (812) Set TF#4
// (813) Set TF#5
// (814) Set TF#6
// (815) Set TF#7
// (816) Set TF#8
// (817) Enter Modem Cmds
// Power Fail
// 0xE00:Power              //0xD04: System Mode Of operation (00:AutoMode 01:ServerMode)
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
//  4. RD8 - I/p#4
//  5. RD9 - I/p#5
//  6. RD10 - I/p#6
//  7. RD11 - I/p#7

/* PeriodicSMSConfig */
// 16 bit variable each bit is corresponding to the each channel. LSB Analog Channel and MSB Digital Channel

/* EventSMSConfig */
// 16 bit variable each bit is corresponding to the each channel, LSB Analog Channel and MSB Digital Channel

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

// 16 - Slave#0 Fail	(2.0)
// 17 - Slave#1 Fail	(2.1)
// 18 - Slave#2 Fail	(2.2)
// 19 - Slave#3 Fail	(2.3)
// 20 - Slave#4 Fail	(2.4)
// 21 - Slave#5 Fail	(2.5)
// 22 - Slave#6 Fail	(2.6)
// 23 - Slave#7 Fail	(2.7)

// 24 - Slave#8 Fail	(3.0)
// 25 - Slave#9 Fail	(3.1)
// 26 - Slave#10 Fail	(3.2)
// 27 - Slave#11 Fail	(3.3)
// 28 - Slave#12 Fail	(3.4)
// 29 - Slave#13 Fail	(3.5)
// 30 - Slave#14 Fail	(3.6)
// 31 - Slave#15 Fail	(3.7)

// 32 - Slave#16 Fail	(4.0)
// 33 - Slave#17 Fail	(4.1)
// 34 - Slave#18 Fail	(4.2)
// 35 - Slave#19 Fail	(4.3)
// 36 - RS485BufLenExced(4.4)
// 37-	CRC Error in Read/Write Command(5.0)
// 38 - Invalid On/Off Status (5.1)
// 39 - Invalid Parameter (5.2)
// 40 - Invalid Relay Operation (5.3)
// 41 - Invalid Server Cmd (5.4)
// 38-39:Reserved

 * Record Configured (Configured According To the User Settings)
 * (Max. User input)
 * TF Record Storage
 * ------------------------
 * Start Address: 0x1000
 * No.Of Record Stored: 60 record 
 * Date Time ( 4 Bytes ) , RF and TF (Flow Meters)(Channel Set by user)(8 Bytes) , CRC (2 Bytes)
 * 
 * Day Record Storage
 * ------------------------
 * Start Address: 0x18E8
 * No.Of Record Stored: 2 Months record
 * Date Time ( 4 Bytes ) , TF (4 Bytes ) , CRC (2 Bytes)
 * 
 * Periodic Record Storage
 * ------------------------
 * Start Address: 0x2158
 * Date Time( 4 Bytes), Analog(selected Selected by the user)(4 bytes), RF and TF (Flow Meters)(Channel Set by user)(4+4 bytes), CRC(2 Bytes) 
 * 
 * */
/* End Definitions*/

/* Variables in RAM */

/* Variables that can be read by a RS485 master*/
float Analog[8], RF[8], TF[8];                                                  // 48 words
DateTimeStruct DateTime;                                                        // 3 words
BYTE Alarms[6], Outputs, Inputs;                                                // 4 words
/* End Variables read by external RS485 master */

/* Variables for input parameters (Analog) and (Digital) */
BYTE NoOfAnalogChannelEnabled, NoOfDigitalChannelEnabled, NoOfDigFlow, NoOfAnFlow, ADCTimer, ADCCounter, DP[16];
BYTE RFTFInLt, ConfiguredANChannels, SMSAlarms[6], SENDAlmSMS[6];
UINT16 FBufCounter[8], FlowPulseBuff[8][C_FlowBufferCount], PrevFlowIp, FlowChannels, ConfiguredFlowChannels;
INT32 Norm4mA[8], Norm20mA[8], ADCVal[8];
float UserAnalog4mA[8], UserAnalog20mA[8];
UINT32 TFCount[8], RFCount[8], FlowK[8];  
/* End Variables of input parameters */

/* Variables For Display and Key Parameters*/
BYTE KState, ScanVal, Screen, BCDValue[16], Sign, ScreenTmp, LCDData, Index, MaxScrn;
UINT16 KeyPressCounter, KeyPressed, Menu;
/* End of the Display and Key Parameters*/

/* Variables For Alarm Parameters*/
BYTE  AlarmChangeByte[6], PrevAlarms[6], AlarmsON[6], AlarmsOFF[6], PrevAlAlarm[6], CheckTimeMinutes, TimeTempBuffer[50], HealthCounter;
BYTE Alm1, AlmFlag1, AlmFlag2, AlmFlag3, CurAlarm;
BYTE AlAlarmON, AlAlarmOFF, OutputsON, OutputsOFF;
float ALANVal, OPANVal ;
UINT32 ALDate, OPDate;
/* End of the Alarm Parameters*/

/* Variables For SetPoint and Output Parameters */
BYTE PrevOutputs, ChangeByte, OutputsON, OutputsOFF, TotalSetPointRelay;
BYTE ANSPMode[8], ANAlmMode[8], ANWarningFlags, RFSPMode[8], ANSPRelay[8], ANAlmRelay[8], RFSPRelay[8];
float ANSPL[8], ANSPH[8], ANSPLL[8], ANSPHH[8], RFSPL[8], RFSPH[8];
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
UINT16 TimeTakenForLastCom, GPRSConnTime, GSMCommunicateCounter, GSMConnTime, CommunicationInterval, ComTime;
UINT32 GSMStatusFlags;
BYTE WaitForGsmRecTimeout, GSMRecTimer;
UINT16 HEADcnt;
/* End of the GPRS Parameters */

/* Variables For MQTT Parameters */
BYTE SubscriptionDone, SubscriptionIndex, SubscriptionFlag[C_MaxNumOfSubTopics];
BYTE HeaderByte, MqttRcvBuff[800], PublishTopic[12], SubTopic[12];
UINT16 Read_SeqNo; 
UINT32 RecordSequenceNumber; 
/* End of the MQTT Parameters */

/* Variables For RS485 Parameters */
BYTE RS485Param[400], RS485InputDataType[100], R485MsgStatus;                   // Maximum 100 Parameters - worst case float format
volatile BYTE RS485RawDataBuf[C_RS485DataBufLength], RS485RcvCount, RS485RcvCounter;   // To Store value read from slaves
BYTE RS485LenIndex[20], RS485QueryCount, RS485TxBuf[8], RS485MsgReceived, RS485RcvBuf[C_RS485DataBufLength], MaxQueryCount;
BYTE MaxRS485Metrics, RSMetric[100], RS485SlaveID ;   
UINT16 RS485WordsExpected, RS485BufPos, RS485MetricDataLength; 
UINT32 UnitID, RTUStatusChangeDateTime;
/* End of the RS485 Parameters */

/* Variables For Application Parameters */
BYTE  RunSlot, Anode, LEDBuf[2], CurStat, MQTTCurStat, ModemStatus1, CommRetryCounter, GsmPowerONOFFTimer, SystemMode;
UINT16 SystemSettings, InterruptCounter, HalfASecondCounter, PeriodicSMSConfig, EventSMSConfig;
/* End of the Application Parameters */

/* Variables Allocating For Bool */
volatile bool SendOutputStatusFlag, SendAlarmStatusFlag, SendAllParamToServer, SendHealthStatusToServerFlag, SendDayRecToServerFlag, SendPerRecToServerFlag;
volatile bool NewSubscription, PerfectInterval, FlowCalcFlag, ModeChg, SuccessFullSub, UpdateTimefromModem, HalfASecondFlag;
volatile bool UpdateTimefromServer, GSMCommunicateFlag, ConnectionFlag, SMSFlag, ModemNetwork, AlwaysConnection, PrevSMSState;
volatile bool DayRecFlag, PerRecFlag, TFRecFlag, AlrmRecFlag, Refresh_1sFlag, AlarmStatus, OutputStat, PrevState;
volatile bool ExtendedKey, KeyIn, LCDAccess,LCDCmd, BCDCarry, RFZ, ChannelDisp, LCDCommand;
volatile bool UpdateTimeServerParam, PeriodicSMSFlag, SendModeOfOperationFlag;
/* End of the Bool variables */

/* Structure Declaration */
// RS485
RS485ParamStruct                RS485Query[20];
// Record Handling
RECORD_VARIABLES                PerRecStruct, DayRecStruct;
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

/* End of the Structure Declaration */

/* End of the RAM Variables */

/* Variables in ROM */

// Messages					****** 00 ******    ****** 01 ******    ****** 02 ******    ****** 03 ******
BYTE const Msg0[28][17] =   {" GSV MicroTech  ", "PLC100V1.0 00011", "V1.0 MemChk Pass", "V1.0 MemChk Fail",    // 0-3
                            "D-Cnfrm P-Cancel", "Program Options ", "All Sys. Normal ", "Reset CPU?      ",     // 4-7
                            "Reading Inputs..", "Ack. Alarms?    ", "   Disabled     ", "     Enabled    ",     // 8-11
                            "Adj. Brightness ", "Time:  xx:xx:xx ", "Date:  xx:xx:xx ", "Event#:         ",     // 12-15
                            "Modem Status    ", "Please wait...  ", "Ent. Value below", "UPLOADING...    ",     // 16-19
                            "Invalid WORD!   ", "D-Canl   P-Cnfrm", "Enter Password! ", "Factory Reset?  ",     // 20-23				
                            "Invalid Password", "Resetting Memory", "Ch# XX?         ", "Parameter#      "};    // 24-27

// Screens				    ****** 00 ******    ****** 01 ******    ****** 02 ******    ****** 03 ******
BYTE const Msg1[16][17] =  {"AN# :           ", "FR# :           ", "TF#             ", "I/p:            ",      // 0-3
                            "O/p:            ", "Alarms...       ", "Date/Time:      ", "Modem:          ",     // 4-7
                            "Ent.ParamVal:   ", "Saving...       ", "ParamNo#        ", "xxxxx"           ,     // 8-11					   
                            "State:          ", "Status          ", "    .   .   .   ", "                "};    // 12-16

BYTE const LineAddr[2] = {0x80, 0xc0};
BYTE const ADCChannel[8] = {14,13,12,11,10,9,8,7};
UINT16 const Pow10[4] = {1, 10, 100, 1000};

/* End of the Variables in ROM */

/* Function Declaration */
void Initialize_Processor();
void ConfigureGlobalVariables();
void EnableADC();
void EnableI2C();
void EnableUART();
void EnableRS485();
void WelcomeMessage();
void ReadConstants();
void Init_Buffer_handling();
void InitGPRS();
void CheckTimings(BYTE Mode ,UINT16 TimeInterval);
void CalculateValues();
void CheckSP();
void LogRecords();
void DisplayLCD(void);
void SetLED();
void EnableInterrupts();
void SetOutputs();
void LogDayRecord(BYTE *LogBuffPtr);
void CreatePeriodicRecSnap(BYTE *LogBuffPtr);
void LogTFRecord(BYTE *LogBuffPtr);
void PrtSMsg(BYTE LineNo, UINT16 EEPROMAddr);
void ClearLine(BYTE LineNo);
void PrtChr(BYTE db);
void PrtCmd(BYTE Cmd);
void Init_LCD(void);
void DMsg(BYTE LineNo, BYTE MsgID, UINT16 MsgNo);
unsigned char PowerOnModem();
unsigned char PowerOFFModem();
void DisplayValue(BYTE InputType, BYTE LineNo, float Value, BYTE dp);
void Bin2BCD(UINT32 BinVal);
void DspVal(BYTE i, BYTE j);
void DspSMSVal(BYTE i, BYTE j, BYTE *BuffPtr);
void SendRS485Query(void);                                                      
void ParseRS485Msg(void);
void CalcRecPointers();
void ConvertRS485Data(void);
void DisplayUnsigned(BYTE LineNo, UINT32 Value, BYTE dp);
void DisplaySigned(BYTE LineNo, INT32 Value, BYTE dp);
void SBin2BCD(INT32 BinVal);
void UpdateFlow(void);
void DisplayFloat(BYTE LineNo, float Value, BYTE dp);
BYTE Make8(UINT32 Data, BYTE Offset);
BYTE ConvertToPower(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr);
BYTE ConvertToFloat(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr);
BYTE ConvertToUINT16(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr);
BYTE ConvertToUINT32(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr);
void HandleKeyPress(void);
void HandleModemCommunication(void);
BYTE HandleMQTTCommunication(void);
BYTE LoadPeriodicHeader(unsigned char *BufPtr, UINT32 SeqNo);
BYTE LoadPerData(BYTE *BuffPtr , BYTE *TempCopyBuff, BYTE NoOfRecords);
void LoadParamTitle();                                                          
void DispDateTime(unsigned char Line, DateTimeStruct *Dt);
void Load_MQTTParam();
BYTE CreateAlarmMessage(AlarmCredit AlmCdts);
BYTE CreateHealthReport(BYTE *LogBuf);
BYTE CreateOutputMessage(OutPutCredits OUTPutsCrdts);
BYTE CreateCriticalParamSnap(BYTE *LogTempBuff);
void UpdateAnalog(void);
BYTE HardwarePulseAlignment(UINT16 Val);
void CalibrateMenu(UINT16 ParamID);
void SetRTC(void);
void GetIPAddress(UINT16 ParamID);
AppDataStruct GetAddressDataType(UINT16 ParamNo);
UINT16 AnalyseTheData(MQTT_RETURNABLES *Returnables);
UINT16 ReplyToRead(BYTE *RawPtrBuf, BYTE *PayloadPtr);
UINT16 ReplyToWrite(BYTE *RawPtrBuf, BYTE *PayloadPtr, UINT16 TotalPayLen);
BYTE CheckMessageCount(void);
void ShowIO(void);
void UpdateDigital(void);
void FindNextAlarm(void);
void DispAlarms(BYTE LineNo);
void PgmMode(void);
void PgmCx(BYTE DataTyp, UINT16 ParamAddr, BYTE MinVal, BYTE MaxVal);
BYTE GetPassword(void);
void GetMeATopic(BYTE TopicFun);
void SetDefaultComParam();
void ProgramIP(UINT16 MenuNo);
void CreateSMSToSend(BYTE *UserSmsBuff);
void EraseRecord(void);
void HandleRS485Msg(void);
BYTE PreparePacketise(BYTE HB, BYTE *Buffer);
BYTE PrepareResponseForCommand(BYTE *RawPtrBuf);
void DisplayModemResText();
void DisplayMQTTResText();
void GetText(UINT16 ParamID);
void GetUserNum32(UINT16 ParamID, BYTE DP);
BYTE SetDigitVal(BYTE FunType, BYTE MaxVal, BYTE MinVal, BYTE CurVal);
void GetUserNum16(UINT16 ParamID, BYTE DP);
BYTE GetDPFrmParamID(UINT16 Menu);
void Load_GPRSParam();
void HandleCommunication(void);
void LoadNISTServerParam(void);
void UpdateTotalFlow(BYTE RecordRtrn);
void ModemDiag();




int main(void) {
    Initialize_Processor(); 
    while (1) {
       if(Refresh_1sFlag){
            Refresh_1sFlag = CLEAR;
            ReadRTC_ISL1208(&DateTime);                                         // Update Time
            CheckTimings(0,LogInterval);                                        // Check the time for Log Records
            CheckTimings(1,CommunicationInterval);                              // Check the time for GPRS Comm Interval
            CheckTimings(2,SMS_Log_Min);                                        // Check the time for SMS Interval
            CalculateValues();                                                  // Calculates the various analog and digital values 
            UpdateFlow();                                                       // Update RF
            LogRecords();
            CheckSP();                                                          // Check all set points and relay to operate
            SetLED();                                                           // Set/Clear LED's
            SetOutputs();                                                       // Relay outputs
            DisplayLCD();
            if(Bit_test(SystemSettings,1)){                                     // RS485 Master Mode
                ParseRS485Msg();                                                // Parse any existing response 
                SendRS485Query();                                               // Send next RS485 Query
            }
            else{ HandleRS485Msg();  }                                          // RS485 Slave Mode
        }
        if(GSMCommunicateFlag){                                             // Flag according to the User time interval
            if(HalfASecondFlag){
                HalfASecondFlag = 0;
                HandleCommunication();
            }
        }
        HandleKeyPress();
    }
    return 0;
}

/* Function SetOutputs() - Sets output relays and triggers a change response to server */
void SetOutputs() {
//    BYTE ChangeByte;
    unsigned char i, RelayOutputs;
	i = RelayOutputs = 0;
    // Application Logic here
    // code here to output relays
    if (Bit_test(Outputs, 0))PORTE |= 0x080;
    else PORTE &= ~0x080;
    if (Bit_test(Outputs, 1))PORTE |= 0x040;
    else PORTE &= ~0x040;
    if (Bit_test(Outputs, 2))PORTE |= 0x020;
    else PORTE &= ~0x020;
    if (Bit_test(Outputs, 3))PORTE |= 0x010;
    else PORTE &= ~0x010;
    if (Bit_test(Outputs, 4))PORTE |= 0x08;
    else PORTE &= ~0x08;
    if (Bit_test(Outputs, 5))PORTE |= 0x04;
    else PORTE &= ~0x04;
    if (Bit_test(Outputs, 6))PORTE |= 0x02;
    else PORTE &= ~0x02;
    if (Bit_test(Outputs, 7))PORTE |= 0x01;
    else PORTE &= ~0x01;
}
/* End Function SetOutputs() */

/* Initialize_Processor() - Config the Controller */

void Initialize_Processor() {
    // Clock Configurations
    CLKDIV = 0b0000000000000000;                                                // Setting Fosc = 8*4(PLL)	- 32MHz
    // Analog Channels
    ANSA = 0b0000000000000000;
    ANSB = 0b1111111111110000;
    ANSD = 0b0000000000000000;                                                  // All Digital
    ANSE = 0b0000000000000000;                                                  // All Digital
    ANSG = 0b0000000000000000;                                                  // All Digital
    // Configure Input Output Ports		
    TRISA = 0b0000000000000000;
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
    RPINR18 = 0x0015;                                                           // UART 1 - GSM and GPRS
    RPOR5 = 0x0300;
    RPINR19 = 0x0013;                                                           // UART 2 - RS485
    RPOR13 = 0x0005;
    RPOR6 = 0x1200;                                                             // Backlight PWM
    FlowCalcFlag = 0;                                                           // Flag to calculate TF in Interrrupt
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
    Init_Ext_EEPROM_Source((WriteI2C)WriteI2C1, (ReadI2C)ReadI2C1, 0xae, 0xa0, 0xa4, 0xaa);
    Init_LCD();
    Init_RTC_Stack((EWriteI2C)WriteI2C1, (EReadI2C)ReadI2C1);                                        // Configure RTC
    InitRTC_ISL1208();
    // Welcome message and first time power up
    WelcomeMessage();                                                           // First time power up and other startup variable init
    OC1R = Read_Ext_EEPW(0x9e);
    // Read all settings into memory
    ReadConstants();                                                            // Indicate configuration as well as system setup
    FlowCalcFlag = 1;                                                           // Flag to calculate TF in interrupt
    // Initialize Buffer - Above settings is required to calculate periodic and other buffer record length.
    Init_Buffer_handling();
    InitGPRS();
}
/* End Function Initialize_Processor() */

/* Function CheckSP()- Checks Analog, Flow setpoints and sets alarm bits */
// Inputs: ANSPMode[8] - Setpoint analog warning, ANAlmMode[8] - Setpoint Analog Alarms, RFSPMode[8] - Flow Alarms
// SP: ANSPL[8]-Low Level Warning, ANSPH[8]-High level Warning, ANSPLL[8]-Low Level Alarm, ANSPHH[8]- High Level Alarm
// SP: RFSPL[8] - Low level FR Alarm, RFSPH[8] - High Level FR Alarm
// Outputs: ANWarningFlags for ANalog warnings (8 bits), Alarms[0] for Analog Alarms, Alarms[1] for Flow Alarms

void CheckSP(void) {

    BYTE i, j , TotRelayUsedForSetPt, RelaysON, RelaysOFF, tmp8, T8;
    BYTE AlAlarm;
//    UINT16 T16;
    
    // SPMode: 0-Nop, 1-O/P Below SPL, 2-O/P Above SPH, 3-O/P Below SPH or above SPH, 4-O/p When between SPL and SPH
    // 5-O/p below SPL and OFF when above SPH, 6-O/p above SPH and OFF below SPL
    i = RelaysON = RelaysOFF = TotRelayUsedForSetPt = 0;                        // 4 Analog Channels
    do {
        // Analog Warning Setpoints
        if ((ANSPMode[i]) && (ANSPMode[i] < 7)) {
            if (ANSPMode[i] < 4) {                                              // Condition 1,2,3
                Alm1 = 0;
                if (Bit_test(ANSPMode[i], 0)) {
                    if (Analog[i] < ANSPL[i])Alm1 = 1;
                }                                                               // Below SPL
                if (Bit_test(ANSPMode[i], 1)) {
                    if (Analog[i] > ANSPH[i])Alm1 = 1;
                }                                                               // Above SPH
                if (Alm1){
                    ANWarningFlags = Bit_Set(ANWarningFlags, i);
                }
                else ANWarningFlags = Bit_Clear(ANWarningFlags, i);
            } else if (ANSPMode[i] == 4) {                                      // >SPL and <SPH
                if ((Analog[i] > ANSPL[i]) && (Analog[i] < ANSPH[i])){
                    ANWarningFlags = Bit_Set(ANWarningFlags, i);
                }
                else ANWarningFlags = Bit_Clear(ANWarningFlags, i);
            } else if (ANSPMode[i] == 5) {                                      // Normal Pump Action
                if (Bit_test(AlmFlag1, i)) {
                    if (Analog[i] > ANSPH[i]){ ANWarningFlags = Bit_Clear(ANWarningFlags, i); }
                }                                                               // Pump Already ON - Make it OFF
                else {
                    if (Analog[i] < ANSPL[i]){ ANWarningFlags = Bit_Set(ANWarningFlags, i);}
                }                                                               // Pump Already OFF - Make it ON
            } else if (ANSPMode[i] == 6) {                                      // Inverse Pump Action
                if (Bit_test(AlmFlag1, i)) {
                    if (Analog[i] < ANSPL[i]){ ANWarningFlags = Bit_Clear(ANWarningFlags, i); }
                }                                                               // Pump Already ON - Make it OFF
                else {
                    if (Analog[i] > ANSPH[i]){ ANWarningFlags = Bit_Set(ANWarningFlags, i); }
                }                                                               // Pump Already OFF - Make it ON
            }
        } else {
            ANWarningFlags = Bit_Clear(ANWarningFlags, i);
        }

        // Relay Operation based on warnings
		if(ANSPRelay[i]){
			if(Bit_test(ANWarningFlags, i)){RelaysON = Bit_Set(RelaysON, (ANSPRelay[i]-1));}	// Relay ON
			else{ RelaysOFF = Bit_Set(RelaysOFF, (ANSPRelay[i]-1));	}						// Relay OFF
            TotRelayUsedForSetPt = Bit_Set(TotRelayUsedForSetPt, (ANSPRelay[i]-1));
		}
        
        // Analog Alarm Setpoints
        if ((ANAlmMode[i]) && (ANAlmMode[i] < 7)) {
            if (ANAlmMode[i] < 4) {                                             // Condition 1,2,3
                Alm1 = 0;
                if (Bit_test(ANAlmMode[i], 0)) {
                    if (Analog[i] < ANSPLL[i])Alm1 = 1;
                }                                                               // Below SPLL
                if (Bit_test(ANAlmMode[i], 1)) {
                    if (Analog[i] > ANSPHH[i])Alm1 = 1;
                }                                                               // Above SPH
                if (Alm1)Alarms[0] = Bit_Set(Alarms[0], i);
                else Alarms[0] = Bit_Clear(Alarms[0], i);
            } else if (ANAlmMode[i] == 4) {                                     // >SPL and <SPH
                if ((Analog[i] > ANSPLL[i]) && (Analog[i] < ANSPHH[i])){ Alarms[0] = Bit_Set(Alarms[0], i); }
                else { Alarms[0] = Bit_Clear(Alarms[0], i); }
            } else if (ANAlmMode[i] == 5) {                                     // Normal Pump Action
                if (Bit_test(AlmFlag2, i)) {
                    if (Analog[i] > ANSPHH[i]){ Alarms[0] = Bit_Clear(Alarms[0], i); }
                }                                                               // Pump Already ON - Make it OFF
                else {
                    if (Analog[i] < ANSPLL[i]){ Alarms[0] = Bit_Set(Alarms[0], i); }
                }                                                               // Pump Already OFF - Make it ON
            } else if (ANAlmMode[i] == 6) {                                     // Inverse Pump Action
                if (Bit_test(AlmFlag2, i)) {
                    if (Analog[i] < ANSPLL[i]){ Alarms[0] = Bit_Clear(Alarms[0], i);}
                }                                                               // Pump Already ON - Make it OFF
                else {
                    if (Analog[i] > ANSPHH[i]){ Alarms[0] = Bit_Set(Alarms[0], i); }
                }                                                               // Pump Already OFF - Make it ON
            }
        } else {
            Alarms[0] = Bit_Clear(Alarms[0], i);
        }
        
    // Relay Operation based on Alarms
		if(ANAlmRelay[i]){
			if(Bit_test(Alarms[0], i)){ RelaysON = Bit_Set(RelaysON, (ANAlmRelay[i]-1));	}	// Relay ON
			else{ 
                RelaysOFF = Bit_Set(RelaysOFF, (ANAlmRelay[i]-1));							// Relay OFF
            }
            TotRelayUsedForSetPt = Bit_Set(TotRelayUsedForSetPt, (ANAlmRelay[i]-1));
        }
		

        // Flow Setpoints
        if ((RFSPMode[i]) && (RFSPMode[i] < 7)) {
            if (RFSPMode[i] < 4) {                                              // Condition 1,2,3
                Alm1 = 0;
                if (Bit_test(RFSPMode[i], 0)) {
                    if (RF[i] < RFSPL[i])Alm1 = 1;
                }                                                               // Below SPL
                if (Bit_test(RFSPMode[i], 1)) {
                    if (RF[i] > RFSPH[i])Alm1 = 1;
                }                                                               // Above SPH
                if (Alm1){ Alarms[1] = Bit_Set(Alarms[1], i); }
                else { Alarms[1] = Bit_Clear(Alarms[1], i); }
            } else if (RFSPMode[i] == 4) {                                      // >SPL and <SPH
                if ((RF[i] > RFSPL[i]) && (RF[i] < RFSPH[i])){ Alarms[1] = Bit_Set(Alarms[1], i);}
                else { Alarms[1] = Bit_Clear(Alarms[1], i);}
            } else if (RFSPMode[i] == 5) {                                      // Normal Pump Action
                if (Bit_test(AlmFlag3, i)) {
                    if (RF[i] > RFSPH[i]){ Alarms[1] = Bit_Clear(Alarms[1], i);}
                }                                                               // Pump Already ON - Make it OFF
                else {
                    if (RF[i] < RFSPL[i]){ Alarms[1] = Bit_Set(Alarms[1], i);}
                }                                                               // Pump Already OFF - Make it ON
            } else if (RFSPMode[i] == 6) {                                      // Inverse Pump Action
                if (Bit_test(AlmFlag3, i)) {
                    if (RF[i] < RFSPL[i]){ Alarms[1] = Bit_Clear(Alarms[1], i); }
                }                                                               // Pump Already ON - Make it OFF
                else {
                    if (RF[i] > RFSPH[i]){ Alarms[1] = Bit_Set(Alarms[1], i); }
                }                                                               // Pump Already OFF - Make it ON
            }
        } else {
            Alarms[1] = Bit_Clear(Alarms[1], i);
        }
        // Relay Operation based on Flow Alarms
		if(RFSPRelay[i]){
			if(Bit_test(Alarms[1], i)){
                RelaysON = Bit_Set(RelaysON, (RFSPRelay[i]-1));	// Relay ON
            }
			else {
                RelaysOFF = Bit_Set(RelaysOFF, (RFSPRelay[i]-1));						// Relay OFF
            }
            TotRelayUsedForSetPt = Bit_Set(TotRelayUsedForSetPt, (RFSPRelay[i]-1));
		}
    } while(++i < 8);

	// Set Output Flags
	i = 0;																		// Relays not configured for local can be used for remote ON/OFF
	do{																			// Set or clear only relays that are configured for local operation
		if(Bit_test(RelaysON, i)){
            Outputs = Bit_Set(Outputs, i);
        }
		if(Bit_test(RelaysOFF, i)){
           Outputs = Bit_Clear(Outputs, i);
        }
	}while(++i < 8);

    tmp8 = Outputs;
    if(!SendOutputStatusFlag){
        T8 = tmp8 ^ PrevOutputs;
        if(T8){
            OPANVal = Analog[0];
            OPDate = MakeDate32(&DateTime);
            i = OutputsON = OutputsOFF = 0;
            do{
                if(Bit_test(TotRelayUsedForSetPt,i)){
                    if(Bit_test(T8,i)){
                        if(Bit_test(tmp8,(i))){
                            OutputsON = Bit_Set(OutputsON,i);
                        }
                        else{
                            OutputsOFF = Bit_Set(OutputsOFF,i);
                        }
                    }
                    SendOutputStatusFlag = 1; 
                }
            }while(++i < 8);
            PrevOutputs = tmp8; 
        }
    }

    i = 0;                                                                      // To load the SMS For the user
    do{
        j = 0;
        do{
            if(Bit_test(Alarms[i], j)){
                if(!Bit_test(SMSAlarms[i],j)){
                    SMSAlarms[i]  = Bit_Set(SMSAlarms[i], j);
                    SENDAlmSMS[i] = Bit_Set(SENDAlmSMS[i], j);
                    SMSFlag = SET;
                }
            }
            else{
                SMSAlarms[i] = Bit_Clear(SMSAlarms[i], j);
            }
        }while(++j < 8);
    }while(++i < 6);
    
    
    // Trigger event to send a Alarm set/clear status to server
    if(!SendAlarmStatusFlag){
        j = 0;
        do{
            AlAlarm    = Alarms[j]; 
            T8 = AlAlarm ^ PrevAlAlarm[j];
            if(T8){
                ALANVal    = Analog[0]; 
                ALDate = MakeDate32(&DateTime);
                SendAlarmStatusFlag = 1;
                i = AlarmsON[j] = AlarmsOFF[j] = 0;
                do{
                    if(Bit_test(T8,i)){
                        if(Bit_test(AlAlarm,i)){                            
                            AlarmsON[j] = Bit_Set(AlarmsON[j],i);
                            AlAlarmON = 1;
                        }
                        else{
                            AlarmsOFF[j] = Bit_Set(AlarmsOFF[j],i);
                            AlAlarmOFF = 1;
                        }
                    }
                }while(++i < 8);
                PrevAlAlarm[j] = AlAlarm;
            }
        }while(++j < 6);
    }
}
/* End Function CheckSP() */

/* Function WelcomeMessage() - Loads all defaults into EEPROM for first time power up and displays initial messages */

void WelcomeMessage(void) {
    BYTE i, T8;
    UINT16 T16;
    ClearLine(0);
    ClearLine(1);
    DMsg(0, 0, 0);                                                              // GSV MicroTech
    DMsg(1, 0, 1);                                                              // ICG100V5.2 01043
    Delay_ms(100);
    i = Read_Ext_EEPB(0xE00);                                                   // Dummy read to clear I2C Channel
    Delay_ms(10);
    i = Read_Ext_EEPB(0xE00);
    if (i == 0xab)DMsg(1, 0, 2);                                                // OK
    else {
        DMsg(1, 0, 3);                                                          // Memory Check Failed
        // code here to Load Defaults, Zero out or maximuze the rest
        T16 = 0;                                                                // Load Default values
        do {
            Write_Ext_EEPW(T16, 0);
            T16 += 2;
            Write_Ext_EEPW(T16,0xFF);
            T16 += 2;
        } while (T16 < 0x40);
        
        T16 = 0x40;
        do{
            Write_Ext_EEPW(T16,0);                                                // Relay output
            T16 += 2;
        }while(T16 < 0x90);
        
        Write_Ext_EEPW(0x90,7);
        Write_Ext_EEPW(0x92,7936);
        Write_Ext_EEPW(0x94,0x482);
        Write_Ext_EEPW(0x96,15);
        Write_Ext_EEPW(0x98,0x3000);
        Write_Ext_EEPW(0x9a,0x0055);
        
        Write_Ext_EEPW(0xd0,0);                                                 // Flow in litre or m3
        
        T16 = 0xa0;                                                             // Next Starting address
        do {
            ClrWdt();
            Write_Ext_EEPW(T16, 0);                                             // Process Min
            T16 += 2;
            Write_Ext_EEPW(T16, 200);                                           // Process Min
            T16 += 2;
        } while (T16 < 0xbe);
        
        T16 = 0xc0;
        do {
            Write_Ext_EEPW(T16,1000);                                             // Flow Parameters
            T16 += 2;
        } while (T16 < 0xce);

        
        Write_Ext_EEPW(0xd2, 21845);                                            // Analog DP
        Write_Ext_EEPW(0xd4, 21845);                                            // Flow DP
        
        SetDefaultComParam();                                                   // Write the default string value
        
        T16 = 0x750;
        do{
            Write_Ext_EEPDW(T16, 0);
            T16 += 4;
        }while(T16 < 0x79f);
        
        T16 = 0x668;
        do{
            Write_Ext_EEPW(T16,3);
            T16 += 2;
        }while(T16 < 0x677);
        
        T16 = 0x678;
        do{
            Write_Ext_EEPW(T16,2);
            T16 += 2;
        }while(T16 < 0x687);
        
        T16 = 0x498; T8 = 123;
        do{
            Write_Ext_EEPDW(T16,T8++);
            T16 += 4;
        }while(T16 < 0x4b7);
        
        T16 = 0x4b8; T8 = 250;
        do{
            Write_Ext_EEPDW(T16,T8++);
            T16 += 4;
        }while(T16 < 0x4d7);
        
        Write_Ext_EEPW(0xd6,1);                                                 // max.rs485 metrics
        Write_Ext_EEPB(0xd04,C_AutoMode);
        SendAllParamToServer = 1;                                               // Sends all application related constants to server using MQTT-ReadParam structure
        SendText_UART1_24Series((BYTE*)"AT+CTZU=3\r\n");                        //AutoUpdate Date/Time From server
        Delay_ms(1000);
        Write_Ext_EEPB(0xE00, 0xab);
        /*SMs Settings*/
        Write_Ext_EEPW(0x812,0);
        Write_Ext_EEPDW(0xD00,0);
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
    Buffer_Credential.WritePage_Ptr = (WritePageMem)Eeprom_Page_write;
    Buffer_Credential.ReadByte_Ptr = (ReadBytMemory)Read_Ext_EEPB;
    Buffer_Credential.ReadPage_Ptr = (ReadPageMem)Eeprom_Page_read;
    Buffer_Credential.Status = &BuffStatus;

    Init_BufferStack(&Buffer_Credential);                                       // Init Buffer Handling Stack
    // Initialize objects for TFRec, Periodic, Day, Alarm records
    RecordVal = InitRecPointers(C_TfRecord, &PerRecStruct, &TFRecStruct, GsmTxBuff);
    InitRecPointers(C_PeriodicRecord, &PerRecStruct, &TFRecStruct, GsmTxBuff);
    InitRecPointers(C_DayRecord, &DayRecStruct, &TFRecStruct, GsmTxBuff);
    
    UpdateTotalFlow(RecordVal);

}
/* End Function Init_Buffer_handling() */

/* Function CalcRecPointer() - To calculate the TF/Periodic/Day/Alarm record pointer*/
void CalcRecPointers() {
    UINT16 T16;
    UINT32 T32; 

    /**
     * TF Record Storage for Power Fail
     */
    TFRecStruct.StartAddr = C_TFPFStorageStartAddress;
    if (NoOfDigitalChannelEnabled) {
        TFRecStruct.RecSize = (NoOfDigitalChannelEnabled * 4) /* TF(4)*/ + 4 /*Date & Time*/ + 2 /*CRC*/;
        T16 = TFRecStruct.RecSize * C_TFBufferRecSize;                          // 60 Records - Withstand upto 11.4 years
        TFRecStruct.EndAddr = T16 + TFRecStruct.StartAddr;                      // 61st record Start address
    } else {
        TFRecStruct.EndAddr = TFRecStruct.StartAddr;
    }                                                                           //Start address of the Day Record
    /**
     * Day Record
     */
    DayRecStruct.StartAddr = TFRecStruct.EndAddr;                               // Add this with TFStorage Last Address
    if (NoOfDigitalChannelEnabled) {
        DayRecStruct.RecSize = (NoOfDigitalChannelEnabled * 4) + 2 /*DD MM YY */ + 2 /* CRC */;
    } else DayRecStruct.RecSize = 0;
    T16 = DayRecStruct.RecSize * 60;                                            // 60 Records
    DayRecStruct.EndAddr = T16 + DayRecStruct.StartAddr;                        // 61st record address
    DayRecStruct.ReadbyteLoc = (NoOfDigitalChannelEnabled * 4) - 1;
    /* CRC */
    DayRecStruct.TotNumOfRecords = 1;
    DayRecStruct.Readbit = 7;
    DayRecStruct.BlockToSend = 1;


    /**
     * Periodic Record
     */
    // Calculate the No of channels selected for analog
    //Calculate PeriodicStorageStartaddress
    PerRecStruct.StartAddr = DayRecStruct.EndAddr;
    //Calculate PerRecord size
    // Flow Channels in Bytes(RF(4),TF(4))
    // Analog Channel Bytes(float variable))
    PerRecStruct.RecSize = 4/* Datetime*/ + (NoOfAnalogChannelEnabled * 4) /* Analog */ + (NoOfDigitalChannelEnabled * 8)/* Flow */+ RS485MetricDataLength  + 2 /*CRC*/; // Calculate the No of bytes to be stored during periodic record storage
    //calculate ToatlPeriodirecords
    T32 = C_EEPROMLastAddress - PerRecStruct.StartAddr;                         // First Calculate the No of bytes allocated in EEPROM
    PerRecStruct.TotNumOfRecords = T32 / PerRecStruct.RecSize;                  // Now the Records That can be accommodated in that space
    //Calculate PerRecEndAddress
    PerRecStruct.EndAddr = C_EEPROMLastAddress - (T32 % PerRecStruct.RecSize);
    //ReadByte Location of Periodic Record
    PerRecStruct.ReadbyteLoc = 0;

    PerRecStruct.Readbit = 7;
    PerRecStruct.BlockToSend = 1;                                               //Block length is need to discuss


}
/* End Function CalcRecPointers() */

/* Function SendRS485Query() - Sends Cyclic 20 queries 1 per call */
void SendRS485Query(void) {
    UINT16 CRC;

    if (Bit_test(Alarms[4], 4)) {
        RS485QueryCount = RS485WordsExpected = RS485BufPos = 0;
    }                                                                           // Buffer position initialized for length error        
    if (++RS485QueryCount > MaxQueryCount) {
        RS485QueryCount = RS485BufPos = RS485WordsExpected = 0;
    }                                                                           // Buffer position initialized
    RS485TxBuf[0] = RS485Query[RS485QueryCount].SlaveID;                        // Slave ID
    RS485TxBuf[1] = RS485Query[RS485QueryCount].ReadWriteCmd;                   // Read / Write Function
    RS485TxBuf[2] = Make8(RS485Query[RS485QueryCount].StartAddress, 1);         // MSB of Address
    RS485TxBuf[3] = Make8(RS485Query[RS485QueryCount].StartAddress, 0);         // LSB of Address
    RS485TxBuf[4] = 0;                                                          // MSB of length
    RS485TxBuf[5] = RS485Query[RS485QueryCount].Length;                         // LSB of Length
    CRC = CalcCRC((BYTE *)&RS485TxBuf, 6);                                              // CRC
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
    }
    // Parse Words and put in buffer
    if (RS485MsgReceived) {                                                     // Parse now
        i = 0;
        do {
            if (RS485BufPos < C_RS485DataBufLength) {                           // To prevent overflow
                RS485RawDataBuf[RS485BufPos++] = RS485RcvBuf[i + 3];
            } 
            else {
                Alarms[4] = Bit_Set(Alarms[4], 4);                              // Buffer Length Exceeded - Should be cleared by user
                break;
            }
        } while (++i < DataBytesExpected);
        ConvertRS485Data();
    }
}

/* Function ConvertRS485Data() - Converts raw words received to metric data */
void ConvertRS485Data(void) {
    BYTE i, *ResultPtr, *Ptr8, Offset = 0, WriteIndex, *InputDataTypePtr;
    ResultPtr = (BYTE *)RS485Param;                                                     // Start of result register
    Ptr8 = (BYTE *)RS485RawDataBuf;                                                     // Start Position of RS485 Raw buffer
    InputDataTypePtr = RS485InputDataType;
    i = WriteIndex = 0;
    do {
        // Convert data as per metric selected
        if ((RSMetric[i] == 1) || (RSMetric[i] == 9)) {                         // Date/Time and all 32 bit numbers
            Offset = ConvertToUINT32(Ptr8, InputDataTypePtr, ResultPtr);        // Take Data from Ptr8, convert as per input type and save it to ResultPtr. This function know how many words to take depending on RS485RcvMetric
            WriteIndex = 4;                                                     // Result is 4 bytes
            InputDataTypePtr++;
        } else if (RSMetric[i] == 13) {                                         // Power structure
            Offset = ConvertToPower(Ptr8, InputDataTypePtr, ResultPtr);
            WriteIndex = 60;                                                    // 60 bytes after conversion
            InputDataTypePtr += 15;
        } else if ((RSMetric[i] < 8) || ((RSMetric[i] > 9) && (RSMetric[i] < 14))) { // RF - Level: All Float
            Offset = ConvertToFloat(Ptr8, InputDataTypePtr, ResultPtr);
            WriteIndex = 4;                                                     // Result is 4 bytes
            InputDataTypePtr++;
        } else if ((RSMetric[i] == 8) || ((RSMetric[i] > 13) && (RSMetric[i] < 18))) { // Flags, IntNumbers 16 bit
            Offset = ConvertToUINT16(Ptr8, InputDataTypePtr, ResultPtr);
            WriteIndex = 2;                                                     // 2 bytes
            InputDataTypePtr++;
        }
        if (((ResultPtr + WriteIndex) >= ((BYTE *) RS485Param + 400)) || ((Ptr8 + Offset) >= ((BYTE *) RS485RawDataBuf + 200))) { //Check Point For both ResultPtr and Ptr8
            Alarms[4] = Bit_Set(Alarms[4], 4);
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
    BYTE i, j, *TmpPtr, Offset = 0, InputType, DP, TempBuf[4];
    UINT16 T16;
    INT16 ST16;
    INT32 ST32, T32;
    float f;

    // Convert Voltage[3], Current[3], KW[3], KVA[3], PF, Frequency, Energy
    i = 0;                                                                      // Convert Voltage, Current, KW, KVA - 3 phases each
    do {
        DP = *DataType & 0x03;                                                  // LSB h
        InputType = *DataType;
        InputType >>= 2;                                                        // Bit2-4 has input data type		
        if (InputType == C_UINT16) {                                            // Input in 16 bit
            DeSerialize16Bit(Ptr8, &T16);
            f = (float) T16;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 2;
            Ptr8 += 2;
        } else if (InputType == C_SINT16) {                                     // Input in signed 16 bit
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
        else if (InputType == C_UINT32) {                                       // Input in 32 bit
            DeSerialize32Bit(Ptr8, (UINT32 *)&T32);
            f = (float) T32;
            f /= Pow10[DP];
            TmpPtr =(BYTE *) &f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 4;
            Ptr8 += 4;
        }
        else if (InputType == C_UINT32MHUL) {                                   // Input in 32 bit for PowerMeter(ACEM Formate)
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
        else if (InputType == C_SINT32) {                                     // Input in signed 32 bit
            TmpPtr = (BYTE *)&ST32;
            j = 0;
            do {
                *TmpPtr++ = *Ptr8++;
            } while (++j < 4);
            f = (float) ST32;
            f /= Pow10[DP];
            TmpPtr = (BYTE *)&f;
            Serialize32BitFloatMSB(ResultPtr, TmpPtr);                          //Results are in stored in the buffer
            Offset += 2;
        }

        else if (InputType == C_Float) {                                      // Input in float
            i = 4;
            while(i--){
                ResultPtr[i] = *Ptr8++;                                         // Store MSB in the ResultPtr
            }
            Offset += 4;
        }
        else if (InputType == C_FloatMSB) {                                      // Input in float
            i = 4;
            TempBuf[1] = *Ptr8++;
            TempBuf[0] = *Ptr8++;
            TempBuf[3] = *Ptr8++;
            TempBuf[2] = *Ptr8++;
            Offset += 4;
        }
        DataType++;                                                             //Increment the pointer for next step
        if (((ResultPtr + 4) >= ((BYTE *) RS485Param + 400)) || (Ptr8 >= ((BYTE *) RS485RawDataBuf + 200))) { //Check Point For the both the ResultPtr and Ptr8
            Alarms[4] = Bit_Set(Alarms[4], 4);
            break;
        } else {
            ResultPtr += 4;
        }
    } while (++i < 11);
    return Offset;
}
/* End Function ConvertToPower() */

/* Function ConvertToFloat() - Converts a datatype given into the metric define and stores in buffer pointed by input pointer */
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
    if (InputType == C_Float) {                                                 // Already in float
        i = 4;
        while(i--){
            ResultPtr[i] = *Ptr8++;                                             // Store MSB in the ResultPtr
        }
        return 4;                                                               // Only 1 Receive data type considered
    }
    else if(InputType == C_FloatMSB){
        ResultPtr[1] = *Ptr8++; 
        ResultPtr[0] = *Ptr8++; 
        ResultPtr[3] = *Ptr8++; 
        ResultPtr[2] = *Ptr8++; 
        return 4;
    }
    else if (InputType == C_UINT32) {                                         // In unsigned 32 bit format
        DeSerialize32Bit(Ptr8, &T32);
        f = (float) T32;
        f /= Pow10[DP];
        TmpPtr = (BYTE *)&f;
        Serialize32BitFloatMSB(ResultPtr, TmpPtr);                                 //Results are in stored in the buffer
        return 4;
    } else if (InputType == C_SINT32) {                                         // In signed 32 bit format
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
    } else if (InputType == C_UINT16) {                                         // Data in unsigned 16 bit form
        DeSerialize16Bit(Ptr8, &T16);
        f = (float) T16;
        f /= Pow10[DP];
        TmpPtr = (BYTE *)&f;
        Serialize32BitFloatMSB(ResultPtr, TmpPtr);                              //Results are in stored in the buffer
        return 2;                                                               // Only 1 considered
    } else if (InputType == C_SINT16) {                                         // Data in signed 16 bit form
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
    return 0;
}
/* End Function ConvertToFloat() */

/* Function ConvertToUINT16() - Converts a datatype given into the metric define and stores in buffer pointed by input pointer */
BYTE ConvertToUINT16(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr) {
    BYTE InputType;

    InputType = *DataType;
    InputType >>= 2;

    if (InputType == C_UINT16) {                                                // Data in unsigned 16 bit format
        ResultPtr[1] = *Ptr8++;
        ResultPtr[0] = *Ptr8++;
        return 2;                                                               // Only 1 considered
    }
    // All other conditions not handled now 
    return 0;                                                                   // Not handled
}

/* End Function ConvertToUINT16() */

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

/* Function ConvertToUINT32() - Converts a datatype given into the metric define and stores in buffer pointed by input pointer */
BYTE ConvertToUINT32(BYTE *Ptr8, BYTE *DataType, BYTE *ResultPtr) {
    BYTE i, *TmpPtr, InputType;
    UINT16 T16 = 0;
    UINT32 T32 = 0;

    InputType = *DataType;
    InputType >>= 2;

    if (InputType == C_UINT32) {                                                // Received data type is 32 bit
        i = 4;
        while(i--){
            ResultPtr[i] = *Ptr8++;                                             // Store MSB First in ResultPtr
        }
        return 4;                                                               // Only 1 receive data type taken
    } else if (InputType == C_UINT16) {                                         // Data in unsigned 16 bit format
        DeSerialize16Bit(Ptr8, &T16);
        T32 = (UINT32) T16;
        TmpPtr = (BYTE *)&T32;
        Serialize32BitFloatMSB(ResultPtr, TmpPtr);                              //Results are in stored in the buffer
        return 2;                                                               // Only 1 word considered
    }
    // All other conditions not handled now
    return 0;                                                                   // Not handled
}
/* End Function ConvertTo32bit() */

/* Function DisplayLCD() - Displays Analog, Flow and RS485 Parameters */
void DisplayLCD(void) {
    BYTE i, *Ptr8, RS485DP[2], RS485DataType[2], RS485index, RS485DataIndex, Val, TemBuf[4];
    UINT16 T16, ScrLine;
    INT16 ST16;
    UINT32 T32;
    INT32 ST32;
    float f;

    if (ModeChg == 1) {                                                         // Display Title / Units
        ClearLine(0);                                                           // Clear First line
        ClearLine(1);                                                           // Clear Second line
        if(Screen == 0){
            
        }
        //Code here to display title and unit
        else if (Screen < 5) {                                                  // Analog Values
            ScrLine = (((Screen-1) *2) * 8) + 0xf8;
            PrtSMsg(0, ScrLine);                                                // Line#1 Title and Units
            PrtSMsg(1, ScrLine + 8);                                            // Line#2 Title and units
        } 
        else if (Screen < 13) {                                                 // Flow Screens
            ScrLine = ((Screen - 5) * 8) + 0x138;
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
        {                                                                  // RS485
            RS485index = Screen - 14;                                           // To find the index of the RS485RawDataBuff
            RS485DataIndex = (RS485index) * 2;
            ScrLine = ((Screen - 14) * 16) + 0x178;
            PrtSMsg(0, ScrLine);                                                // Line#1 Title: Print 4 characters from start location
            PrtSMsg(1, ScrLine + 8);                                            // Line#2 Title
            if(!RS485index){ Index = 0;}
            else {
                i = 0; Index = 0;
                do{
                    RS485DataType[i] = (RS485InputDataType[i] & 0xff) >> 2;
                    if(RS485DataType[i] < 2){
                        Index += 2;
                    }
                    else Index += 4;
                }while(++i < RS485DataIndex); 
            }
            // Calculate the start address of RS485 data, data type and DP
        } 
        if(Bit_test(SystemSettings,11)){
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
        }
         ModeChg = 0;                                                            // Done updating display for screen selected
    }

    // Display Values now
    
    if(Screen == 0){                                                            // To Display the Date and Time & Alarms
        DispDateTime(0,&DateTime);
        DispAlarms(1);                                                  
    }
    else if (Screen < 5) {                                                      // Analog Values / Flow Values
        ScrLine = (Screen-1) * 2;                                               // 2 Analog values per screen
        i = 0;
        do {
            if (Bit_test(ConfiguredANChannels, ScrLine)) {                        // Channel is configured as analog
                DisplayValue(0, i, Analog[ScrLine], DP[ScrLine]);                  // Display in line#1/2, Analog, with DP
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
        if(ScreenTmp < (NoOfAnFlow+NoOfDigFlow)){
            DisplayValue(1,0, RF[ScreenTmp], DP[ScreenTmp + 8]);                  // Flow Rate
            DisplayValue(2,1, TF[ScreenTmp], DP[ScreenTmp + 8]);                  // Total Flow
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
        DisplayModemResText();
        if(GSMEntryState > C_SendData){
            DisplayMQTTResText();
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
        i = 0;
        do {
            RS485DP[ScrLine] = RS485InputDataType[ScrLine] & 0x03;
            RS485DataType[ScrLine] = (RS485InputDataType[ScrLine] & 0xff) >> 2;
            if (RS485DataType[ScrLine] == C_UINT16) {                           // Unsigned int16
                Ptr8 =(BYTE *) &T16;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                DisplayUnsigned(i, (UINT16) T16, RS485DP[ScrLine]);
            } 
            else if (RS485DataType[ScrLine] == C_SINT16) {                      // Signed int16
                Ptr8 = (BYTE *)&ST16;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8 = RS485RawDataBuf[Val++];
                DisplaySigned(i, ST16, RS485DP[ScrLine]);
            } 
            else if (RS485DataType[ScrLine] == C_UINT32) {                      // Unsigned int32
                Ptr8 = (BYTE *)&T32;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8 = RS485RawDataBuf[Val++];
                DisplayUnsigned(i, T32, RS485DP[ScrLine]);
            } 
            else if(RS485DataType[ScrLine] == C_UINT32MHUL){
                TemBuf[1] = RS485RawDataBuf[Val++];
                TemBuf[0] = RS485RawDataBuf[Val++];
                TemBuf[3] = RS485RawDataBuf[Val++];
                TemBuf[2] = RS485RawDataBuf[Val++];
                DeSerialize32Bit((BYTE *)&TemBuf[0], &T32);
                DisplayUnsigned(i, T32, RS485DP[ScrLine]);
            }
            else if (RS485DataType[ScrLine] == C_SINT32) {                      // Signed int32
                Ptr8 = (BYTE *)&ST32;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8 = RS485RawDataBuf[Val++];
                DisplaySigned(i, ST32, RS485DP[ScrLine]);
            } 
            else {                                                              // Float
                Ptr8 = (BYTE *)&f;
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8++ = RS485RawDataBuf[Val++];
                *Ptr8 = RS485RawDataBuf[Val++];
                DisplayFloat(i, f, RS485DP[ScrLine]);
            }
            ScrLine++;
        } while (++i < 2);
    }    
    if(Bit_test(SystemSettings,11)){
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
    }
}
/* End Function DisplayLCD() */

/*PrtSMsg() - To print the character which is stored in the EEPROM*/
void PrtSMsg(BYTE LineNo, UINT16 EEPROMAddr) {
    BYTE i = 0;
    PrtCmd(LineAddr[LineNo]);
    do {

        PrtChr(Read_Ext_EEPB(EEPROMAddr++));                                    // Title
    } while (++i < 4);
    PrtCmd(LineAddr[LineNo] + 0x0c);
    i = 0;
    do {
        PrtChr(Read_Ext_EEPB(EEPROMAddr++));                                    // Units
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
    BYTE Tmp8 = 0, Temp, ST8 = 0;
    UINT16 T16 = 0, TMP1;
    
    if(CheckTimeMinutes != DateTime.Minutes){
        if(Mode == 0){                                                              // MODE 0 - Periodic Record: 1 - GPRS Interval: 2 - SMS Interval
            Tmp8 = PrevLogMin;
            T16 = PrevLogHr;
        }
        else if(Mode == 1){
            Tmp8 = PrevComMin;
            T16 = PrevComHr;
            if(++HealthCounter >= 4){
                HealthCounter =  SET;
                PrevHour = DateTime.Hours;
                SendHealthStatusToServerFlag = 1;
            }
        }
        else if(Mode == 2){
            Tmp8 = PrevSMSMin;
            T16 = PreSMSHr;
            ST8 = PreSMSDay;
            TFRecFlag = SET;
            CheckTimeMinutes = DateTime.Minutes;            
        }
        //DayRecordCheck                                                            
        if(DateTime.Date ^ PrevDate){
            PrevDate = DateTime.Date;
            UpdateTimeServerParam = SET; 
            DayRecFlag = SET;
        }
        //Record Saving, Communication and SMS Interval Checking
        if((TimeInterval < 60) && (TimeInterval > 0)){                              // Min based
            if(Tmp8 != DateTime.Minutes){	
                if((TimeInterval == 5) || (TimeInterval == 15) || (TimeInterval == 30) || (TimeInterval == 0)){
                    if((DateTime.Minutes % TimeInterval) == 0) {
                        if(Mode == 0) PerRecFlag = SET;
                        else if(Mode == 1) GSMCommunicateFlag = SET;
                        else { SMSFlag = SET; PeriodicSMSFlag = SET;}
                    }
                }
                else {
                    if(++Tmp8 >= TimeInterval){
                        Tmp8 = 0;
                        if(Mode == 0) PerRecFlag = SET;
                        else if(Mode == 1) GSMCommunicateFlag = SET;
                        else { SMSFlag = SET; PeriodicSMSFlag = SET;}
                    }
                }
                Tmp8 = DateTime.Minutes;
            }
        }
        else if((TimeInterval >= 60)&&(Mode != 2)&&(TimeInterval < 10080)){                                 // Hour based Calculation
            if(Tmp8 != DateTime.Minutes){
                if(TimeInterval % 60) PerfectInterval = CLEAR;
                else PerfectInterval = SET;
                if(PerfectInterval){
                    if(DateTime.Hours ==  (TimeInterval/60)){
                        if((TimeInterval % 60) == DateTime.Minutes){
                            if(Mode == 0) PerRecFlag = SET;
                            else if(Mode == 1) GSMCommunicateFlag = SET;
                            T16 = DateTime.Hours;
                        }
                    }
                }
                else{
                    if(++T16 >= TimeInterval){
                        if(Mode == 0) PerRecFlag = SET;
                        else if(Mode == 1) GSMCommunicateFlag = SET;
                        T16 = CLEAR;
                    }
                }
                Tmp8 = DateTime.Minutes;
            }
        }
        else if((TimeInterval >= 60)&&(TimeInterval <= 1440)&&(Mode == 2)){         // Hour Calculation
            if(T16 != DateTime.Hours){
                if(TimeInterval % 60) PerfectInterval = CLEAR;
                else PerfectInterval = SET;
                if(PerfectInterval){
                    Temp = (SMS_Log_StHr+(TimeInterval/60)) % 24;
                    if(DateTime.Hours == Temp){
                        SMS_Log_StHr = DateTime.Hours;
                        SMSFlag = SET; PeriodicSMSFlag = SET;
                    }
                    T16 =  DateTime.Hours;
                }
                else{
                    if(++T16 >= TimeInterval){
                        SMSFlag = SET; PeriodicSMSFlag = SET;
                        T16     = 0;
                    }
                }
            }
        }
        else if((TimeInterval > 1440)&& (Mode == 2)){                               //Day Calculation
            if(ST8 != DateTime.Date){
                TMP1 = TimeInterval / 1440;
                if(++DateIncrement >= TMP1){
                    DateIncrement = 0;
                    SMS_DAY = 1;
                    SMS_MIN = 0;
                } 
                ST8 = DateTime.Date;
            }

            if(SMS_DAY){
                TMP1 = TimeInterval % 1440;
                if(++SMS_MIN >= TMP1){
                    SMS_MIN = 0;
                    SMS_DAY = 0;
                    SMSFlag = SET; PeriodicSMSFlag = SET;
                }
            }
        }
        if((TimeInterval > 10080)&&(Mode == 1)){                                // If GPRS Interval is greater than a week
            GSMCommunicateFlag = SET;
        }
        if(Mode == 0){                                                          // MODE 0 - Periodic Record: 1 - GPRS Interval: 2 - SMS Interval
            PrevLogMin = Tmp8;
            PrevLogHr = T16;
        }
        else if(Mode == 1){
            PrevComMin = Tmp8;
            PrevComHr = T16;
        }
        else if(Mode == 2){
            PrevSMSMin = Tmp8;
            PreSMSHr = T16;
            PreSMSDay = ST8;
        }  
//        // Check timing to send health status
//        if (!SendHealthStatusToServerFlag) {                                    // No Health status pending
//            if (DateTime.Hours ^ PrevHour) {                                    // Send Health status every hour
//                PrevHour = DateTime.Hours;
//                SendHealthStatusToServerFlag = 1;
//            }
//        }
    }GSMCommunicateFlag = SET;SMSFlag = 0; 
}
/* End Function CheckTimings() */

/* Function LogDayRecord() - Logs all total flow information */
void LogDayRecord(BYTE *LogBuffPtr) {
    BYTE i, *StartPtr;

    StartPtr = LogBuffPtr;
    // Log TF
    i = 0;
    do {
        if (Bit_test(ConfiguredFlowChannels, i + 8)) {                          // Flow Configured
            Serialize32Bit(LogBuffPtr, TF[i]);                                  // Total Flow
            LogBuffPtr += 4;
        }
    } while (++i < 8);
    SaveRecord(C_DayRecord, &DayRecStruct, &TFRecStruct, StartPtr);             //Save the record in EEPROM
}
/* End Function LogDayRecord() */

/* Function LogTFRecord() - Log all the RF and TF information*/
void LogTFRecord(BYTE *LogBuffPtr) {
    BYTE i, *StartPtr;

    StartPtr = LogBuffPtr;
    // Check RF/TF
    i = 0;
    do {
        if (Bit_test(ConfiguredFlowChannels, i+8 )) {                           // Flow Configured
            Serialize16Bit(LogBuffPtr, (UINT16) RF[i]);                         // RateFlow
            LogBuffPtr += 4;
            Serialize32Bit(LogBuffPtr, (UINT16) TF[i]);                         // Total Flow
            LogBuffPtr += 4;
        }
    } while (++i < 8);
    SaveRecord(C_TfRecord, &PerRecStruct, &TFRecStruct, StartPtr);              //Save the record in EEPROM
}
/* End Function LogTFRecord() */

/* Function CreatePeriodicRecSnap() - Creates a snapshot of variables when called */
void CreatePeriodicRecSnap(BYTE *LogBuffPtr) {
    BYTE i, *StartPtr;

    StartPtr = LogBuffPtr;
    
  /*  Analog[0] = 12.23;                                                          // Test
    Analog[1] = 45.6;
    
    RF[0] = 36.2;
    RF[1] = 78.0;
    
    TF[0] = 321.1;
    TF[1] = 85.3;*/

    
    // Date/Time                                                      
    Serialize32BitMSB(LogBuffPtr, MakeDate32(&DateTime));
    LogBuffPtr += 4;                                                            //Copy the Data&Time 
    i = 0;
    do {                                                                        // Check Analog
        if (Bit_test(ConfiguredANChannels, i)) {
            Serialize32BitFloatMSB(LogBuffPtr, (BYTE *)&Analog[i]);
            LogBuffPtr += 4;
        }
    } while (++i < 8);
    // Check RF/TF
    i = 0;
    do {
        if (Bit_test(ConfiguredFlowChannels, i + 8)) {                          // Flow Configured
            Serialize32BitFloatMSB(LogBuffPtr, (BYTE *)&RF[i]);                         // RateFlow
            LogBuffPtr += 4;
            Serialize32BitFloatMSB(LogBuffPtr, (BYTE *)&TF[i]);                         // Total Flow
            LogBuffPtr += 4;
        }
    } while (++i < 8);
    // RS485 Param
    i = 0;                                                                      // Length to be calculated in ReadConstants(Need To Add)
    do{
//        if(){
//            
//        }
//        else if(){
//            
//        }
        
        
        
        
        
        *LogBuffPtr++ = RS485Param[i];
    }while (++i < RS485MetricDataLength); 

    // Buffer ready to store, T16 has total length
    SaveRecord(C_PeriodicRecord, &PerRecStruct, &TFRecStruct, StartPtr);        //Save the record in EEPROM
}
/* End Function CreatePeriodicRecSnap() */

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
    BYTE i, j, k , T8;
    UINT16 T16, EEAddr, AnalogDP, FlowDP;
    UINT32 T32;
//    UINT16 ServPart[4];

    i = 0;                                                                      // Analog/Flow Setpoint constants
    do {
        j = i * 8;
        ANSPL[i] = Read_Ext_EEPW(j);                                            // SPL WORD
        ANSPH[i] = Read_Ext_EEPW(j + 2);                                        // SPH WORD
        ANSPLL[i] = Read_Ext_EEPW(j + 4);                                       // SPLL WORD
        ANSPHH[i] = Read_Ext_EEPW(j + 6);                                       // SPHH WORD
        j = i * 2;
        T16 = Read_Ext_EEPW(j + 0x40);                                          // SPMode(LSB), SPRelay(MSB)
        ANSPMode[i] = *((BYTE *) & T16);                                        // LSB BYTE
        ANSPRelay[i] = *((BYTE *) & T16 + 1);                                   // MSB BYTE
        T16 = Read_Ext_EEPW(j + 0x50);                                          // AlmMode(LSB), AlmRelay(MSB)
        ANAlmMode[i] = *((BYTE *) & T16);                                       // LSB BYTE
        ANAlmRelay[i] = *((BYTE *) & T16 + 1);                                  // MSB BYTE

        // Flow Setpoints
        j = i * 4;
        RFSPL[i] = Read_Ext_EEPW(j + 0x60);                                     // RFSPL
        RFSPH[i] = Read_Ext_EEPW(j + 0x62);                                     // RFSPH
        j = i * 2;
        T16 = Read_Ext_EEPW(j + 0x80);                                          // RFSPMode (LSB), RFSPRelay(MSB)
        RFSPMode[i] = *((BYTE *) & T16);                                        // LSB BYTE
        RFSPRelay[i] = *((BYTE *) & T16 + 1);                                   // MSB BYTE

        // Analog Calibration Values
        j = i * 4;
        UserAnalog4mA[i] = Read_Ext_EEPW(j + 0xa0);                             // User set 4mA value
        UserAnalog20mA[i] = Read_Ext_EEPW(j + 0xa2);                            // User set 20mA value
        // Analog normalization values
        Norm4mA[i] = Read_Ext_EEPW(j + 0xd8);                                   // Normalized 4mA value
        Norm20mA[i] = Read_Ext_EEPW(j + 0xda);                                  // Normalized 20mA value
    } while (++i < 8);
    // Channels Configured
    ConfiguredANChannels = Read_Ext_EEPW(0x90);                                 // Analog (LSB)
    ConfiguredFlowChannels = Read_Ext_EEPW(0x92);                               // Pulse(LSB), AnalogFlow(MSB)
    SystemSettings = Read_Ext_EEPW(0x94);                                       // System Settings
    LogInterval = Read_Ext_EEPW(0x96);                                          // Periodic Record Log Interval
    CommunicationInterval = Read_Ext_EEPW(0x98);                                // Communicate to server interval
    UnitID = Read_Ext_EEPDW(0x800);     
    RFTFInLt = Read_Ext_EEPW(0xd0);
    
    // Analog DP
    AnalogDP = Read_Ext_EEPW(0xd2);
    k = 0;
    do{
        DP[k] = (BYTE)(0x0003 & AnalogDP);
        AnalogDP = AnalogDP >> 2;
    }while(++k < 8);
    // Flow DP
    FlowDP = Read_Ext_EEPW(0xd4);
    k = 8;
    do{
        DP[k] =(BYTE)(0x0003 & FlowDP);
        FlowDP = FlowDP >> 2;
    }while(++k < 16);
    
    NoOfAnalogChannelEnabled = NoOfDigitalChannelEnabled = 0;
    i = 0;
    do {
        if (Bit_test(ConfiguredANChannels, i)) {
            NoOfAnalogChannelEnabled++;
        }
    } while (++i < 8);

    NoOfDigFlow = NoOfAnFlow = FlowChannels = 0;    
    i = 0; 
    do{
        if(Bit_test(ConfiguredFlowChannels, i)) {
            FlowChannels = Bit_Set(FlowChannels, i+8);                          // FlowChannels (MSB Analog, LSB Pulse)
            ++NoOfAnFlow;
            NoOfDigitalChannelEnabled++;
        }
        if(Bit_test(ConfiguredFlowChannels, i+8)) {
            FlowChannels = Bit_Set(FlowChannels, i);
            ++NoOfDigFlow;
            NoOfDigitalChannelEnabled++;
        }
        if((NoOfAnFlow + NoOfDigFlow) > 7) break;
    }while(++i < 8);
        
    
    i = 0; j = 0; EEAddr = 0xc0;
    do{
        if(Bit_test(FlowChannels,i)){
            FlowK[j] = Read_Ext_EEPW(EEAddr);                                   // Flow factor
            j++;
        }
        EEAddr += 2;
    }while(++i < 8);
     
    T16 = 0x688; i = 0;
    do {
        RSMetric[i] = Read_Ext_EEPW(T16);                                       // Metric only a byte for now (RS485 Param)
        T16 += 2;
    } while (++i < 100);
    
    
    T16 = 0x7a0; i = 0;
    do{
        RS485InputDataType[i] = Read_Ext_EEPW(T16);
        T16 += 2;
    }while(++i < 100);
    
    
    if(Bit_test(SystemSettings,11)){
        MaxScrn = 67;
    }
    else MaxScrn = 64;
    
    Load_GPRSParam();
    
    SMS_Log_Min = Read_Ext_EEPW(0x9a);
    SMS_Log_StHr = Read_Ext_EEPW(0x9c);
    
    // RS485 Baud Rate Selection
    T8 = (SystemSettings & 0x0018) >> 3;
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
    
    // RS485 SlaveID for Slave Mode
    if(!(Bit_test(SystemSettings,1))){
        RS485SlaveID = (SystemSettings & 0x0300) >> 8;
    }
    
    // Update Time For RTU
    if(Bit_test(SystemSettings,7)){
        if(Bit_test(SystemSettings,12)){
            UpdateTimefromServer = SET;
        }
        else UpdateTimefromModem = SET;
    }
    else{
        UpdateTimefromModem = UpdateTimefromServer = CLEAR;
    }
    
    i = 0; j = 0; T16 = 0x688; RS485MetricDataLength = 0;
    do{
        RSMetric[j] = Read_Ext_EEPW(T16);  T16 += 2;                                     // RS485 Metric
        if(((RSMetric[j] >= 1) && (RSMetric[j] < 30))&&(RSMetric[j] != 13)){
            T8 = (RS485InputDataType[i] & 0x001c) >> 2;
            if(T8 == C_UINT16){RS485MetricDataLength += 2;}
            else if(T8 == C_UINT32){RS485MetricDataLength += 4;}
            else if(T8 == C_SINT16){RS485MetricDataLength += 2;}
            else if(T8 == C_SINT32){RS485MetricDataLength += 4;}
            else if(T8 == C_Float){RS485MetricDataLength += 4;}
            else if(T8 == C_FloatMSB){RS485MetricDataLength += 4;}
        }
        else if(RSMetric[j] == 13){
            do{
                T8 = (RS485InputDataType[i] & 0x001c) >> 2;
                if(T8 == C_UINT16){RS485MetricDataLength += 2;}
                else if(T8 == C_UINT32){RS485MetricDataLength += 4;}
                else if(T8 == C_SINT16){RS485MetricDataLength += 2;}
                else if(T8 == C_SINT32){RS485MetricDataLength += 4;}
                else if(T8 == C_Float){RS485MetricDataLength += 4;}
                else if(T8 == C_FloatMSB){RS485MetricDataLength += 4;}
            }while(++i < 11);
        }
        else if(RSMetric[j] == 0) { break; }
        j++;
    }while(++i < 100);
    // Query RS485
    i = 0; T16 = 0x750; T32 = 0;
    do {
        T32 = Read_Ext_EEPDW(T16); T16 += 4;
        RS485Query[i].Length = T32 & 0x000000FF;
        RS485Query[i].StartAddress = (T32 & 0x00FFFF00) >> 8;
        RS485Query[i].ReadWriteCmd = (T32 & 0x0F000000) >> 24;
        RS485Query[i].SlaveID = (T32 & 0xF0000000) >> 28;
    }while(++i < 20);
    
    MaxRS485Metrics = Read_Ext_EEPW(0xd6);                                      // max rs485 param
    
    RS485LenIndex[0] = 0;                                                       // RS485LenIndex[0] = 0
    i = 1;                                                                      
    do{
        RS485LenIndex[i] = (RS485Query[i-1].Length * 2) + RS485LenIndex[i-1];       //To calculate the buffer position
    }while(++i < 19);
    
//    SMSParamToSend = Read_Ext_EEPDW(0xD00);
    PeriodicSMSConfig = Read_Ext_EEPW(0x812);
    EventSMSConfig = Read_Ext_EEPDW(0xD00);
    SystemMode = Read_Ext_EEPB(0xD04);                                          // system mode
 
    TotalSetPointRelay = 0;
    i = 0;                                                                      // For Server relay configuration
    do{
        if(ANSPRelay[i]){ TotalSetPointRelay = Bit_Set(TotalSetPointRelay,i);}
        if(ANAlmRelay[i]){ TotalSetPointRelay = Bit_Set(TotalSetPointRelay,i);}
        if(RFSPRelay[i]){ TotalSetPointRelay = Bit_Set(TotalSetPointRelay,i);}
    }while(++i < 8);

// For Programming Menu including Decimal Point
    i = 0;
    do{
        ANSPL[i] /= (float) Pow10[DP[i]];
        ANSPH[i] /= (float) Pow10[DP[i]];                                      
        ANSPLL[i] /= (float) Pow10[DP[i]];  
        UserAnalog4mA[i] /= (float) Pow10[DP[i]];
        UserAnalog20mA[i] /= (float) Pow10[DP[i]]; 
        ANSPHH[i] /= (float) Pow10[DP[i]];   
        RFSPL[i] /= (float) Pow10[DP[i+8]];                                      
        RFSPH[i] /= (float) Pow10[DP[i+8]];                                          
    }while(++i < 8);
    
    //Update = 1;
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

/* Function DisplayFloat() - To Display the float RS485 Data in the display */
void DisplayFloat(BYTE LineNo, float Value, BYTE dp) {
    UINT32 T32;

    PrtCmd(LineAddr[LineNo] + 4);                                               // Start on selected line
    Value *= (float) Pow10[dp];
    T32 = (UINT32)Value; 
    Bin2BCD(T32);
    if (dp > 3)dp = 3;
    DspVal(dp, 6);
}
/* End Function DisplayFloat */

/* Function DisplaySigned() - To Display the Signed RS485 Data in the display */
void DisplaySigned(BYTE LineNo, INT32 Value, BYTE dp) {
    PrtCmd(LineAddr[LineNo] + 4);                                               // Start on selected line
    SBin2BCD(Value);
    if (dp > 3)dp = 3;
    DspVal(dp, 6);
}
/* End Function DisplaySigned */

/* Function LogRecords() - To Log the Periodic/Day/ TF Record record*/
void LogRecords() {
    if (DayRecFlag) {
        DayRecFlag = CLEAR;
        LogDayRecord(GsmTxBuff);
        SendDayRecToServerFlag = 1;                                             // Flag to Send Day Records to server
    }
    if (PerRecFlag) {
        PerRecFlag = CLEAR;
        CreatePeriodicRecSnap(GsmTxBuff);
        SendPerRecToServerFlag = 1;                                             // Flag to send Periodic record to server
    }
    if (TFRecFlag) {
        TFRecFlag = CLEAR;
        LogTFRecord(GsmTxBuff);
    }
}
/* End Function LogRecord() */

/* Function CalculateValues() - Calculates the various analog values */
void CalculateValues() {
    BYTE i, T8;
    float ST32;
    
    i = 0; // For all channels
    do {
        if (Bit_test(ConfiguredANChannels, i)) {                                // Have to convert channel
            if(ADCVal[i] < Norm4mA[i])ADCVal[i] = Norm4mA[i]; 
            ST32 = (INT32) ADCVal[i] - (INT32) Norm4mA[i];                      // x-clb4ma
            ST32 *= 8192;                                                       // Normalized to 8192
            ST32 /= ((INT32) Norm20mA[i] - (INT32) Norm4mA[i]);
            ST32 *= ((INT32) UserAnalog20mA[i] - (INT32) UserAnalog4mA[i]);     // User settings
            ST32 /= 8192;
            ST32 += (INT32) UserAnalog4mA[i];
            Analog[i] =  ST32;                                           // Converted value in float
        } else Analog[i] = 0;
    } while (++i < 8);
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
    I2C1CON = 0b1000000000000000;
    I2C1STAT = 0x0000;
    I2C1BRG = 37;                                                              //32 Mhz, 80khz - 199   //16Mhz, 80khz - 78		// 80KHZ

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
    
    Screen = 0; ModeChg = 1;
    Menu = 0; SMSFlag = 0;
    MaxQueryCount = 20;
    CurStat = MQTTCurStat = 0;
    RS485QueryCount = 0xff;
    ModemStatus1 = 0;
    WaitForGsmRecTimeout = 0;
    HEADcnt = 0;
    ModemStatus1 = InitModemState;
    PrevDate     = 238;
    HealthCounter = CLEAR;
    SendModeOfOperationFlag = SET;
    Read_SeqNo = CLEAR;
}

/* Function Handlekeypress() - Handle the key function */
void HandleKeyPress(void) 
{
    BYTE PwdFlag;
    
    if(KeyIn) {
        KeyIn = 0;
        if (KeyPressed == DKey) {                                               // Mode change / Manual start stop
            Screen = 0;  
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
            if (++Screen > MaxScrn)Screen = 0;                                       // LCD Screens
        }
        else if (KeyPressed == DwnKey) {
            if (--Screen == 0xff)Screen = MaxScrn;
        }
        ModeChg = 1;
    }
    
}
/* End function HandleKeyPress() */

/*Function SetLED() - Glow the led as per the indication in the panel*/
void SetLED() {
	
	// Power On
	LEDBuf[1] = Bit_Clear(LEDBuf[1], 3);
    if (Bit_test(Outputs, 0)){
        LEDBuf[0] = Bit_Clear(LEDBuf[0],0);
    }
    else {LEDBuf[0] = Bit_Set(LEDBuf[0],0); }
    if (Bit_test(Outputs, 1)){
        LEDBuf[0] = Bit_Clear(LEDBuf[0],1);
    }
    else {LEDBuf[0] = Bit_Set(LEDBuf[0],1); }
    if (Bit_test(Outputs, 2)){
        LEDBuf[0] = Bit_Clear(LEDBuf[0],2);
    }
    else {LEDBuf[0] = Bit_Set(LEDBuf[0],2); }
    if (Bit_test(Outputs, 3)){
        LEDBuf[0] = Bit_Clear(LEDBuf[0],3);
    }
    else {LEDBuf[0] = Bit_Set(LEDBuf[0],3); }
    if (Bit_test(Outputs, 4)){
        LEDBuf[0] = Bit_Clear(LEDBuf[0],4);
    }
    else {LEDBuf[0] = Bit_Set(LEDBuf[0],4); }
    if (Bit_test(Outputs, 5)){
        LEDBuf[0] = Bit_Clear(LEDBuf[0],5);
    }
    else {LEDBuf[0] = Bit_Set(LEDBuf[0],5); }
    if (Bit_test(Outputs, 6)){
        LEDBuf[0] = Bit_Clear(LEDBuf[0],6);
    }
    else {LEDBuf[0] = Bit_Set(LEDBuf[0],6); }
    if (Bit_test(Outputs, 7)){
        LEDBuf[0] = Bit_Clear(LEDBuf[0],7);
    }
    else {LEDBuf[0] = Bit_Set(LEDBuf[0],7); }

	// Alarm
	/*if(Alarms[1])LEDBuf[1] = Bit_Clear(LEDBuf[1], 2);
	else LEDBuf[1] = Bit_Set(LEDBuf[1], 2);
	// Warning
	if((Alarms[0]) || (Alarms[2]))LEDBuf[1] = Bit_Clear(LEDBuf[1], 1);
	else LEDBuf[1] = Bit_Set(LEDBuf[1], 1);
	// Timer
	if(RunSlot)LEDBuf[1] = Bit_Clear(LEDBuf[1], 0);
	else LEDBuf[1] = Bit_Set(LEDBuf[1], 0);
	// Relay 1
	if(Outputs & 0x01)LEDBuf[0] = Bit_Clear(LEDBuf[0], 7);
	else LEDBuf[0] = Bit_Set(LEDBuf[0], 7);
	// Relay 2
	if(Outputs & 0x02)LEDBuf[0] = Bit_Clear(LEDBuf[0], 6);
	else LEDBuf[0] =  Bit_Set(LEDBuf[0], 6);
	// Relay 3
	if(Outputs & 0x04)LEDBuf[0] = Bit_Clear(LEDBuf[0], 5);
	else LEDBuf[0] = Bit_Set(LEDBuf[0], 5);
	// Relay 4
	if(Outputs & 0x08)LEDBuf[0] = Bit_Clear(LEDBuf[0], 4);
	else LEDBuf[0] = Bit_Set(LEDBuf[0], 4);
	// Relay 5
	if(Outputs & 0x10)LEDBuf[0] = Bit_Clear(LEDBuf[0], 3);
	else LEDBuf[0] = Bit_Set(LEDBuf[0], 3);
	// Relay 6
	if(Outputs & 0x20)LEDBuf[0] = Bit_Clear(LEDBuf[0], 2);
	else LEDBuf[0] = Bit_Set(LEDBuf[0], 2);
	// Relay 7
	if(Outputs & 0x40)LEDBuf[0] = Bit_Clear(LEDBuf[0], 1);
	else Bit_Set(LEDBuf[0], 1);
	// Relay 8
	if(Outputs & 0x80)LEDBuf[0] = Bit_Clear(LEDBuf[0], 0);
	else LEDBuf[0] = Bit_Set(LEDBuf[0], 0);
	// Signal
	
	// Network
	if(ModemNetwork)LEDBuf[1] = Bit_Clear(LEDBuf[1], 6);
	else LEDBuf[1] = Bit_Set(LEDBuf[1], 6);
	// Modem ON
	if(!(PORTG & 0x08))LEDBuf[1] = Bit_Clear(LEDBuf[1], 5);
	else LEDBuf[1] = Bit_Set(LEDBuf[1], 5);
	
	// Modem Error
	if((ModemReturn.StatusFlags.Val > 99) && (ModemReturn.StatusFlags.Val < 112))LEDBuf[1] = Bit_Clear(LEDBuf[1], 4);
	else LEDBuf[1] = Bit_Set(LEDBuf[1], 4); */
}


/* Function _T1Interrupt() - Handles Timer Interrupt */
void _ISR _T1Interrupt(void)                                                    // 16M/2/1/8000 = 1000 Interrupts per second
{
	BYTE i, j, TmpPulse;
    UINT16 FlowIp, T16;
    UINT32 T32;
    float f;
    
    IFS0bits.T1IF = CLEAR;
	// Find Flow from pulse inputs
	FlowIp = PORTD & 0xFF00;													// Pulse input channels RD15,RD14,RD13,RD12,RD8,RD9,RD10,RD11
	T16 = (~FlowIp) & PrevFlowIp;                                               // 1 to 0 transition
	PrevFlowIp = FlowIp;  
    TmpPulse = HardwarePulseAlignment(T16);                                     // Arrange the pulse according to the hardware
    i = 0; j = 0;
    do{
        if(Bit_test(FlowChannels, i)){                                          // Configured for Flow and active channel (LSB Pulse, MSB Analog)
            if(Bit_test(TmpPulse,i)){
                TFCount[j]++;
                RFCount[j]++;
            }
            j++;
        }                                                                       // Only 8 Analog and Digital Flows - Should be checked in ReadConstants()            
    }while(++i < 8);
	// Scan Keys
	PORTD |= 0x0060;                                                             // Blank LED's 
    TRISF = 0x0FC;                                                              // Turn Them to inputs to read status
    Delay_us(1);                                                                // Need to discuss
	ScanVal = PORTF & 0xFC;                                                     // Form Key Input byte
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

	// Write to LCD
	if(LCDAccess){                                                              // LCD Access bit
		if(LCDCommand)PORTF &= ~0x100;                                          // RS = 1, E = 0
		else PORTF |= 0x100;
        LATF &= ~0x0FF;
		LATF |= LCDData;
		PORTA |= 0x4000;                                                        // E = 1
		PORTA &= ~0x4000;                                                       // E = 0
		LCDAccess = 0;                                                          // Finished with LCD communication
	}

    // Display LED Multiplex
	Anode = ~Anode;
	if(!Anode){
		PORTF = LEDBuf[0];
		PORTD &= ~0x40;                                                         // RE6
	}
	else{
		PORTF = LEDBuf[1];
		PORTD &= ~0x20;                                                         // RE5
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
        Inputs = *((BYTE *)&T16+1);                                             // For Display purpose
		Refresh_1sFlag = SET;
        i = 0; j = 0;
        do{
            if(Bit_test(FlowChannels, i)){
                FlowPulseBuff[j][FBufCounter[j]] = RFCount[j];
                if(++FBufCounter[j] > C_FlowBufferCount)FBufCounter[j] = 0;     // Circular buffer
                RFCount[j] = 0; 
                j++;
            }
        }while(++i < 8);
        
        if(FlowCalcFlag == 1){                                                  // Enable After Read Constant
            // Total flow Calc
            i = 0;
            do{
                if(Bit_test(RFTFInLt,i)){                                       // Flow K in liter per pulse
                    T32 = (float)TFCount[i];
                    T32 *= (float)FlowK[i];
                    TF[i] += (float)T32;                                        // Litres
                }
                else{                                                           // Pulses per litre
                    f = (float)TFCount[i];
                    f /= (float)FlowK[i];
                    TF[i] += f;                                                 // Litres
                }
                TFCount[i] = 0;
            }while(++i < 8);
        }        
        
		// Analog Flow
		i = 0; j = 0;
        do{
            if(Bit_test(FlowChannels, j+8)){                                    // Configured Flow Channel
                RF[i+NoOfDigFlow] = Analog[j];                                  // m3/hr
                TF[i+NoOfDigFlow] += (Analog[j] / 3.6);                         // Litres in a second
                i++;
            }
        }while(++j < 8);       
	}
    if(++RS485RcvCounter > C_Rcv35Time) RS485RcvCounter = C_Rcv35Time+1;
    
    if(WaitForGsmRecTimeout){
        if(++GSMRecTimer >= 6){
            if((GPRS_Credentials.RcvCount == 0)&&(HEADcnt == 0)){
                WaitForGsmRecTimeout = 0;
            }
            else GSMRecTimer          = 6;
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
	if(T16 & 0x0006){T16 = U2RXREG; U2STA &= ~0x0002; }                         // If FERR bit or OERR bit is set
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


/* Function UpdateFlow() - Updates Rate/Total flow for each channel */
void UpdateFlow(void)
{	
    BYTE i, j;
    UINT16 T16;
	float f;
	// Digital Rate Flow first. Total Flow updated in interrupt
	i = 0;
	do{
        if(Bit_test(FlowChannels,i)){
            j = T16 = 0;
            do{
                T16 += FlowPulseBuff[i][j];
            }while(++j < C_FlowBufferCount);
            if(Bit_test(RFTFInLt,i)){                                               // pgmcx
                // Litres per pulse
                T16 *= FlowK[i];
                f = T16;
                f *= (3600.00/C_FlowBufferCount);                                     // litre/hr
                RF[i] = f;
            }
            else{
                // Pulses per liter
                f = T16;
                f /= FlowK[i];
                f *= (3600.00/C_FlowBufferCount);                                     // m3/hr
                RF[i] = f;
            }
        }
	}while(++i < 8);                                                  
}
/* End Function UpdateFlow() */

/* Function Init_LCD() - Initializes 2 line LCD display */
void Init_LCD(void) {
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
    
    GSMRes = CLEAR;
    TimeTakenForLastCom++;
    if(GSMEntryState == C_Open_Modem){                                          // Modem Init
        ModemInitialization(&ModemReturn, &ModemIntVar);
        if(ModemReturn.Response == C_ModemInitSuccess){
            if(SMSFlag){
                GSMEntryState = C_SendSMS;
                SMSTimeOutFlag = 0;
                PhNo = 0;
                CreateSMSToSend(&GsmTxBuff[200]);
            }
            else {GSMEntryState = InitSucess; 
                PrevState = 0;
            }
            if(UpdateTimeServerParam){
                UpdateTimeServerParam = CLEAR;
                LoadNISTServerParam();
            }
        }

        else if(ModemReturn.Response == C_TimeReceived){
            if(UpdateTimefromModem){
                UpdateRTC(&ModemIntVar.DateTime);
                UpdateTimefromModem = CLEAR;      
            }
        }
        else if(ModemReturn.Response == C_ModemFault){ 
            GSMEntryState = RstModemState;        }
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
            if(UpdateTimefromServer){
                if(!GPRS_Credentials.UsrConfig.bits.ServerTimeRequest){
                    ParseTimeFromServer(TimeTempBuffer,&DateTime);
                    UpdateRTC(&DateTime);
                    GSMEntryState = C_Shutdownmodem;
                    GSMResetCounter = 0;
                    ReadRTC_ISL1208(&DateTime); 
                }
                UpdateTimefromServer = CLEAR;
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
            else SMSFlag = CLEAR;
            ModemStatus1 = PowerDown;
            GSMEntryState = C_Open_Modem;
        }
        else if(GSMRes == C_ImproperShutDown){
            if(!PrevState){
                GSMCommunicateFlag = CLEAR;
            }
            else SMSFlag = CLEAR;
            GSMEntryState = C_Open_Modem;
            ModemStatus1 = PowerDown;
        }
    }
    else if(GSMEntryState == C_SendSMS){
        GSMRes = SendSubscriberMSg(&PhoneNo[PhNo][0], &GsmTxBuff[200], &TimeTaken);
        PrevState = 1;
        if(GSMRes == C_MesgSentSuccessfully){
            if(++PhNo >= MaxPhNos){
                GSMEntryState = C_Shutdownmodem;
                SMSFlag = CLEAR;
            }
        }
        else if(GSMRes == C_ModemFault){	
            GSMEntryState = C_Shutdownmodem;
            SMSFlag = CLEAR;
        }
        else if(GSMRes == C_MgsSendingError){
            if(++SMSTimeOutFlag < 1){

            }
            else{
                GSMEntryState = C_Shutdownmodem; SMSFlag = CLEAR;
//                ModemStatus1 = PowerDown;
            }
        }
    }
}
/* End Function HandleModemCommunication() */


/* Function LoadPeriodicHeader() - Creates the periodic header */
BYTE LoadPeriodicHeader(unsigned char *BufPtr, UINT32 SeqNo)
{	BYTE *Ptr8, i, j;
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
			T32 = Read_Ext_EEPDW(j + 0x498);									// Load Sensor ID
            Serialize32BitMSB(Ptr8, T32);
            Ptr8 += 4;
			j = i * 2;
			T16 = Read_Ext_EEPW(j + 0x668);										// Load Metric
            Serialize16BitMSB(Ptr8, T16);
            Ptr8 += 2;
            TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)
		}
	}while(++i < 8);
     
    // flow metric id
    i =0;
    do{
        if(Bit_test(ConfiguredFlowChannels, i+8)){
			j = i * 4;
			T32 = Read_Ext_EEPDW(j + 0x4b8);									// Load Sensor ID
            Serialize32BitMSB(Ptr8, T32);
            Ptr8 += 4;
			j = i * 2;
			T16 = Read_Ext_EEPW(j + 0x678);										// Load Metric
            Serialize16BitMSB(Ptr8, T16);
            Ptr8 += 2;
            TotalBytes += 6;                                                    // MetricID (2 Bytes) + Device ID (4 Bytes)
            
        }
    }while(++i < 8);
	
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

/* Function LoadPerData() - Load the Periodic */
BYTE LoadPerData(BYTE *BuffPtr , BYTE *TempCopyBuff, BYTE NoOfRecords){
    BYTE *Ptr8;
    UINT16 CRC, TotalBytes = 0, RecSize;
    
    Ptr8 = BuffPtr;
    *Ptr8++ = 0x81;                                                             //Periodic Record
	Ptr8 += 2;                                                                  // Save Space for LLLL
    Serialize32BitMSB(Ptr8, RecordSequenceNumber);                              // Sequence No
    Ptr8 += 4;
    Serialize32BitMSB(Ptr8, UnitID);                                            // UnitID No
	Ptr8 += 4;
    TotalBytes += 8;
    RecSize = PerRecStruct.RecSize - 2;                                         // Exclude CRC
    while((NoOfRecords--)){
        while(RecSize--)
        {
            *Ptr8++ = *TempCopyBuff++;
        }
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
    BYTE TotalBits,NoOfBytes, *TempBuf, ReturnVal = 0, j;
    BYTE Limit, i, k, T8;
    UINT16 CRC, TMP16;
    
    NoOfBytes = 0;    
    TempBuf = AlmCdts.LogBuf;
	*AlmCdts.LogBuf++ = 18;                     								// Message identifier
    Serialize32BitMSB(AlmCdts.LogBuf, UnitID);                                  // Unit ID 32 bit
	AlmCdts.LogBuf += 4;
    Serialize16BitMSB(AlmCdts.LogBuf, AlmCdts.SequenceID);
    AlmCdts.LogBuf += 2;
    Serialize32BitMSB(AlmCdts.LogBuf, AlmCdts.DateTime32);  // Date/Time 32 bit
    AlmCdts.LogBuf += 4;
    if(!AlmCdts.Alarms_Errors){
        j = 0;
        Limit = 5;
    }
    else{
        j = 5;
        Limit = 6;
    }
	if(AlmCdts.Status == 1){
		TotalBits = 0;
		do{
            i = 0;
            do{
                if(Bit_test(AlarmsON[j],i)){
                    TotalBits++;
                }
            }while(++i < 8);
		}while(++j < Limit);
        *AlmCdts.LogBuf++  = TotalBits;                                         // Send ON Status
        *AlmCdts.LogBuf++  = 1;                                                 // ON Status
	}
	else{
		TotalBits = 0;
		do{
            i = 0;
            do{
                if(Bit_test(AlarmsOFF[j],i)){
                    TotalBits++;
                }
            }while(++i < 8);            
		}while(++j < Limit);
		*AlmCdts.LogBuf++ = TotalBits;                                          // Send OFF Status
		*AlmCdts.LogBuf++ = 0;                                                  // OFF Status
	}
    NoOfBytes += 13;    
    if(!AlmCdts.Alarms_Errors){
        k = 0;
        Limit = 5;
    }
    else{
        k = 5;
        Limit = 6;
    }
	do{
        j = 0;
		if(AlmCdts.Status==1)T8 = AlarmsON[k];
		else T8 = AlarmsOFF[k];
		do{
			if(T8 & 1){
				TMP16 = ((k*8)+j+1) + (AlmCdts.Alarms_Errors * 50000);
                Serialize16BitMSB(AlmCdts.LogBuf, TMP16);
                AlmCdts.LogBuf += 2;                                          // Start from 1
                NoOfBytes += 2;
			}
			T8 >>= 1;
		}while(++j < 8);
	}while(++k < Limit);                                                            // 5 Alarm bytes
    // Snapshot of variables now
	ReturnVal = CreateCriticalParamSnap(AlmCdts.LogBuf);                               // Create snapshot from this point
    AlmCdts.LogBuf += ReturnVal;
    NoOfBytes += ReturnVal;
//    Analog[0] = 12.3;                                                           // test
    Serialize32BitFloatMSB(AlmCdts.LogBuf,(BYTE *)&AlmCdts.ANVal); AlmCdts.LogBuf += 4;
    NoOfBytes += 4;
    CRC = CalcCRC(TempBuf, NoOfBytes);
    Serialize16BitMSB(AlmCdts.LogBuf, CRC);                                             // Load CRC  
    
	// LogBuf has the total message to be sent - Send this to server using MQTT
    return (NoOfBytes+2);
}
/* End Function CreateAlarmMessage() */

/* Function CreateHealthReport() - Creates a health report to send to the server */
BYTE CreateHealthReport(BYTE *LogBuf)
{ 
    BYTE *TempPtr;
    UINT16 CRC;
    UINT16_VAL T16Val;
        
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
    CRC = CalcCRC(TempPtr, 25);
    Serialize16BitMSB(LogBuf, CRC);                                             // Load CRC
    return (27);
}
/* End Function CreateHealthReport() */

/* Function CreateOutputMessage() - Creates the output message to send to the server using GSV protocol */
BYTE CreateOutputMessage(OutPutCredits OUTPutsCrdts)
{
    BYTE TotalBits,NoOfBytes, *TempBuff, i, T8, ReturnVal = 0, j;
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
        TotalBits = i = 0;
        do{
            if(Bit_test(OutputsON,i)){
                TotalBits++;
            }
        }while(++i < 8);
		*OUTPutsCrdts.LogBuf++ = TotalBits;                   					// Send ON Status
		*OUTPutsCrdts.LogBuf++ = 1;                                             // ON Status
		T8 = OutputsON;
	}
	else{
        TotalBits = i = 0;
        do{
            if(Bit_test(OutputsOFF,i)){
                TotalBits++;
            }
        }while(++i < 8);
		*OUTPutsCrdts.LogBuf++ = TotalBits;                   					// Send ON Status
		*OUTPutsCrdts.LogBuf++ = 0;                                             // OFF Status
		T8 = OutputsOFF;
	}
    NoOfBytes += 13; 
	i = j = 0;																
	do{
		do{
			if(T8 & 1){
                *OUTPutsCrdts.LogBuf++ = j+1;
                NoOfBytes++;
            }
			T8 >>= 1;
		}while(++j < 8);
	}while(++i < TotalBits);
	// Snapshot of variables now
	ReturnVal = CreateCriticalParamSnap(OUTPutsCrdts.LogBuf);                   // Create snapshot from this point
    OUTPutsCrdts.LogBuf += ReturnVal;
    NoOfBytes += ReturnVal;
//    Analog[0] = 12.3;                                                           // test
    Serialize32BitFloatMSB(OUTPutsCrdts.LogBuf,(BYTE *)&OUTPutsCrdts.ANVal); OUTPutsCrdts.LogBuf += 4;
    NoOfBytes += 4;
    CRC = CalcCRC(TempBuff, NoOfBytes);
    Serialize16BitMSB(OUTPutsCrdts.LogBuf, CRC);                                             // Load CRC  
	// LogBuf has the total message to be sent - Send this to server using MQTT
    return(NoOfBytes+2);
}
/* End Function CreateOutputMessage() */

BYTE CreateCriticalParamSnap(BYTE *LogTempBuff){
    BYTE NoofBytes = 0;
    UINT16 T16;
    UINT32 T32;
    
    T32 = Read_Ext_EEPDW(0x498);                                                //Load Sensor ID
    Serialize32BitMSB(LogTempBuff, T32);
    LogTempBuff += 4;
    T16 = Read_Ext_EEPW(0x668);                                                 //Load Metric ID
    Serialize16BitMSB(LogTempBuff, T16);
    LogTempBuff += 2; NoofBytes = 6;
    
    return NoofBytes;
}

/* Function UpdateAnalog() - Updates all analog values */
void UpdateAnalog(void)
{	unsigned char i;
	i = ADCChannel[ADCCounter];
	ADCVal[ADCCounter] = ADC(i);                                        		// Read all channels
	if(++ADCCounter > 7)ADCCounter = 0;
}
/* End Function UpdateAnalog() */

void LoadParamTitle(void)
{ 
    BYTE  TitleBuf[10], *TitlePtr, i, j;
    UINT32 StartAddr, Value = 0;
    
    
    StartAddr = 0xf8;
    i = 0;
    do{
        Value = (8 *i) + (StartAddr);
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
    
    StartAddr = 0x138;
    i = 0;
    do{
        Value = (8 *i) + (StartAddr);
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
		DataAddrStruct = GetAddressDataType(ParamID);                           // Returns data type and Address of selected param ID
        y++;                                                                 // DataType (2 BYTES)
		if(DataAddrStruct.DataType == C_UINT16){                                // Write and Read 16 bit
            ST16.byte.HB = RawPtrBuf[y++];                                      // write value
            ST16.byte.LB = RawPtrBuf[y++];
            Write_Ext_EEPW(DataAddrStruct.Address,ST16.Val);
            *PayloadPtr++ = *((BYTE *)&ParamID+1);
            *PayloadPtr++ = *((BYTE *)&ParamID);
			*PayloadPtr++ = DataAddrStruct.DataType;
            *PayloadPtr++ = ST16.byte.HB;
            *PayloadPtr++ = ST16.byte.LB;
            NoofBytes += 5;            
		}
		else if(DataAddrStruct.DataType == C_UINT32){                           // Write and Read 32 bit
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
		DataAddrStruct = GetAddressDataType(ParamID);                           // Returns data type and Address of selected param ID
		if(DataAddrStruct.DataType == C_UINT16){                                // Read 16 bit
			T16 = Read_Ext_EEPW(DataAddrStruct.Address);
            *PayloadPtr++ = *((BYTE *)&ParamID+1);
            *PayloadPtr++ = *((BYTE *)&ParamID);
			*PayloadPtr++ = DataAddrStruct.DataType;
            *PayloadPtr++ = *((BYTE *)&T16+1);
            *PayloadPtr++ = *((BYTE *)&T16);
            NoofBytes += 5;
		}
		else if(DataAddrStruct.DataType == C_UINT32){                           // Read 32 bit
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
//            T8 = Read_Ext_EEPB(DataAddrStruct.Address++);
//            while((T8 != 0)&&(T8 != 0x20)){                                     
//                *PayloadPtr++ = *((BYTE *)&T8);
//                T8 = Read_Ext_EEPB(DataAddrStruct.Address++);
//                NoofBytes++;
//            }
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
            if(RawPayloadBuffer[0] == 0x20){                                    // Read Function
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
			AlarmsON[5] = Bit_Set(AlarmsON[5],0);
		}
        return PayloadLen;
    }
    else return 0;
}
/* End of the function AnalyseData() */

/* Function HardwarePulseAlignment() -  Align the Pulse according to the hardware */
BYTE HardwarePulseAlignment(UINT16 Val)
{
    if(Bit_test(Val, 15)){ Val = Bit_Set(Val,0); }                              // align the bit according to the bit position
    else if(Bit_test(Val, 14)){ Val = Bit_Set(Val,1); }
    else if(Bit_test(Val, 13)){ Val = Bit_Set(Val,2); }
    else if(Bit_test(Val, 12)){ Val = Bit_Set(Val,3); }
    else if(Bit_test(Val, 8)){ Val = Bit_Set(Val,4); }
    else if(Bit_test(Val, 9)){ Val = Bit_Set(Val,5); }
    else if(Bit_test(Val, 10)){ Val = Bit_Set(Val,6); }
    else if(Bit_test(Val, 11)){ Val = Bit_Set(Val,7); }
    
    return Val;
}
/* End of the Function HardwarePulseAlignment() */

/* Function GetAddress() -  Return the address and DataType of the Param Id*/
AppDataStruct GetAddressDataType(UINT16 ParamNo)
{
    AppDataStruct DataAddrStruct;
    
    if(ParamNo < 32){
        DataAddrStruct.Address = ParamNo * 2;
        DataAddrStruct.DataType = C_SINT16;
    }
    else if((ParamNo > 31) && (ParamNo < 124)){
        ParamNo -= 32;
        DataAddrStruct.Address = 0x40 + (ParamNo * 2);
        DataAddrStruct.DataType = C_UINT16;
    }
    else if ((ParamNo > 123)&&(ParamNo < 356)){
        ParamNo -= 124;
        DataAddrStruct.Address = 0xf8 +(ParamNo * 4);                           // unit and title
        DataAddrStruct.DataType = C_String;    
        DataAddrStruct.StringLen = 4;
    }
    else if((ParamNo > 355)&&(ParamNo < 472)){
        ParamNo -= 356;
        DataAddrStruct.Address = 0x498 +(ParamNo *4);                           // Sensor ID
        DataAddrStruct.DataType = C_UINT32;        
    }   
    else if((ParamNo > 471)&&(ParamNo < 588)){
        ParamNo -= 472;
        DataAddrStruct.Address = 0x668 +(ParamNo *2);                           // Metric ID
        DataAddrStruct.DataType = C_UINT16;        
    }
    else if((ParamNo > 587) && (ParamNo < 609)){
        ParamNo -= 588;
        DataAddrStruct.Address = 0x750 +(ParamNo *4);                           // queries ID
        DataAddrStruct.DataType = C_UINT32;        
    }
    else if((ParamNo > 608) && (ParamNo < 710)){
        ParamNo -= 609;
        DataAddrStruct.Address = 0x7a0 +(ParamNo * 2);
        DataAddrStruct.DataType = C_UINT16;           
    }
    else if(ParamNo == 710){                                                    // UNIT ID
        DataAddrStruct.Address = 0x800;                           
        DataAddrStruct.DataType = C_UINT32;        
    }
    else if((ParamNo == 711) || (ParamNo == 712)){
        ParamNo -= 711;
        DataAddrStruct.Address = 0x804 +(ParamNo * 4);
        DataAddrStruct.DataType = C_UINT32;
//        DataAddrStruct.StringLen = 12;
    }
    else if((ParamNo > 712)&&(ParamNo < 718)){
        ParamNo -= 713;
        DataAddrStruct.Address = 0x80c +(ParamNo * 2);
        DataAddrStruct.DataType = C_UINT16;        
    }
    else if(((ParamNo > 717)&&(ParamNo < 740))||((ParamNo > 741)&&(ParamNo < 806))){
        if(ParamNo < 740){
            ParamNo -= 718;
            DataAddrStruct.Address = 0x820 +(ParamNo * 16);
        }
        else {
            ParamNo -= 742;
            DataAddrStruct.Address = 0x9B0 + (ParamNo * 16);
        }
        DataAddrStruct.DataType = C_String;
        DataAddrStruct.StringLen = 16;        
    }
    else if ((ParamNo == 740)||(ParamNo == 741)||(ParamNo == 806)){
        if(ParamNo == 806){
            DataAddrStruct.Address = 0xD00;
        }
        else{
            ParamNo -= 740;
            DataAddrStruct.Address = 0x990 +(ParamNo * 4);                           
        }
        DataAddrStruct.DataType = C_UINT32;        
    }
    else if((ParamNo > 808)&&(ParamNo < 817)){
        DataAddrStruct.DataType = C_UINT32;                
    }
    else{
        DataAddrStruct.DataType = 6;                                            //  for not asign value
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
        MsgAddr = 0x9A0 +(CurAlarm * 16);                                       // 2 Byte unique alarm msg 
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
        if(Bit_test(Inputs, (7-i)))cflag = 1;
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

/* Function PgmMode() - Programming Mode Functions */
void PgmMode(void)
{
    BYTE i, MenuMin, T8[16], ClearPrevDisplay, ExitCounter, ExitFlag, Value, Flag, UpdateDisplay, dp = 0; 
    UINT16  MenuMax, T16;
    INT16 ST16;
    UINT32 T32;
    AppDataStruct DataAddrStruct;
    
    DMsg(0,1,10);                                                               // Enter the Param Number (Dsp)
    ClearLine(1);
    PrtCmd(LineAddr[0]+10);
    UpdateDisplay = 1;
    MenuMax = 817;                                                             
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
                Menu += 5;
                if(++Menu > MenuMax) Menu = MenuMin; 
                UpdateDisplay = 1;
            }
            else if(KeyPressed == ExtDwnKey){
                Menu -= 5;
                if(--Menu == 0xffff) Menu = MenuMax;
                UpdateDisplay = 1;
            }
            else if(KeyPressed == PKey){
                if((Menu > 107)&&(Menu < 124)){
                    CalibrateMenu(Menu);
                    ClearPrevDisplay = 1;
                }
               else if((Menu == 711)||(Menu == 712)){
                    GetIPAddress(Menu);
                    ClearPrevDisplay = 1;                                       // To clear and display the prev menu
                }
                else if(Menu == 807) {
                    SetRTC();
                    ClearPrevDisplay = 1;                                       // To clear and display the prev menu
                }
                else if(Menu == 808){ EraseRecord(); ClearPrevDisplay = 1; }
                else if(Menu == 817){  ModemDiag(); ClearPrevDisplay = SET; }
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
            Bin2BCD(Menu+1);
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
                if((Menu == 711) || (Menu == 712)){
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
                if((Menu == 711) || (Menu == 712)){
                    i = 0; Flag = 0; 
                    T16 = DataAddrStruct.Address; 
                    ClearLine(1);
                    PrtCmd(LineAddr[1]+0x0c);
                    do{
                        T8[i] = Read_Ext_EEPB(T16++);
                        Bin2BCD(T8[i]);
                        DspVal(0,2);
                        PrtChr('.');
                        PrtCmd(0xcc-((i+1)*4));                        
                    }while(++i < 4);
                }
                else{
                    i = 0; Flag = 0; T16 = DataAddrStruct.Address; ClearLine(1);
                    do{
                        T8[i] = Read_Ext_EEPB(T16++);
                        PrtCmd(0xc0 + i);
                        PrtChr(T8[i]); 
                    }while(++i < DataAddrStruct.StringLen);
                }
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


BYTE GetDPFrmParamID(UINT16 Menu){
    BYTE dp;
    
    if((Menu < 4)||(Menu == 80)||(Menu == 81)){
        dp = DP[0];
    }
    else if(((Menu > 3)&&(Menu < 8))||(Menu == 82)||(Menu == 83)){
        dp = DP[1];
    }
    else if(((Menu > 7)&&(Menu < 12))||(Menu == 84)||(Menu == 85)){
        dp = DP[2];
    }
    else if(((Menu > 11)&&(Menu < 16))||(Menu == 86)||(Menu == 87)){
        dp = DP[3];
    }
    else if(((Menu > 15)&&(Menu < 20))||(Menu == 88)||(Menu == 89)){
        dp = DP[4];
    }
    else if(((Menu > 19)&&(Menu < 24))||(Menu == 90)||(Menu == 91)){
        dp = DP[5];
    }
    else if(((Menu > 23)&&(Menu < 28))||(Menu == 92)||(Menu == 93)){
        dp = DP[6];
    }
    else if(((Menu > 27)&&(Menu < 32))||(Menu == 94)||(Menu == 95)){
        dp = DP[7];
    }
    else if((Menu == 48)||(Menu == 49)){
        dp = DP[8];
    }
    else if((Menu == 50)||(Menu == 51)){
        dp = DP[9];
    }
    else if((Menu == 52)||(Menu == 53)){
        dp = DP[10];
    }
    else if((Menu == 54)||(Menu == 55)){
        dp = DP[11];
    }
    else if((Menu == 56)||(Menu == 57)){
        dp = DP[12];
    }
    else if((Menu == 58)||(Menu == 59)){
        dp = DP[13];
    }
    else if((Menu == 60)||(Menu == 61)){
        dp = DP[14];
    }
    else if((Menu == 62)||(Menu == 63)){
        dp = DP[15];
    }    
    else{
        dp = 0;
    }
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
	DSign = 0;                                                                   // Positive
	if(ParamProperties.DataType){                                               // 0-unsigned, 1-signed
		ST16 = (INT16)Read_Ext_EEPW(ParamProperties.Address);
		if(ST16 < 0){
			T16 = (UINT16)(0 - ST16);
			DSign = 1;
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
	DspVal(DP, 4);                                                              // Starting from C6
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
                
                if(++DspPos == (0xcb-DP))DspPos++;
                if(DspPos == 0xcc)DspPos = 0xc5;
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
    float f;
    AppDataStruct ParamProperties;

	// Param.Address, DataType, MinVal, MaxVal
	// Display the current value    
    PrtCmd(0x8e);
    PrtChr('E');                                                                // To denote it is in editable mode
    ClearLine(1);
    ParamProperties = GetAddressDataType(ParamID);   
	DSign = 0;                                                                   // Positive
	if(ParamProperties.DataType == 3){                                          // 2-unsigned, 3-signed
		ST32 = (INT16)Read_Ext_EEPDW(ParamProperties.Address);
		if(ST32 < 0){
			T32 = (UINT16)(0 - ST32);
			DSign = 1;
		}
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
	DspVal(DP, 9);                                                              // Starting from C6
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
                if(++DspPos == (0xcd-DP))DspPos++;
                if(DspPos == 0xce)DspPos = 0xc2;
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
                if((Menu > 808)&&(Menu < 817)){                               // Set Total Flow
                    f  = T32;
                    f /= (float)Pow10[DP];
                    if(Menu == 809){
                        TF[0] = f;
                    }
                    else if(Menu == 810){
                        TF[1]  = f;
                    }
                    else if(Menu == 811){
                        TF[2]  = f;
                    }
                    else if(Menu == 812){
                        TF[3]  = f;
                    }
                    else if(Menu == 813){
                        TF[4]  = f;
                    }
                    else if(Menu == 814){
                        TF[5]  = f;
                    }
                    else if(Menu == 815){
                        TF[6]  = f;
                    }
                    else if(Menu == 816){
                        TF[7]  = f;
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
        PrtChr(T8[i]); 
    }while(++i < DataAddrStruct.StringLen);
    while(!ExitFlag){
//        Scan();
		ClrWdt();
		if(KeyIn){
			KeyIn = 0; ExitCounter = 0;
			if(KeyPressed == PKey){                                             // Move the position of the digit
                if(++Index > DataAddrStruct.StringLen)Index = 0;
                cflag = 1;
			}
            else if(KeyPressed == ExtPKey){                                     // Save and Exit
                i = 0;
                do{
                    Write_Ext_EEPB(DataAddrStruct.Address++,T8[i]);
                }while(++i < DataAddrStruct.StringLen);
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
            PrtCmd(0xc0 + Index);                                               // Where to display
            PrtChr(T8[Index]);                                                  // Display Digit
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
                    if((ParamID > 809)&&(ParamID < 818)){
                        if(ParamID == 810) TF[0] = T32;
                        if(ParamID == 811) TF[1] = T32;
                        if(ParamID == 812) TF[2] = T32;
                        if(ParamID == 813) TF[3] = T32;
                        if(ParamID == 814) TF[4] = T32;
                        if(ParamID == 815) TF[5] = T32;
                        if(ParamID == 816) TF[6] = T32;
                        if(ParamID == 817) TF[7] = T32;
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
    Ptr = 0x910 + (TopicFun * 16);
    Val = Read_Ext_EEPB(Ptr++);
    if(Val){
        i = 0;
        do{
            SubTopic[i] = Val; 
            Val = Read_Ext_EEPB(Ptr++);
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
    Ptr = 0x910 + (TopicFun * 16);
    Val = Read_Ext_EEPB(Ptr++);
    if(Val){
        i = 0;
        do{
            PublishTopic[i] = Val; 
            Val = Read_Ext_EEPB(Ptr++);
        }while(++i < 12);
        PublishTopic[11] = 0;
    }
}
/* END Function GetMeATopic() */

/* Function SetDefaultComParam()- set the default communication param for starting time */
void SetDefaultComParam()
{
    BYTE i, k, *WritePtr = 0, T8, Buf[4];
    UINT16 StAddr, Val_16, T16, StartAddr;
    UINT32 P1_T32, P2_T32;
    
    k = 0;            T8 = 0;
    while(k < 40){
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
        else if((k > 20)&& (k < 29)) WritePtr = (BYTE *)C_Alarm1SMS;
        else if((k > 28)&&(k < 37)) WritePtr = (BYTE *)C_Alarm2SMS;
        else if(k == 37) WritePtr = (BYTE *)C_Alarm3SMS;
        else if(k == 38) WritePtr = (BYTE *)C_Alarm4SMS;
        else if(k == 39) WritePtr = (BYTE *)C_Alarm5SMS;
        
        if(k < 14) {
            T8 = k;
            StAddr = 0x820 + (T8 * 16);
            i = 0;
            do{                                                    // Loading Mobile, APN, Domain, Topic
                Write_Ext_EEPB(StAddr++, *WritePtr++);
            }while(++i < 13);
            k++;
        }
        else if(k < 21) {
            T8 = k - 14;
            StAddr = 0x910 + (T8 * 16);
            i = 0;
            do{                                                    // Loading Mobile, APN, Domain, Topic
                Write_Ext_EEPB(StAddr++, *WritePtr++);
            }while(++i < 15);
            k++;
        }        
        else{
            i =0;
            T8 = k - 21;
            StAddr = 0x990 + (T8 * 16);
            do{                                                    // Loading Other values
                Write_Ext_EEPB(StAddr++, *WritePtr++);
            }while(++i < 16);
            k++;
        }
    }
    LoadParamTitle();
    Write_Ext_EEPDW(0x800,C_UnitID);
    
    P1_T32 = P2_T32 = 0;    
    k = 0;
    do{
        i = 4; T16 = 1000;
        if(k == 0){ P1_T32 = C_DefaultServerIP1_1; P2_T32 = C_DefaultServerIP1_2; StartAddr = 0x804;}
        else { P1_T32 = C_DefaultServerIP2_1; P2_T32 = C_DefaultServerIP2_2; StartAddr = 0x808; }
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
    
    Write_Ext_EEPW(0x80c, C_DefaultServerPort1); 
    Write_Ext_EEPW(0x80e, C_DefaultServerPort2);
    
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
    DataAddrStruct = GetAddressDataType(Menu);
    if(Menu < 110) i = 1;
    else if(Menu < 112) i = 2;
    else if(Menu < 114) i = 3;
    else if(Menu < 116) i = 4;
    else if(Menu < 118) i = 5;
    else if(Menu < 120) i = 6;
    else if(Menu < 122) i = 7;
    else if(Menu < 124) i = 8;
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
                if(Menu < 110){ 
                    i = ADCChannel[0];
                    T32 = ADC(i);
                }
                else if(Menu < 112){ 
                    i = ADCChannel[1];
                    T32 = ADC(i);
                }
                else if(Menu < 114){ 
                    i = ADCChannel[2];
                    T32 = ADC(i);
                }
                else if(Menu < 116){ 
                    i = ADCChannel[3];
                    T32 = ADC(i);
                }
                else if(Menu < 118){ 
                    i = ADCChannel[4];
                    T32 = ADC(i);
                }
                else if(Menu < 120){ 
                    i = ADCChannel[5];
                    T32 = ADC(i);
                }
                else if(Menu < 122){ 
                    i = ADCChannel[6];
                    T32 = ADC(i);
                }
                else if(Menu < 124){ 
                    i = ADCChannel[7];
                    T32 = ADC(i);
                }
                UpdateDisplay = 1;
        }
        if(KeyIn){
            KeyIn = 0; ExitCounter = 0;
            if(KeyPressed == DKey){
                ExitFlag = 1;
                ClearLine(0);
            }
            else if(KeyPressed == ExtPKey){
                Write_Ext_EEPW(DataAddrStruct.Address,T32);
                UpdateDisplay = 1; 
                ExitFlag = 1;
                ClearLine(0);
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
    BYTE ChlNo, i, j, TextNo, dp, T8, StartBitNo;
    UINT16 MsgAddr, Value;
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
                if(Bit_test(ConfiguredANChannels,i)){                               // To Load the analog value
                    MsgAddr = 0xf8 + (i * 8);
                    j = 0; T8 = 0;
                    do{
                        T8 = Read_Ext_EEPB(MsgAddr++);                                  // To display the title 
                        if(!T8) *UserSmsBuff++ = 0x20;
                        else *UserSmsBuff++ = T8;                        
                    }while(++j < 4);
                    *UserSmsBuff++ = ':';
                    *UserSmsBuff++ = 0x20;
                    dp = DP[i];
                    if(dp > 3) dp = 3;
                    Value = Analog[i];
                    Value *= (float)Pow10[dp];
                    T32 = (UINT32)Value;
                    Bin2BCD(T32);
                    DspSMSVal(dp,4,UserSmsBuff);
                    UserSmsBuff += 6;
                    j = 0; T8 = 0;
                    do{
                        T8 = Read_Ext_EEPB(MsgAddr++);                          // To display the unit of the param
                        if(!T8) *UserSmsBuff++ = 0x20;
                        else *UserSmsBuff++ = T8;
                    }while(++j < 4);
                    *UserSmsBuff++ = '\r';
                    *UserSmsBuff++ = '\n';                
                }
            }
            if(Bit_test(PeriodicSMSConfig,(i+8)))
            {
                if(Bit_test(FlowChannels,i)){                                       // To Load the digital input value
                    MsgAddr = 0x138 + (i * 8);
                    j = 0; T8 = 0;
                    do{
                        T8 = Read_Ext_EEPB(MsgAddr++);                              // To display the unit of the param
                        if(!T8) *UserSmsBuff++ = 0x20;
                        else *UserSmsBuff++ = T8;
                    }while(++j < 4);
                    *UserSmsBuff++ = ':';   
                    *UserSmsBuff++ = 0x20;
                    dp = DP[i+8];
                    if(dp > 3) dp = 3;
                    Value = RF[i];
                    Value *= (float)Pow10[dp];
                    T32 = (UINT32)Value;
                    Bin2BCD(T32);
                    DspSMSVal(dp,4,UserSmsBuff);
                    UserSmsBuff += 6;
                    j = 0; T8 = 0;
                    do{
                        T8 = Read_Ext_EEPB(MsgAddr++);                      // To display the unit of the param
                        if(!T8) *UserSmsBuff++ = 0x20;
                        else *UserSmsBuff++ = T8;
                    }while(++j < 4);
                    *UserSmsBuff++ = 0x20;
                    *UserSmsBuff++ = 0x20;
                    *UserSmsBuff++ = 0x20;
                    *UserSmsBuff++ = 0x20;
                    *UserSmsBuff++ = 'T';
                    *UserSmsBuff++ = 'F';
                    *UserSmsBuff++ = '#';
                    *UserSmsBuff++ = ':';
                    *UserSmsBuff++ = 0x20;
                    dp = DP[i+8];
                    if(dp > 3) dp = 3;
                    Value = TF[i];
                    Value *= (float)Pow10[dp];
                    T32 = (UINT32)Value;
                    Bin2BCD(Value);	
                    DspSMSVal(dp,9,UserSmsBuff);
                    UserSmsBuff += 11;
                    *UserSmsBuff++ = ' ';
                    *UserSmsBuff++ = 'm';
                    *UserSmsBuff++ = '3';
                    *UserSmsBuff++ = '\r';
                    *UserSmsBuff++ = '\n';
                }
            }
            *UserSmsBuff++ = '\r';
            *UserSmsBuff++ = '\n';   
        }while(++i < 8);
    }    

    else{                                                                       // Event Based SMS
        i = 0;
        do{
            ChlNo = 0;
            do{
                if(Bit_test(SENDAlmSMS[i], ChlNo)){
                    SENDAlmSMS[i] = Bit_Clear(SENDAlmSMS[i],ChlNo);
                    if(Bit_test(EventSMSConfig,(ChlNo+(i*8)))){
                        TextNo = 0; StartBitNo = ChlNo + (i * 8); 
                        MsgAddr = 0x9A0 + (StartBitNo * 16);
                        do{
                            T8 = Read_Ext_EEPB(MsgAddr++);
                            if(!T8) *UserSmsBuff++ = 0x20;
                            else *UserSmsBuff++ = T8;
                        }while(++TextNo < 16);
                        *UserSmsBuff++ = '\r';
                        *UserSmsBuff++ = '\n';
                    }
                }
            }while(++ChlNo < 8);
        }while(++i < 3);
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
					if(i == 0)j = Bit_Set(j, 7);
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
               //To Erase the TF Record
                Address = TFRecStruct.StartAddr;
                Length = TFRecStruct.RecSize;
                do{
                    Write_Ext_EEPW(Address,0xffff);
                    Address +=  Length;       
                }while(Address < TFRecStruct.EndAddr);
                // To Erase the Day Record
                Address = DayRecStruct.StartAddr;
                Length = DayRecStruct.RecSize;
                do{
                    Write_Ext_EEPW(Address,0xffff);
                    Address +=  Length;       
                }while(Address < DayRecStruct.EndAddr); 
                // To Erase the Periodic Record
                Address = PerRecStruct.StartAddr;
                Length = PerRecStruct.RecSize;
                do{
                    Write_Ext_EEPW(Address,0xffff);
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
    BYTE i;
    UINT16 T16, StAddress, Length, ST16;
    UINT16_VAL CRC, Addr, Len, ParamData;
    float *fPtr;
    
    if((R485MsgStatus == 1)&&(RS485SlaveID != 0)){
        if(RS485RcvBuf[0] == RS485SlaveID){                                     // Check the Device Salve ID
            if((RS485RcvBuf[1] == 0x03)||(RS485RcvBuf[1] == 0x06)){             // Check Read and Write Function is Rcved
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
                fPtr = &Analog;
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
            if(StAddress >= 0x1000){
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
        R485MsgStatus = CLEAR;
    }
}
/* End Function HandleRS485Msg() */


/* Function HandleMQTTCommunication() - Handles modem communication to the server / user  (Need to Edit For all record send ) */
BYTE HandleMQTTCommunication()
{   
    BYTE NoOfRecords = 0, Response, RecordReturn, i;
    UINT16 PayLoadLen = 0, StAddr;
    Mqtt_Returns.Response = Response = 0;
    SendDayRecToServerFlag = 0;
    switch(HandlerState)
    {
        case LoadConnectionCredits:                                             // Load the Connection credital for mqtt connection
            MQTTConnect.ClientID = UnitID;
            i = 0; StAddr = 0x960;
            do{
                MQTTConnect.Username[i] = Read_Ext_EEPB(StAddr++);
            }while(++i < 12);
            MQTTConnect.Username[11] = 0;
            i = 0; StAddr = 0x970;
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
            
            SubscriptionIndex = C_MaxNumOfSubTopics;                                              // 1 first topic to subscribe

        case NeedForSubscription:
            if(++SubscriptionIndex <= C_MaxNumOfSubTopics){                                        // first 2 topic on EEPROM layout for Subscription
                GetMeATopic(SubscriptionIndex);
                HandlerState                            = SetPropertyForImport;
                SubscriptionDone                        = 0;
                SubscriptionFlag[SubscriptionIndex - 1] = 0;
                NewSubscription                         = 1;                                            // new topic to sub
                break;
            }
            else{
                SubscriptionIndex = C_MaxNumOfSubTopics;
                NewSubscription   = 0;
                SubscriptionDone  = 1;                                           // Export the communication record
                HandlerState      = CheckForComFlag;
            }

        case CheckForComFlag:
            //if(ConnectionFlag == 1) { HandlerState = LoadPayload;  break;}      // If already in connection it will send the data without header
            //else{                                                               // Check for the communication flag
                if((SMSFlag)&&(MaxPhNos)){                                     // If no phone is present it continue the current operation
                    SMSFlag = SET;
                    MQTT_Disconnect();
                    HandlerState = EndUpCommunication;
                    break;
                }  
                else if(SendAlarmStatusFlag){                                        // HeaderBytes: 0-Periodic, 1-DayRecord, 2-TFRecord, 3-Alarm, 4-Health, 5-Output
                    HeaderByte = C_AlarmRecord; 
                    HandlerState = SetPropertyForExport;
                }
                else if(SendOutputStatusFlag){
                    HeaderByte = C_OutputStatus;
                    HandlerState = SetPropertyForExport;
                }
                else if(SendHealthStatusToServerFlag){
                    HeaderByte = C_HealthStatus;
                    HandlerState = SetPropertyForExport;
                }
                else if(SendPerRecToServerFlag){                                 
                    HeaderByte = C_PeriodicRecord;                              
                    RecordSequenceNumber = PerRecStruct.ReadAddr;
                    HandlerState = SetPropertyForExport;
                }
                else if(SendModeOfOperationFlag){
                    HeaderByte = C_OperationalStatus;
                    HandlerState = SetPropertyForExport;
                }                
                else if(SendDayRecToServerFlag){
                    HeaderByte = C_DayRecord;
                    RecordSequenceNumber = DayRecStruct.ReadAddr;
                    HandlerState = SetPropertyForExport;
                }
                else{
                    if(CommunicationInterval >= 10080){                                 // Always in Connection Mode
                        HandlerState = SetPropertyForImport;
                    }
                    else {
                        HandlerState = EndUpCommunication;
                    }
                    break;
                }
            //}

        case SetPropertyForExport:
//            GetMeATopicPub(3);                                                  // Topic for AsyncData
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
            PayLoadLen = LoadPeriodicHeader(&GsmTxBuff[100], RecordSequenceNumber);
            MQTT_TxParameters.ActualPayloadlen = PayLoadLen;

        case CheckHeaderResponse:
            SendDataToServer(&MQTT_TxParameters, &Mqtt_Returns);        
            if(Mqtt_Returns.Response == SUCCESS){               
                HandlerState = LoadPayload;              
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
            if(HeaderByte == 0){
                NoOfRecords = GetStoredData(&PerRecStruct,&GsmTxBuff[200]);
                PayLoadLen = LoadPerData(&GsmTxBuff[100],&GsmTxBuff[200],NoOfRecords);
            }
            else if(HeaderByte == 1){
                NoOfRecords = GetStoredData(&DayRecStruct,&GsmTxBuff[200]);
                PayLoadLen = LoadPerData(&GsmTxBuff[100],&GsmTxBuff[200],NoOfRecords);
            }
            else if(HeaderByte > 2){
                PayLoadLen = PreparePacketise(HeaderByte,&GsmTxBuff[100]);
                NoOfRecords = 1;
            }
            if(NoOfRecords == 0){                                               // no more record to send
                HandlerState = CheckForComFlag; 
                if(!HeaderByte)SendPerRecToServerFlag = 0;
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
                if(HeaderByte == 0){                                                // Periodic Record
                    RecordReturn = AckBlock(&PerRecStruct);
                    if(RecordReturn == SUCCESS){
                        SendPerRecToServerFlag = CLEAR;
                    }
                    else{
                        
                    }
                    HandlerState = LoadPayload;
                    break;
                }
                else if(HeaderByte == 1){
                    RecordReturn = AckBlock(&DayRecStruct);                         // Day Record
                    if(RecordReturn == SUCCESS){
                        SendPerRecToServerFlag = CLEAR;
                    }
                    else{
                        
                    }
                    HandlerState = LoadPayload;
                    break;
                }
                else if(HeaderByte > 1) { 
                    if(HeaderByte == 3){
                        if(AlAlarmON){
                            AlAlarmON                          = 0;
                            if(!AlAlarmOFF)SendAlarmStatusFlag = CLEAR;
                        }
                        else if(AlAlarmOFF){
                            AlAlarmOFF          = 0;
                            SendAlarmStatusFlag = CLEAR;
                        }
                    }
                    else if(HeaderByte == 4){
                        SendHealthStatusToServerFlag = CLEAR;
                    }
                    else if(HeaderByte == 5){
                        if(OutputsON){
                            OutputsON                           = 0;
                            if(!OutputsOFF)SendOutputStatusFlag = CLEAR;
                        }
                        else if(OutputsOFF){
                            OutputsOFF           = CLEAR;
                            SendOutputStatusFlag = CLEAR;
                        }
                    }
                    else if(HeaderByte == C_OperationalStatus){
                        SendModeOfOperationFlag = CLEAR;
                    }
                    //ConnectionFlag = CLEAR;
                    HandlerState  = CheckForComFlag;
                    break;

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
            // Import  Credentials
//            MQTT_SubParameters.SubscribeTopic = &SubTopic[0];
//            MQTT_SubParameters.Txbuff = GsmTxBuff;
            MQTT_SubParameters.NeedForSubscription = NewSubscription;           // For new subscription the topic set 1 or set 0
//            Mqtt_Returns.RxPayloadbuffer           = MqttRcvBuff;
//            MQTTConnect.ClientID = UnitID;
//            i = 0; StAddr = 0x960;
//            do{
//                MQTTConnect.Username[i] = Read_Ext_EEPB(StAddr++);
//            }while(++i < 12);
//            MQTTConnect.Username[11] = 0;
//            i = 0; StAddr = 0x970;
//            do{
//                MQTTConnect.Password[i] = Read_Ext_EEPB(StAddr++);
//            }while(++i < 12);
//            MQTTConnect.Password[11] = 0;   
//            MQTT_SubParameters.ConnectData = &MQTTConnect;                      
            // Topic To Publish
//            MQTT_TxParameters.TxPayload = &GsmTxBuff[100];                      // Export Payload buff
//            MQTT_TxParameters.Settings = 0;
            MQTT_TxParameters.BlockSubScrb = CLEAR;
//            MQTT_TxParameters.Txbuff = GsmTxBuff;                               // Actual Buff to send 
//            MQTTConnect.ClientID = UnitID;
//            i = 0; StAddr = 0x960;
//            do{
//                MQTTConnect.Username[i] = Read_Ext_EEPB(StAddr++);
//            }while(++i < 12);
//            MQTTConnect.Username[11] = 0;
//            i = 0; StAddr = 0x970;
//            do{
//                MQTTConnect.Password[i] = Read_Ext_EEPB(StAddr++);
//            }while(++i < 12);
//            MQTTConnect.Password[11] = 0;   
//            MQTT_TxParameters.ConnectData = &MQTTConnect;
            HandlerState = RcvDatafromserver; 

        case RcvDatafromserver:
            GetDataFromServer(&MQTT_SubParameters, &Mqtt_Returns);        
            if(Mqtt_Returns.Response == C_DataReceived){
                HeaderByte = C_ResponseFrmServer;   
                HandlerState = SetPropertyForReplyGeneration;
                break;
            }
            else if(Mqtt_Returns.Response == SubscriptionSuccessfully){
                SubscriptionFlag[SubscriptionIndex - 1] = SET;
                //NewSubscription = 0;
                break;
            }
            else if(Mqtt_Returns.Response == C_TimeOutOccured){
                if(!SubscriptionDone){
                    if(SubscriptionFlag[SubscriptionIndex - 1]){
                        HandlerState = NeedForSubscription;
                        break;
                     }
                }
                else{
                    HandlerState     = CheckForComFlag;
                    break;
                }
            }
            else{
                if(!SubscriptionDone){
                    if(SubscriptionFlag[SubscriptionIndex - 1] == 1){
                        HandlerState = NeedForSubscription;
                    }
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
                if(!SubscriptionDone){
                    HandlerState = SetPropertyForImport;
                }
                else{
                    HandlerState = CheckForComFlag;
                }
                break;
            }

        case CheckReplyResponse:
            SendDataToServer(&MQTT_TxParameters, &Mqtt_Returns);
            if(Mqtt_Returns.Response == SUCCESS){               
                if(!SubscriptionDone){
                    HandlerState = SetPropertyForImport;
                }
                else{
                    HandlerState = CheckForComFlag;
                }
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
    }
    else { /* do nothing */ }
    
    return Response;        
}
/* End of HandleMQTTCommunication() */


/* Function PreparePacketise() -  Prepare the Export Packetization for MQTT */
BYTE PreparePacketise(BYTE HB, BYTE *Buffer)
{
	BYTE PayloadLen = 0;
    AlarmCredit ALM;
    OutPutCredits OPCdts;
    switch(HB){
        case C_AlarmRecord:
            if(AlAlarmON){
                ALM.Status   = 1;
            }
            else{
                ALM.Status   = 0;
            }
            ALM.ANVal         = ALANVal;
            ALM.Alarms_Errors = 0;
            ALM.DateTime32    = ALDate;
            ALM.LogBuf        = Buffer;
            ALM.SequenceID    = 0x0000;
            PayloadLen = CreateAlarmMessage(ALM);
            break;
            
        case C_HealthStatus:
            PayloadLen = CreateHealthReport(Buffer);
            break;
            
        case C_OutputStatus:
            if(OutputsON){
                OPCdts.Status     = SET;
            }
            else{
                OPCdts.Status     = CLEAR;
            }
            OPCdts.ANVal      = OPANVal;
            OPCdts.DateTime32 = OPDate;
            OPCdts.LogBuf     = Buffer;
            OPCdts.SequenceID = 0x0000;
            PayloadLen = CreateOutputMessage(OPCdts);
            break;
            
        case C_OperationalStatus:
            Buffer[0] = 0x13;                                             // RTU Status
            Serialize32BitMSB(&Buffer[1], UnitID); 
            Serialize16BitMSB(&Buffer[5], Read_SeqNo);
            Serialize32BitMSB(&Buffer[7], RTUStatusChangeDateTime);
            Buffer[11] = SystemMode;
            CreateCriticalParamSnap(&Buffer[12]);
            Serialize32BitMSB(&Buffer[18], Analog[0]);
            Serialize16BitMSB(&Buffer[22], CalcCRC(Buffer,22));
            
            PayloadLen = 24;
            break;            
        
    }
	return PayloadLen;
}
/* End Function PreparePacketise() */

/* Function PrepareResponseForCommand() -  For the prepare the packetization for server command routine*/
BYTE PrepareResponseForCommand(BYTE *RawPtrBuf)
{
	BYTE CmdID, TotalParam, OutputID[8], i, T8, AlrmErrStat, PayloadLen, OperationMode = 0;
    UINT16_VAL ST16;
    AlarmCredit AlarmErrStruct;
    OutPutCredits OPCdts;
	AlrmErrStat = 0;
    
    ST16.byte.HB = RawPtrBuf[7];                                                // Command ID
    ST16.byte.LB = RawPtrBuf[8];
    CmdID = ST16.Val;
    ST16.byte.HB = RawPtrBuf[9];                                                // Total No Of Param
    TotalParam = ST16.Val;
    i = 0; T8 = 11;
    do{
        ST16.byte.HB = RawPtrBuf[T8++];                                               // Output Param
        ST16.byte.LB = RawPtrBuf[T8++];
        if((!ST16.Val)||(ST16.Val > 8)) {
            AlarmsON[5] = Bit_Set(AlarmsON[5],3);                       // invalid output param
            PrevAlAlarm[5] = Bit_Set(PrevAlAlarm[5],3);                       // invalid output param
            AlrmErrStat = 1;
            break;
        }
        OutputID[i] = ST16.Val - 1;
    }while(++i < (TotalParam));
    if(!AlrmErrStat){ 
        if(CmdID == 0x01){
            ST16.byte.HB = RawPtrBuf[10];                                                // Total No Of Param
            ST16.byte.LB = RawPtrBuf[11];  
            OperationMode = ST16.Val;
            if(OperationMode == C_AutoMode){
                SystemMode = C_AutoMode;
                SendModeOfOperationFlag = SET;
                RTUStatusChangeDateTime = MakeDate32(&DateTime);
            }
            else if(OperationMode == C_ServerMode){
                SystemMode = C_ServerMode;
                SendModeOfOperationFlag = SET;
                RTUStatusChangeDateTime = MakeDate32(&DateTime);            
            }
        }
        else if((CmdID == 0x02)||(CmdID == 0x03)){
            if(TotalParam < 9){
                if(CmdID == 0x02){                                                  // Set the output
                    if(SystemMode == C_ServerMode){
                        i = 0;
                        do{
                            if(!Bit_test(TotalSetPointRelay,OutputID[i])){
                                Outputs = Bit_Set(Outputs,OutputID[i]);
                                OutputsON = Bit_Set(OutputsON, OutputID[i]);
                                OPCdts.Status     = 1;
                            }
                            else{
                                AlarmsON[5] = Bit_Set(AlarmsON[5],3);               // Invalid relay operation
                            }
                        }while(++i < TotalParam);
                    }
                    else{
                        AlarmsON[5] = Bit_Set(AlarmsON[5],4);
                    }
//                    i = 0;
//                    do{
//                        Outputs = Bit_Set(Outputs,OutputID[i]);
//                        OutputsON = Bit_Set(OutputsON, OutputID[i]);
//                    }while(++i < TotalParam);
//                    OPCdts.Status     = 1;
                }
                else if(CmdID == 0x03){                                             // Clear the Output
                    if(SystemMode == C_ServerMode){
                        i = 0;
                        do{
                            if(!Bit_test(TotalSetPointRelay,OutputID[i])){
                                Outputs = Bit_Clear(Outputs,OutputID[i]);
                                OutputsOFF = Bit_Set(OutputsOFF, OutputID[i]);
                                OPCdts.Status     = 0;
                            }
                            else{
                                AlarmsON[5] = Bit_Set(AlarmsON[5],3);               // Invalid relay operation
                            }
                        }while(++i < TotalParam);
                    }
                    else{
                        AlarmsON[5] = Bit_Set(AlarmsON[5],4);
                    }
                    
//                    i = 0;
//                    do{
//                        Outputs = Bit_Clear(Outputs,OutputID[i]);
//                        OutputsOFF = Bit_Set(OutputsOFF, OutputID[i]);
//                    }while(++i < TotalParam);  
//                    OPCdts.Status     = 0;
                }
                //PrevOutputs
                //AlrmErrStat = 0;
            }
            else {
                AlarmsON[5] = Bit_Set(AlarmsON[5],2);                                   // invalid output param
                PrevAlAlarm[5] = Bit_Set(PrevAlAlarm[5],2);                       // invalid output param
                AlrmErrStat = 1;
            }
        }
        else {
            AlarmsON[5] = Bit_Set(AlarmsON[5],1);                                       // invalid cmd operation
            PrevAlAlarm[5] = Bit_Set(PrevAlAlarm[5],1);                       // invalid output param
            AlrmErrStat = 1;
        }
    }
    if(AlrmErrStat){
        AlarmErrStruct.Status        = 1;
        AlarmErrStruct.ANVal         = Analog[0];
        AlarmErrStruct.Alarms_Errors = 1;
        AlarmErrStruct.DateTime32    = MakeDate32(&DateTime);
        AlarmErrStruct.LogBuf        = &GsmTxBuff[100];
        AlarmErrStruct.SequenceID    = Read_SeqNo;
        PayloadLen = CreateAlarmMessage(AlarmErrStruct);
    }
    else{
        OPCdts.ANVal      = Analog[0];
        OPCdts.DateTime32 = MakeDate32(&DateTime);
        OPCdts.LogBuf     = &GsmTxBuff[100];
        OPCdts.SequenceID = Read_SeqNo;
        PayloadLen = CreateOutputMessage(OPCdts);
    }
    return PayloadLen;
}
/* End Function PrepareResponseForCommand() */

/* Function  DisplayModemResText() - it is used to display the response return from the modem */        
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
 /* End Function  DisplayModemResText()*/
 
 /* Function DisplayMQTTResText() - Display the Mqtt status to the user screen */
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
 /* End Function DisplayMQTTResText() */
 
  
 /* Function HandleCommunication - Handle the communication sequence */
 void HandleCommunication(void)
 {
        switch(ModemStatus1){
            case InitModemState:                                                    // Power on the modem
                EnableUART();
                PowerWaitingState = 0;
                GSMResetCounter   = 0;
                SMSTimeOutFlag    = 0;
                ModemStatus1 = WaitForTheStatus1;
            case WaitForTheStatus1:                                                  // waiting for power on
                if(PowerOnModem()){
                    PowerWaitingState = 0;
                    ModemStatus1 = ModemCommState;
                    GSMEntryState = C_Open_Modem;
                }
                else break;
            case ModemCommState:
                HandleModemCommunication();
                if((!GSMCommunicateFlag) && (!SMSFlag)){

                }
                else break;
            case PowerDown:                                                         // Disable the modem power when communication is done
                ComTime = TimeTakenForLastCom;
                TimeTakenForLastCom = CLEAR;
                GSMConnTime =  CLEAR;
                GPRSConnTime = CLEAR;
                DisableUART();
                ModemStatus1 = WaitForTheStatus2;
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
     
    if(Bit_test(SystemSettings,10)){
        T16 = 0x804;
    }
    else T16 = 0x808;
    ServPart[0] = Read_Ext_EEPB(T16++);
    ServPart[1] = Read_Ext_EEPB(T16++);
    ServPart[2] = Read_Ext_EEPB(T16++);
    ServPart[3] = Read_Ext_EEPB(T16++);
    
    sprintf((char*)OpenGprsCredential.ServerAddr, (C_Ch)"%d.%d.%d.%d", ServPart[0],ServPart[1],ServPart[2],ServPart[3]);
    
    if(Bit_test(SystemSettings,10)){
        T16 = 0x80c;
    }
    else T16 = 0x80e;

    OpenGprsCredential.ServerPort = Read_Ext_EEPW(T16);
   
    T16 = 0x8c0;
    i = 0;
    do{
        OpenGprsCredential.AccessPointName[i] = Read_Ext_EEPB(T16++);
    }while(++i < 16);
    OpenGprsCredential.AccessPointName[14] = 0;
    
    i = 0; MaxPhNos = 0;
    do
    {
        j = 0; 
        StAddr = 0x820 +(i*16);        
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
    if(Bit_test(SystemSettings,7))
    {
        if(Bit_test(SystemSettings,12)){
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
    }
    else{
        UpdateTimefromServer = 0;
        GPRS_Credentials.UsrConfig.bits.ServerTimeRequest = 0;
    }    
 }
/* End Function LoadNISTServerParam() */

/* Function UpdateTotalFlow() - Update the TF stored in the good record */
void UpdateTotalFlow(BYTE RecordRtrn)
{
    BYTE i;
    UINT32 Address;
//    UINT32_VAL ST32;
    i = 0;
    if(RecordRtrn){
       if(NoOfDigitalChannelEnabled){
            Address = TFRecStruct.SaveAddr;
            Address += 4;                                                           // Skip datatime
            i = 0;
            do{
                if(Bit_test(FlowChannels, i)){
                    TF[i] = Read_Ext_EEPDW(Address);
                    Address     += 8;                                               // RF(4)+TF(4)
                }
            }while(++i < 8);
            TFRecStruct.SaveAddr += TFRecStruct.RecSize;
            if(TFRecStruct.SaveAddr >= TFRecStruct.EndAddr) TFRecStruct.SaveAddr = TFRecStruct.StartAddr;
       }
       else{
            i = 0;
            do{
                TF[i] = 0;
            }while(++i < 8);
       }
    }
    else {
        i = 0;
        do{
            TF[i] = 0;
        }while(++i < 8);
    }
}
/*End Function UpdateTotalFlow()*/

/* Function ModemDiag() - Sends and Receive the Data to/from modem */
void ModemDiag()
{
    BYTE Flag, Mode, Data[32], Index, i, UpdateDisplay;
    Index = 0; 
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
                    GPRS_Credentials.RcvCount = 0;
                    SendText_UART1_24Series(Data);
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
}
/* END Function ModemDiag() */