#include "Utility.h"
/*******************************************************************************
 *                         SPI HARDWARE ROUTINES
 ******************************************************************************/
void CE_High()          { LATDbits.LATD3 = 1;}                                  /* set Chip Enable high */
void CE_Low()           { LATDbits.LATD3 = 0;}                                  /* clear Chip Enable low */
