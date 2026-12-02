#ifndef _GPS_H_
#define _GPS_H_

#include <stdint.h>
//##################################################################################################################
void GPS_Init(void);
/**
 * @brief  GPS float structure
 * @note   GPS has longitude, latitude, altitude, etc.. in float format.
 *
 *         But, if you want to make a tracker and save data to SD card, there is a problem, because FATFS library breaks %f with sprintf() function.
 *
 *         For that purpose I made a new function TM_GPS_ConvertFloat() which converts float number to an integer and decimal part.
 */
typedef struct {
	int16_t Integer;   /*!< Integer part of float number. */
	uint16_t Decimal;  /*!< Decimal part of float number, in integer format. */
} GPS_Float_t;

typedef struct
{
	uint8_t			UTC_Hour;
	uint8_t			UTC_Min;
	uint8_t			UTC_Sec;
	
	GPS_Float_t				Latitude;
	char				NS_Indicator;
	GPS_Float_t				Longitude;
	char				EW_Indicator;
	
}GPGLL_t;





typedef struct 
{
	uint8_t		rxBuffer[512];
	uint16_t	rxIndex;
	uint8_t		rxTmp;	
	uint32_t	LastTime;	
	
	GPGLL_t		GPGLL;
	
}GPS_t;

extern GPS_t GPS;
//##################################################################################################################

//##################################################################################################################

#endif
