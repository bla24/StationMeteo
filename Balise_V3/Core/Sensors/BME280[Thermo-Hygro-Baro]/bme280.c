/*
 * bme280.c
 *
 *  Created on: 13 juin 2021
 *      Author: nicol
 */

#include "bme280.h"
#include "bme280_driver.h"
#include "SPI_1.h"

#define SPI_READ				0x80
#define SPI_WRITE				0x7F
#define BME280_DATA_INDEX		1
#define BME280_ADDRESS_INDEX	2
#define SPI_BUFFER_LEN 			28

static int8_t read_spi_bus(uint8_t dev_addr, uint8_t reg_addr, uint8_t *reg_data, uint8_t cnt);
static int8_t write_spi_bus(uint8_t dev_addr, uint8_t reg_addr, uint8_t *reg_data, uint8_t cnt);
static void delay_process(uint32_t delay);

static struct bme280_t bme280;

void init_bme280(void){
	init_SPI();

	bme280.bus_write = write_spi_bus;
	bme280.bus_read = read_spi_bus;
	bme280.delay_msec = delay_process;

	/*--------------------------------------------------------------------------*
	 *  Drop the chip select pin to low - this tells the BME280 to
	 *  use SPI mode. It will not respond to I2C commands until you
	 *  reset the power to it.
	 */
	spi_select(THERMO_BARO_HYDRO, TRUE);
	HAL_Delay(10);
	spi_select(THERMO_BARO_HYDRO, FALSE);

	HAL_Delay(10);

	bme280_init(&bme280);

	 bme280_set_power_mode(BME280_FORCED_MODE);

	 bme280_set_oversamp_humidity(BME280_OVERSAMP_1X);

		bme280_set_oversamp_pressure(BME280_OVERSAMP_1X);

		bme280_set_oversamp_temperature(BME280_OVERSAMP_1X);

		bme280_set_standby_durn(BME280_STANDBY_TIME_1_MS);

}

void get_valeurs_bme280(uint32_t* pression, int32_t* temperature, uint32_t* humidite){

	bme280_set_power_mode(BME280_FORCED_MODE);

	bme280_set_oversamp_humidity(BME280_OVERSAMP_1X);

	bme280_set_oversamp_pressure(BME280_OVERSAMP_1X);

	bme280_set_oversamp_temperature(BME280_OVERSAMP_1X);

	bme280_set_standby_durn(BME280_STANDBY_TIME_1_MS);

	bme280_read_pressure_temperature_humidity(pression, temperature,  humidite);

}

uint32_t get_pression_BME(void){
	bme280_set_power_mode(BME280_FORCED_MODE);

		bme280_set_oversamp_pressure(BME280_OVERSAMP_1X);

		bme280_set_standby_durn(BME280_STANDBY_TIME_1_MS);

		int32_t pression_brute = 0;

		bme280_read_uncomp_pressure(&pression_brute);

		return bme280_compensate_pressure_int32(pression_brute);
}

uint32_t get_humidite_BME(void){

	bme280_set_power_mode(BME280_FORCED_MODE);

	bme280_set_oversamp_humidity(BME280_OVERSAMP_1X);

	bme280_set_standby_durn(BME280_STANDBY_TIME_1_MS);

	int32_t humidite_brute = 0;

	bme280_read_uncomp_humidity(&humidite_brute);

	return bme280_compensate_humidity_int32(humidite_brute);
}

uint32_t get_temperature_BME(void){

	bme280_set_power_mode(BME280_FORCED_MODE);

	bme280_set_oversamp_temperature(BME280_OVERSAMP_1X);

	bme280_set_standby_durn(BME280_STANDBY_TIME_1_MS);

	int32_t temperature_brute = 0;

	bme280_read_uncomp_temperature(&temperature_brute);

	return bme280_compensate_temperature_int32(temperature_brute);
}

/*	\Brief: The function is used as SPI bus read
 *	\Return : Status of the SPI read
 *	\param dev_addr : The device address of the sensor
 *	\param reg_addr : Address of the first register, will data is going to be read
 *	\param reg_data : This data read from the sensor, which is hold in an array
 *	\param cnt : The no of byte of data to be read
 */
static int8_t read_spi_bus(uint8_t dev_addr, uint8_t reg_addr, uint8_t *reg_data, uint8_t cnt)
{
	//HAL_StatusTypeDef status = HAL_OK;
	s32 iError=BME280_INIT_VALUE;
	uint8_t txarray[SPI_BUFFER_LEN]={0,};
	uint8_t rxarray[SPI_BUFFER_LEN] = {0,};
	uint8_t stringpos;
	/*	For the SPI mode only 7 bits of register addresses are used.
	The MSB of register address is declared the bit what functionality it is
	read/write (read as 1/write as BME280_INIT_VALUE)*/
	txarray[BME280_INIT_VALUE] = reg_addr|SPI_READ;/*read routine is initiated register address is mask with 0x80*/

	//status = HAL_SPI_TransmitReceive( &hspi1, (uint8_t *)(&txarray), (uint8_t *)(&rxarray), cnt+1, 5);
	spi_send_read_bytes(THERMO_BARO_HYDRO, (uint8_t *)(&txarray), (uint8_t *)(&rxarray), cnt+1);

	HAL_Delay(5); // since i can't find a buffer flushing command
	for (stringpos = BME280_INIT_VALUE; stringpos < cnt; stringpos++) {
		*(reg_data + stringpos) = rxarray[stringpos+BME280_DATA_INDEX];
	}

    /*if (status != HAL_OK)
    {
    	// The BME280 API calls for 0 return value as a success, and -1 returned as failure
    	iError = (-1);
    }*/
	return (int8_t)iError;
}

/*	\Brief: The function is used as SPI bus write
 *	\Return : Status of the SPI write
 *	\param dev_addr : The device address of the sensor
 *	\param reg_addr : Address of the first register, where data is to be written
 *	\param reg_data : It is a value hold in the array,
 *		will be used for write the value into the register
 *	\param cnt : The no of byte of data to be write
 */
static int8_t write_spi_bus(uint8_t dev_addr, uint8_t reg_addr, uint8_t *reg_data, uint8_t cnt)
{
	//HAL_StatusTypeDef status = HAL_OK;
	s32 iError = BME280_INIT_VALUE;
	uint8_t array[SPI_BUFFER_LEN * BME280_ADDRESS_INDEX];
	uint8_t stringpos = BME280_INIT_VALUE;
	uint8_t index = BME280_INIT_VALUE;
	for (stringpos = BME280_INIT_VALUE; stringpos < cnt; stringpos++) {
		/* the operation of (reg_addr++)&0x7F done as per the
		SPI communication protocol specified in the data sheet*/
		index = stringpos * BME280_ADDRESS_INDEX;
		array[index] = (reg_addr++) & SPI_WRITE;
		//printf("%X ", array[stringpos]);
		array[index + BME280_DATA_INDEX] = *(reg_data + stringpos);
	}

	/*HAL_GPIO_WritePin( SPI1_CS1_Port, SPI1_CS1_Pin, GPIO_PIN_RESET );
	status = HAL_SPI_Transmit( &hspi1, (uint8_t*)(&array), cnt*2, 100);
	while( hspi1.State == HAL_SPI_STATE_BUSY ) {};
	HAL_GPIO_WritePin( SPI1_CS1_Port, SPI1_CS1_Pin, GPIO_PIN_SET );*/
	spi_send_bytes(THERMO_BARO_HYDRO, (uint8_t*)(&array), cnt*2);
    /*if (status != HAL_OK)
    {
    	// The BME280 API calls for 0 return value as a success, and -1 returned as failure
    	iError = (-1);
    }*/
	return (int8_t)iError;
}

static void delay_process(uint32_t delay){
	HAL_Delay(10*delay);
}
