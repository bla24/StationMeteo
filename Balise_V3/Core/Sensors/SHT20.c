/*    --------------------------------------------------------------------
    FILE:           SHT20.c
    PROJECT:        Pinguino
    PURPOSE:        Read current humidity and temperature on SHT20 sensor.
    PROGRAMER:      regis blanchot <rblanchot@gmail.com>
    --------------------------------------------------------------------
    25 Jan 2019	Régis Blanchot      first version based on DFRobot file
    --------------------------------------------------------------------
    TODO :
    --------------------------------------------------------------------
    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Lesser General Public
    License as published by the Free Software Foundation; either
    version 2.1 of the License, or (at your option) any later version.
    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Lesser General Public License for more details.
    You should have received a copy of the GNU Lesser General Public
    License along with this library; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
    ------------------------------------------------------------------*/


#include "I2C_1.h"
#include "SHT20.h"

#define ERROR_I2C_TIMEOUT                     998
#define ERROR_BAD_CRC                         999
#define SHT20_ADRR                         	  0x40
#define TRIGGER_TEMP_MEASURE_HOLD             0xE3
#define TRIGGER_HUMD_MEASURE_HOLD             0xE5
#define TRIGGER_TEMP_MEASURE_NOHOLD           0xF3
#define TRIGGER_HUMD_MEASURE_NOHOLD           0xF5
#define WRITE_USER_REG                        0xE6
#define READ_USER_REG                         0xE7
#define SOFT_RESET                            0xFE
#define USER_REGISTER_RESOLUTION_MASK         0x81
#define USER_REGISTER_RESOLUTION_RH12_TEMP14  0x00
#define USER_REGISTER_RESOLUTION_RH8_TEMP12   0x01
#define USER_REGISTER_RESOLUTION_RH10_TEMP13  0x80
#define USER_REGISTER_RESOLUTION_RH11_TEMP11  0x81
#define USER_REGISTER_END_OF_BATTERY          0x40
#define USER_REGISTER_HEATER_ENABLED          0x04
#define USER_REGISTER_DISABLE_OTP_RELOAD      0x02
#define MAX_WAIT                              1000 //100 TODO test
#define DELAY_INTERVAL                        85
#define SHIFTED_DIVISOR                       0x988000
#define MAX_COUNTER                           (MAX_WAIT/DELAY_INTERVAL)

static uint16_t readValue(uint8_t cmd);
static void writeUserRegister(uint8_t val);
static uint8_t readUserRegister(void);
static uint8_t checkCRC(uint16_t message_from_sensor, uint8_t check_value_from_sensor);

void init_SHT20()
{
    init_I2C();
}

static uint16_t readValue(uint8_t cmd)
{
	i2c_write_byte(SHT20_ADRR<<1, cmd);
	uint8_t data[3];

	uint8_t tentative = 0;
	while((i2c_read_block(SHT20_ADRR<<1, data, 3) != I2C_OK) && (tentative < 100)){
		HAL_Delay(500);
		tentative++;
	}

    // TODO Timeout (toRead) with I2C_1.c
    uint8_t msb, lsb, checksum;
    msb = data[0];
    lsb = data[1];
    checksum = data[2];
    uint16_t rawValue = ((uint16_t) msb << 8) | (uint16_t) lsb;
    if(checkCRC(rawValue, checksum) != 0){
        return (ERROR_BAD_CRC);
    }
    return rawValue & 0xFFFC;
}

uint8_t SHT20_readHumidity(void)
{
    uint16_t rawHumidity = readValue(TRIGGER_HUMD_MEASURE_NOHOLD);
    if(rawHumidity == ERROR_I2C_TIMEOUT || rawHumidity == ERROR_BAD_CRC){
        return(rawHumidity);
    }
    float tempRH = rawHumidity * (125.0 / 65536.0);
    float rh = tempRH - 6.0;
    return (uint8_t)(rh);
}

int16_t SHT20_readTemperature(void)
{
    uint16_t rawTemperature = readValue(TRIGGER_TEMP_MEASURE_NOHOLD);
    if(rawTemperature == ERROR_I2C_TIMEOUT || rawTemperature == ERROR_BAD_CRC){
        return(rawTemperature);
    }
    float tempTemperature = rawTemperature * (175.72 / 65536.0);
    float realTemperature = tempTemperature - 46.85;
    return (int16_t)(realTemperature*10.0);
}

void setResolution(uint8_t resolution)
{
    uint8_t userRegister = readUserRegister();
    userRegister &= 0b01111110;
    resolution &= 0b10000001;
    userRegister |= resolution;
    writeUserRegister(userRegister);
}

static uint8_t readUserRegister(void)
{
    uint8_t userRegister;
	i2c_write_byte(SHT20_ADRR<<1, READ_USER_REG);
	i2c_read_byte(SHT20_ADRR<<1, &userRegister);
    return userRegister;
}

static void writeUserRegister(uint8_t val)
{
	uint8_t data[3];
	data[0] = WRITE_USER_REG;
	data[1] = SOFT_RESET;
	data[2] = val;
	i2c_write_block(SHT20_ADRR<<1, data, 3); //TODO ADD Fonction in I2C_1
}

static uint8_t checkCRC(uint16_t message_from_sensor, uint8_t check_value_from_sensor)
{
    uint32_t remainder = (uint32_t)message_from_sensor << 8;
    remainder |= check_value_from_sensor;
    uint32_t divsor = (uint32_t)SHIFTED_DIVISOR;
    for(int i = 0 ; i < 16 ; i++){
        if(remainder & (uint32_t)1 << (23 - i)){
            remainder ^= divsor;
        }
        divsor >>= 1;
    }
    return (uint8_t)remainder;
}

// Pas forcement besoin

// mettre une struct ...

void showReslut(const char *prefix, int val)
{
    /*printf(prefix);
    if(val){
        printf("yes");
    }else{
        printf("no");
    }*/
}

void checkSHT20(void)
{
    uint8_t reg = readUserRegister();
    showReslut("End of battery: ", reg & USER_REGISTER_END_OF_BATTERY);
    showReslut("Heater enabled: ", reg & USER_REGISTER_HEATER_ENABLED);
    showReslut("Disable OTP reload: ", reg & USER_REGISTER_DISABLE_OTP_RELOAD);
}
