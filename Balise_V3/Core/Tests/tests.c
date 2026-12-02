/*
 * tests.c
 *
 *  Created on: 8 avr. 2021
 *      Author: nicol
 */

#include "tests.h"
#include <stdio.h>
#include "types.h"
#include "peripheriques.h"
#include "leds.h"
#include "communication_pc.h"
#include "SPI_1.h"
#include "ssd1306.h"
#include "ssd1306_tests.h"
#include "ssd1306_conf.h"
#include "anemometre.h"
#include "pluviometre.h"
#include "girouette.h"
#include "compteur.h"
#include "timer_compteur.h"
#include "adc.h"
#include "I2C_1.h"
#include "SHT20.h"
#include "BH1750.h"
#include "bme280.h"
#include "ihm.h"


#include "materiel_RF.h"
#include "timer.h"
#include "communication_LoRa.h"

#include "systick_utility.h"

#define TIMER_COUNTER		4000 //ms

#define TEST_LED			0
#define TEST_SPI			0
#define TEST_ECRAN			0
#define TEST_MENU			0
#define TEST_COM_PC			0
#define TEST_COMPTEUR		0
#define TEST_TIMER_COMPTEUR	0	// Test désactivé.
#define TEST_PLUVIO			0
#define TEST_ANEMO			0
#define TEST_GIRO			1
#define TEST_ADC			0
#define TEST_I2C			0
#define TEST_SHT20			0
#define TEST_BH1750			0
#define TEST_BME			0

#define TEST_TEMP_CPU		0  // Pour ce test la résolution de l'ADC doit etre modifie et les valeurs de calibrations trouvées
#define TEST_TENSION_CPU	0  // Non implemente.

#define TEST_SWITCH_RF		0
#define TEST_TIMER_RTC		0
#define TEST_COM_RF			0

#if (TEST_LED+TEST_SPI+TEST_ECRAN+TEST_MENU+TEST_COM_PC+TEST_COMPTEUR+TEST_TIMER_COMPTEUR+TEST_PLUVIO+TEST_ANEMO+TEST_GIRO+TEST_ADC+TEST_I2C+TEST_SHT20+TEST_BH1750+TEST_BME+TEST_TEMP_CPU+TEST_TENSION_CPU+TEST_SWITCH_RF+TEST_TIMER_RTC + TEST_COM_RF) > 1
	#error "Un seul test à la fois !"
#endif

static void test_led(void);
static void test_com_pc(void);
static void test_traitement(char* buffer, void* parametre);
static void test_SPI(void);
static void test_ecran(void);
static void test_menu(void);
static void test_compteur(void);
static void test_timer_compteur(void);
static void test_pluvio(void);
static void test_anemo(void);
static void test_adc(void);
static void test_giro(void);
static void test_i2c(void);
static void test_sht20(void);
static void test_bh1750(void);
static void test_BME(void);

static void test_temperature_cpu(void);

static void test_switch_rf(void);
static void init_test_timer(void);
static void test_timer(void* context);
static void test_com_lora(void);

static void process_counter_ms(void);

static volatile bool_e flag = TRUE;

void init_test(void){

	#if TEST_LED
		init_leds();
	#endif
	#if TEST_COM_PC || (!(TEST_LED || TEST_SPI || TEST_ADC))
		init_communication_pc();
	#endif
	#if TEST_SPI || TEST_ECRAN || TEST_MENU
		init_SPI();
	#endif
	#if TEST_ECRAN
		ssd1306_Init();
	#endif
	#if TEST_COMPTEUR
		init_compteur(COMPTEUR_L3);
	#endif
	#if TEST_TIMER_COMPTEUR
		init_timer_compteur(TIMER_COMPTEUR_16, 2000);
	#endif
	#if TEST_PLUVIO
		init_pluviometre();
	#endif
	#if TEST_GIRO
		init_girouette();
	#endif
	#if TEST_ANEMO
		init_anemometre();
	#endif
	#if TEST_ADC || TEST_TEMP_CPU
		init_adc();
	#endif
#if TEST_I2C
		init_I2C();
#endif
#if TEST_SHT20
		init_SHT20();
#endif
#if TEST_BH1750
		BH1750FVI_init();
		BH1750FVI_powerOn();
		BH1750FVI_measureMode(BH1750FVI_CON_L);
#endif
#if TEST_BME
		UART_init(UART_PC, BAUDRATE_UART_PC);
		init_bme280();

#endif

#if TEST_SWITCH_RF
		init_materiel_RF();
#endif

#if TEST_TIMER_RTC
		init_leds();
		init_test_timer();
#endif

#if TEST_COM_RF
		init_com_LoRa();
		init_test_timer();
#endif
#if TEST_MENU
		ssd1306_Init();
		init_bme280();
		init_SHT20();
		BH1750FVI_init();
		BH1750FVI_powerOn();
		BH1750FVI_measureMode(BH1750FVI_CON_L);
		init_leds();
		init_IHM();
#endif
		add_process_systick(&process_counter_ms);

}

static void process_counter_ms(void){
	static uint16_t counter = TIMER_COUNTER;
	if(counter){
		counter--;
	}
	else{
		counter = TIMER_COUNTER;
		flag = TRUE;
	}
}

void process_test(void){

	#if TEST_LED
		test_led();
	#elif TEST_COM_PC
		test_com_pc();
	#elif TEST_SPI
		test_SPI();
	#elif TEST_ECRAN
		test_ecran();
	#elif TEST_COMPTEUR
		test_compteur();
	#elif TEST_PLUVIO
		test_pluvio();
	#elif TEST_ANEMO
		test_anemo();
#elif TEST_ADC
		test_adc();
	#elif TEST_GIRO
		test_giro();
#elif TEST_I2C
		test_i2c();
#elif TEST_SHT20
		test_sht20();
#elif TEST_BH1750
		test_bh1750();
#elif TEST_SWITCH_RF
		test_switch_rf();
#elif TEST_COM_RF
		test_com_lora();
#elif TEST_BME
		test_BME();
#elif TEST_TEMP_CPU
		test_temperature_cpu();
#elif TEST_MENU
		test_menu();
#endif

		test_timer_compteur();

}

static void test_led(void){
	set_led(LED_VERTE, TRUE);
	static bool_e temps_led = FALSE;
	if(flag){
		flag = FALSE;
		temps_led = !temps_led;
		set_led(LED_ROUGE, temps_led);
	}
}

static void test_com_pc(void){
	process_communication_pc(&test_traitement, NULL);
}

static void test_traitement(char* buffer, void* parametre){
	uint8_t index = 0;
	if(contient(buffer, "Coucou", &index)){

		printf("Coucou !\n");

		if(contient(buffer, " : ", &index)){

			uint16_t nombre = get_nombre(buffer, &index);

			printf("Le nombre vaut : %d", nombre);

			fflush(stdout);

		}
	}
}

static void test_SPI(void){
	volatile uint8_t b = 6;
	spi_send_bytes(ECRAN, &b, 1);
}

static void test_ecran(void){
	ssd1306_TestFPS();
	//printf("TestFPS : calcule le nombre max d'affichages par seconde\n");
	HAL_Delay(3000);
	ssd1306_TestBorder();
	//printf("TestBorder : Dessine un rectangle aux extrémités de l'écran\n");
	ssd1306_TestFonts();
	//printf("TestFonts : Ecrit chaque police dans sa taille\n");
    HAL_Delay(3000);
	//void ssd1306_TestAll(void);
    ssd1306_Wipe_Screen();
	ssd1306_TestLine();
	//printf("TestLine : Dessine une croix sur tout l'écran\n");
	ssd1306_TestRectangle();
	//printf("TestRectangle : dessine 5 rectangles inscrits\n");
    HAL_Delay(3000);
    ssd1306_Wipe_Screen();
	ssd1306_TestCircle();
	//printf("TestCicrle : dessine 5 cercles inscrits\n");
	HAL_Delay(3000);
	ssd1306_Wipe_Screen();
	ssd1306_TestArc();
	//printf("TestArc : dessine un arc\n");
	HAL_Delay(3000);
	ssd1306_Wipe_Screen();
	ssd1306_TestPolyline();
	//printf("TestPolyline : dessine un polygone à 7 sommets\n");
	HAL_Delay(3000);
	ssd1306_Wipe_Screen();
	//printf("========Fin des tests concernants l'écran=========\n");

}

static void test_menu(void){
	if(flag){
		switch(capteur_teste){
		case BME280 : testBME280(0); break;
		case GPS_ : testGPS(0); break;
		case BH1750 : testBH1750(0); break;
		case SHT20 : testSHT20(0); break;
		default : break;
		}
		flag= FALSE;
	}
}

static void test_compteur(void){

	if(flag){
		uint32_t valeur = 0;
		valeur = get_value_compteur(COMPTEUR_L3);
		printf("Le compteur : %d\n", valeur);
		flag = FALSE;
	}

}


static volatile bool_e flag_test_timer_compteur = FALSE;

static void test_timer_compteur(void){
	if(flag_test_timer_compteur){
		printf("2s ... \n");
		flag_test_timer_compteur = FALSE;
	}
}

/*void IT_TIMER_COMPTEUR_16(void){
	flag_test_timer_compteur = TRUE;
}*/

static void test_pluvio(void){

	if(flag){
		uint32_t valeur = 0;
		valeur = get_valeur_pluvio();
		printf("%d ms, Le pluvio : %d mm/s.\n", get_time_compter(TIMER_COMPTEUR_17), valeur);
		flag = FALSE;
	}

}

static void test_adc(void){
	if(flag){
		uint16_t valeur_brute = get_valeur_brute(ADC_1);
		printf("La valeur brute ADC 1 : %d .\n", valeur_brute);
		flag = FALSE;
	}
}

static void test_giro(void){

	if(flag){
		sens_girouette_e valeur = 0;
		valeur = get_valeur_girouette();
		printf("Le giro : %d .\n", valeur);
		flag = FALSE;
	}

}

static void test_anemo(void){

	if(flag){
		uint32_t valeur = 0;
		valeur = get_valeur_anemo();
		printf("%d ms, L'anemo : %d km/h.\n", get_time_compter(TIMER_COMPTEUR_16), valeur);
		flag = FALSE;
	}

}

static void test_com_RF(void){

	if(is_time_to_send()){

		printf("Send CPU 1 !\n");


	}

}

static void test_i2c(void){

	i2c_write_byte(ADRESSE_CAPTEUR_LUMIERE<<1, 0x05);

}

static void test_sht20(void){
	if(flag){
		int humd = SHT20_readHumidity();                  // Read Humidity
		int temp = SHT20_readTemperature();               // Read Temperature
		printf("Humidite : %d\n",humd);
		printf("Temperature : %d\n",temp);
		//Errors 998 if not sensor is detected. Error 999 if CRC is bad.
		flag = FALSE;
	}
}

static void test_bh1750(void){
	if(flag){
		uint16_t luminosity;
		luminosity = BH1750FVI_readLuminosity();
		printf("Luminosite = %d lx\n", luminosity);
		flag = FALSE;
	}
}

static void test_switch_rf(void){
	if(flag){
		static bool_e rx_tx = FALSE;
		set_switch_RF((rx_tx)?SWITCH_RFO_LP:SWITCH_RX);
		printf("Switch modifie : TX : %d et RX : %d\n", rx_tx, !rx_tx);
		rx_tx = !rx_tx;
		flag = FALSE;
	}
}

#define COMPTEUR_TIMER_RTC	2000

static UTIL_TIMER_Object_t timer_obj;

static void init_test_timer(void){
	//UTIL_TIMER_Init();
	UTIL_TIMER_Create(&timer_obj,  0xFFFFFFFFU, UTIL_TIMER_ONESHOT, &test_timer, NULL);
	UTIL_TIMER_SetPeriod(&timer_obj,  COMPTEUR_TIMER_RTC);
	UTIL_TIMER_Start(&timer_obj);
}

static void test_timer(void* context){
	printf("Time to light ...\n");
	static bool_e temps_led = FALSE;
	temps_led = !temps_led;
	set_led(LED_ROUGE, temps_led);
	UTIL_TIMER_Start(&timer_obj);
}

static void test_com_lora(void){
	static bool_e init_ok = FALSE;
	if(is_join_passerrelle() && !init_ok){
		init_ok = TRUE;
		UTIL_TIMER_Stop(&timer_obj);
	}
	process_com_LoRa();
	if(is_time_to_send()){
		init_trame_cayenne();
		set_temperature_air(204);
		set_temperature_sonde(212);
		set_humidite_sonde(56*2);
		set_valeur_pluie(200);
		set_valeur_sens_vent(4);
		set_valeur_vitesse_vent(20024);
		set_luminosite(958);
		set_pression(100);
		set_humidite_air(505);
		send_data_LoRa(get_trame_cayenne());
	}
}

static void test_BME(void){
	if(flag){
		uint32_t humidite, pression = 0;
		int32_t temperature = 0;
		get_valeurs_bme280(&pression, &temperature, &humidite);
		printf("Pression : %d hPa\r\nHumidite : %d\r\nTemperature : %d°C\r\n", pression/100, humidite/1024, temperature/100);
		flag = FALSE;
	}
}

static void test_temperature_cpu(void){
	if(flag){
		float temperature = 0;
		temperature = get_valeur_adc(ADC_TEMPERATURE_CPU);
		temperature = ((float)(TEMPSENSOR_CAL2_TEMP - TEMPSENSOR_CAL1_TEMP) / (float)(*TEMPSENSOR_CAL2_ADDR - *TEMPSENSOR_CAL1_ADDR)) * (float)(temperature - *TEMPSENSOR_CAL1_ADDR) + TEMPSENSOR_CAL1_TEMP;//
		printf("Temperature CPU : %d °C\n", (uint8_t)temperature);
		flag = FALSE;
	}
}
