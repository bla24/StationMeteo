/*
 * ihm.c
 *
 *  Created on: Apr 12, 2021
 *      Author: vince
 */


#include "../ssd1306[Ecran]/ssd1306.h"
#include <stdint.h>
#include "ihm.h"
#include "menus.h"
//#include "../ssd1306[Ecran]/ssd1306_fonts.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "peripheriques.h"
#include "types.h"
#include "BH1750.h"
#include "bme280.h"
#include "SHT20.h"
#include "GPS.h"


#define LONGUEUR_NOM 16


#define TIMER_COUNTER 1000
#define u8 uint8_t

void init_IHM(void);
void print_Title(void);
void print_Item(entree_t *elem, u8 pos);
void print_Item_inverse(entree_t *elem, u8 pos);
void entree_suivante(void);
void entree_prec(void);
void print_menus(void);
void EXTI_Callback_Increment(void);
void EXTI_Callback_Selection(void);
//void EXTI0_IRQHandler_Config(void);

menu_t *menu_act;

menu_t *depuisID(u8);
capteur capteur_teste=RIEN;
/*static void process_counter_msIHM(void){
	static uint16_t counter = TIMER_COUNTER;
	if(counter){
		counter--;
	}
	else{
		counter = TIMER_COUNTER;
		flag = TRUE;
	}
}*/

void init_IHM(void){
	static const uint32_t exti_lines[2] = {EXTI_LINE_1, EXTI_LINE_4};
	EXTI_HandleTypeDef InterruptHandles[2];
	static const IRQn_Type BUTTON_IRQn[2] = {EXTI1_IRQn, EXTI4_IRQn};
	menu_act = &menu_princ;
	menu_act->prem_visible = 0;
	menu_act->elem_sel = 0;
	ssd1306_Wipe_Screen();
	print_Title();
	print_menus();	init_GPIO(ENCODEUR_A, GPIO_MODE_IT_RISING_FALLING, 0, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH);
	init_GPIO(ENCODEUR_B, GPIO_MODE_IT_RISING_FALLING, 0, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH);
	init_GPIO(BOUTON_OK, GPIO_MODE_IT_FALLING, 0, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH);

	(void)HAL_EXTI_GetHandle(&InterruptHandles[0], exti_lines[0]);
	(void)HAL_EXTI_RegisterCallback(&InterruptHandles[0],  HAL_EXTI_COMMON_CB_ID, EXTI_Callback_Increment);
	HAL_NVIC_SetPriority((BUTTON_IRQn[0]), 15U, 0x00);
	HAL_NVIC_EnableIRQ((BUTTON_IRQn[0]));
	(void)HAL_EXTI_GetHandle(&InterruptHandles[1], exti_lines[1]);
	(void)HAL_EXTI_RegisterCallback(&InterruptHandles[1],  HAL_EXTI_COMMON_CB_ID, EXTI_Callback_Selection);
	HAL_NVIC_SetPriority((BUTTON_IRQn[1]), 15U, 0x00);
	HAL_NVIC_EnableIRQ((BUTTON_IRQn[1]));
	capteur_teste = RIEN;
}

void change_menu(int menu){
	ssd1306_Wipe_Screen();
	menu_act = depuisID((u8) menu);
	print_Title();
	print_menus();
}

void menu_test(){
	char *texte;
	switch(capteur_teste){
	case GPS_ : texte = "Test GPS"; break;
	case BME280 : texte = "Test BME"; break;
	case BH1750 : texte = "Test Lumino"; break;
	case SHT20 : texte = "Test Sonde"; break;
	case RF : texte = "Test Communic"; break;
	default : texte = NULL;
	}
	ssd1306_Wipe_Screen();
	ssd1306_SetCursor(1,1);
	ssd1306_WriteString(texte, Font_9x14, White);
	ssd1306_Line(0, 16, 128, 16, White);
	ssd1306_Line(0, 17, 128, 17 , White);
	ssd1306_UpdateScreen();
}

void testBME280(_Bool init){
	capteur_teste = BME280;
	if(init){
		menu_test();
		ssd1306_SetCursor(1,20);
		ssd1306_WriteString("Temperature:", Font_7x10, White);
		ssd1306_SetCursor(1,35);
		ssd1306_WriteString("Pression:", Font_7x10, White);
		ssd1306_SetCursor(1,50);
		ssd1306_WriteString("Humidite:", Font_7x10, White);
		ssd1306_UpdateScreen();
	}
	char donnee[7];
	static uint32_t humidite, pression = 0;
	static int32_t temperature = 0;//= 335;
	get_valeurs_bme280(&pression, &temperature, &humidite);
	sprintf(donnee, "%d,%d C", temperature/100, temperature%10);
	ssd1306_SetCursor(84, 20);
	ssd1306_WriteString(donnee, Font_7x10, White);
	sprintf(donnee, "%d HPa", (pression++)/100);
	ssd1306_SetCursor(63, 35);
	ssd1306_WriteString(donnee, Font_7x10, White);
	uint32_t h = humidite/1024; //TODO MODIF calcul ...
	sprintf(donnee, "%d,%d %%", h, humidite%102);
	ssd1306_SetCursor(63, 50);
	ssd1306_WriteString(donnee, Font_7x10, White);
	ssd1306_UpdateScreen();

}
void testGPS(_Bool init){
	capteur_teste = GPS_;
	if(init){
		menu_test();
		ssd1306_SetCursor(1,20);
		ssd1306_WriteString("Latitude:", Font_7x10, White);
		ssd1306_SetCursor(1,42);
		ssd1306_WriteString("Longitude:", Font_7x10, White);
		ssd1306_UpdateScreen();
	}
	char donnee[7];
	static Float_t latitude = {.Integer = 4839, .Decimal = 11854} , longitude = {.Integer = 158, .Decimal = 58812};
	sprintf(donnee, "%d^%d'%d,%d\" %c", latitude.Integer/100, latitude.Integer%100, latitude.Decimal/100, latitude.Decimal%100, (latitude.Integer>0)?"N":"S");

	ssd1306_SetCursor(63, 20);
	ssd1306_WriteString(donnee, Font_7x10, White);
	sprintf(donnee, "%d^%d'%d,%d\" %c", longitude.Integer/100, longitude.Integer%100, longitude.Decimal/100, longitude.Decimal%100, (longitude.Integer>0)?"N":"S");
	ssd1306_SetCursor(70, 42);
	ssd1306_WriteString(donnee, Font_7x10, White);
	ssd1306_UpdateScreen();
}

void testBH1750(_Bool init){
	capteur_teste = BH1750;
	if(init){
		menu_test();
		ssd1306_SetCursor(1,20);
		ssd1306_WriteString("Luminosite:", Font_7x10, White);
		ssd1306_UpdateScreen();
	}
	char donnee[9];
	uint16_t luminosity;
	luminosity = BH1750FVI_readLuminosity();
	sprintf(donnee, "%d lux", luminosity);
	ssd1306_SetCursor(1, 35);
	ssd1306_WriteString(donnee, Font_11x18, White);
	ssd1306_UpdateScreen();
}

void testSHT20(_Bool init){
	capteur_teste = SHT20;
	if(init){
		menu_test();
		ssd1306_SetCursor(1,20);
		ssd1306_WriteString("Temperature:", Font_7x10, White);
		ssd1306_SetCursor(1,42);
		ssd1306_WriteString("Humidite:", Font_7x10, White);
		ssd1306_UpdateScreen();
	}
	char donnee[15];
	uint8_t humidite = SHT20_readHumidity();
	int16_t temperature = SHT20_readTemperature();

	sprintf(donnee, "%d,%d^C",temperature/10, temperature%10);
	ssd1306_SetCursor(84, 20);
	ssd1306_WriteString(donnee, Font_7x10, White);
	sprintf(donnee, "%d%%", humidite);
	ssd1306_SetCursor(63, 42);
	ssd1306_WriteString(donnee, Font_7x10, White);
	ssd1306_UpdateScreen();
}

void print_Title(void)
{
	char *text = calloc(strlen(menu_act->nom),sizeof(char));
	strcpy(text, menu_act->nom);
	ssd1306_DrawFilledRectangle(0, 0, 128, 16, Black);
	ssd1306_SetCursor(1,1);
    ssd1306_WriteString(text, Font_9x14, White);
    ssd1306_Line(0, 17, 128, 17, White);
    ssd1306_Line(0, 18, 128, 18, White);
    ssd1306_UpdateScreen();
}

void print_menus(void){
	for(u8 i = menu_act->prem_visible; i<menu_act->prem_visible+3; i++){
			if(i == menu_act->elem_sel)
				print_Item_inverse(menu_act->entrees[i], i - menu_act->prem_visible );
			else
				print_Item(menu_act->entrees[i], i - menu_act->prem_visible);
		}
	ssd1306_UpdateScreen();
}

void print_Item(entree_t *elem, u8 pos)
{
	ssd1306_DrawFilledRectangle(0, (pos*14)+22, 128, ((pos+1)*14)+22, Black);
    ssd1306_SetCursor(5,(pos*14)+23);
    ssd1306_WriteString(elem->nom, Font_7x10, White);

}

void print_Item_inverse(entree_t *elem, u8 pos)
{
	ssd1306_DrawFilledRectangle(0, (pos*14)+22, 128, ((pos+1)*14)+22, White);
	ssd1306_SetCursor(5,(pos*14)+23);
	ssd1306_WriteString(elem->nom, Font_7x10, Black);

}



void entree_suivante(void){
	if(menu_act->elem_sel + 1 < menu_act->nb_elem){
		if(menu_act->elem_sel > menu_act->prem_visible +1){ //au delà de l'écran
			menu_act->prem_visible = menu_act->elem_sel - 1;
			menu_act->elem_sel ++;
		}
		else
			menu_act->elem_sel++;
		print_menus();
	}

}

void entree_prec(void){
	if(menu_act->elem_sel>0){
		if(menu_act->elem_sel - 1 < menu_act->prem_visible){ //au delà de l'écran
			menu_act->elem_sel --;
			menu_act->prem_visible = menu_act->elem_sel;
		}
		else
			menu_act->elem_sel--;
		print_menus();
	}

}
// retourne le menu correspondant à l'ID entré en paramètre, ou NULL si introuvable
menu_t *depuisID(u8 id){
	for(u8 i = 0; i<NB_MENUS; i++){
		if((MENUS[i]->id) == id)
			return MENUS[i];
	}
	return NULL;
}



void EXTI_Callback_Increment(void){
	static bool_e pot_clk;
	pot_clk = GPIO_read_state(ENCODEUR_A);
	bool_e pot_dt = GPIO_read_state(ENCODEUR_B);
		if(pot_clk!=pot_dt)
			entree_prec();
		else
			entree_suivante();
}

void EXTI_Callback_Selection(void){
	if(capteur_teste==RIEN)
		(*menu_act->entrees[menu_act->elem_sel]->action)(menu_act->entrees[menu_act->elem_sel]->idSuiv);
	else{
		change_menu(menu_act->entrees[menu_act->elem_sel]->idSuiv);
		capteur_teste = RIEN;
	}
}


void EXTI1_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(ENCODEUR_B.numero);
}

void EXTI4_IRQHandler(void){
	HAL_GPIO_EXTI_IRQHandler(BOUTON_OK.numero);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	if(GPIO_Pin==BOUTON_OK.numero)
		EXTI_Callback_Selection();
	else if(GPIO_Pin==ENCODEUR_B.numero)
		EXTI_Callback_Increment();
}

