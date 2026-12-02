#include "GPS.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "peripheriques.h"
#include "uart.h"
//#define DEBUG GPS 0
GPS_t GPS;
static void GPS_Analyze(void);

void	GPS_Init()
{
	UART_init(UART_GPS, BAUDRATE_UART_GPS);

}
//##################################################################################################################
extern void	callback_UART1(void)
{
	if(UART_data_ready(UART_GPS)){
		GPS.rxBuffer[GPS.rxIndex++] = UART_getc(UART_GPS);
	}
	if(GPS.rxIndex == 512){
		printf("CAAALLLLBBAACKK");
		GPS_Analyze();
		memset(GPS.rxBuffer,0,sizeof(GPS.rxBuffer));
		GPS.rxIndex=0;
	}

}
//##################################################################################################################
static void GPS_Analyze(void)
{
		char	*str;
		/* Il faut analyser la trame pour voir si elle est valide:
		** Une trame valide : $GPGLL,4839.11854,N,00158.58812,W,074851.00,A,A*71
		** Une trame invalide (position non trouvée) : $GPGLL,,,,,074729.00,V,N*45
		** Une trame bordélique : $GPGLL,,,,,075256.0$GPRMC,075257.00,V,,,,,,,280421,,,N*72
		*/
#if DEBUG_GPS
		printf("%s", GPS.rxBuffer);
#endif
		str=strstr((char*)GPS.rxBuffer,"$GPGLL,");
		if(str!=NULL)
		{
			if(strstr(str,"A,A*")!=NULL){ //Donnée valide
				memset(&GPS.GPGLL,0,sizeof(GPS.GPGLL));
				char OK;
				int hour;
				sscanf(str, "$GPGLL,%d\.%d,%c,%d\.%d,%c,%d,%c",&(GPS.GPGLL.Latitude.Integer),&(GPS.GPGLL.Latitude.Decimal),&(GPS.GPGLL.NS_Indicator),&(GPS.GPGLL.Longitude.Integer),&(GPS.GPGLL.Longitude.Decimal), &(GPS.GPGLL.EW_Indicator) ,&hour, &OK);
				GPS.GPGLL.UTC_Hour = hour/10000;
				GPS.GPGLL.UTC_Min = (hour%10000)/100;
				GPS.GPGLL.UTC_Sec = hour%100;
				printf("Donnee valide recue : \n\r - Latitude : %d\.%d %c\n\r - Longitude : %d\.%d %c\r\n - Il est %d:%d:%d a Greenwitch",GPS.GPGLL.Latitude.Integer,GPS.GPGLL.Latitude.Decimal,GPS.GPGLL.NS_Indicator,GPS.GPGLL.Longitude.Integer,GPS.GPGLL.Longitude.Decimal, GPS.GPGLL.EW_Indicator,GPS.GPGLL.UTC_Hour, GPS.GPGLL.UTC_Min, GPS.GPGLL.UTC_Sec );
			}

		}
		memset(GPS.rxBuffer,0,sizeof(GPS.rxBuffer));
		GPS.rxIndex=0;

}
