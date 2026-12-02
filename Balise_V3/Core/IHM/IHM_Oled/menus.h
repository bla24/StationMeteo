/*
 * menus.h
 *
 *  Created on: Apr 12, 2021
 *      Author: vince
 */

#ifndef IHM_OLED_MENUS_H_
#define IHM_OLED_MENUS_H_
#include <stdint.h>

#define u8 uint8_t

#define MAX_ELEM 6
#define NB_MENUS 3


typedef struct entree{
	u8 id;
	//u8 idMenu;
	char *nom;
	void (*action)(int);
	u8 idSuiv;
} entree_t;

typedef struct menu{
	u8 id;
	const u8 nb_elem;
	char* nom;
	entree_t *entrees[MAX_ELEM];
	u8 elem_sel;
	u8 prem_visible;

} menu_t;

void change_menu(int menu);
void testBME280(_Bool init);
void testGPS(_Bool init);
void testBH1750(_Bool init);
void testSHT20(_Bool init);

////////ENTREES///////

entree_t entree1 = {
		.id = 1,
		.nom = "Tests",
		//.idMenu = 0,
		.action = change_menu,
		.idSuiv = 1
};

entree_t entree2 = {
		.id = 2,
		.nom = "Etats",
		//.idMenu = 0,
		.action = change_menu,
		.idSuiv = 2

};

entree_t entree3 = {
		.id = 3,
		.nom = "entree 3",
		//.idMenu = 0,
		.action = change_menu,
		.idSuiv = 2

};

entree_t entree4 = {
		.id = 4,
		.nom = "entree 4",
		//.idMenu = 0,
		.action = change_menu,
		.idSuiv = 2

};

entree_t entree5 = {
		.id = 5,
		.nom = "Test BME280",
		//.idMenu = 1,
		.action = testBME280,
		.idSuiv = 1
};

entree_t entree6 = {
		.id = 6,
		.nom = "Test GPS",
		//.idMenu = 2,
		.action = testGPS,
		.idSuiv = 1

};

entree_t entree7 = {
		.id = 7,
		.nom = "Test Lumino",
		//.idMenu = 2,
		.action = testBH1750,
		.idSuiv = 1

};

entree_t entree10 = {
		.id = 7,
		.nom = "Test Sonde",
		//.idMenu = 2,
		.action = testSHT20,
		.idSuiv = 1

};

entree_t entree8 = {
		.id = 8,
		.nom = "retour",
		//.idMenu = 2,
		.action = change_menu,
		.idSuiv = 0

};
entree_t retour = {
		.id = 9,
		.nom = "Retour",
		.action = change_menu,
		.idSuiv = 0
};

////////MENUS/////////

menu_t menu_princ = {
		.id = 0,
		.nb_elem = 4,
		.nom = "Menu Principal",
		.prem_visible = 0,
		.elem_sel = 0,
		.entrees = {&entree1, &entree2, &entree3, &entree4,NULL}
};

menu_t menu1 = {
		.id=1,
		.nom = "Tests Capteurs",
		.nb_elem = 5,
		.elem_sel = 0,
		.prem_visible = 0,
		.entrees = {&entree5, &entree6, &entree7, &entree10, &retour, NULL}
};
menu_t menu2 = {
		.id=2,
		.nom = "Menu 2",
		.nb_elem = 3,
		.elem_sel = 0,
		.prem_visible = 0,
		.entrees = {&entree7, &entree8, NULL}
};

const menu_t * MENUS[NB_MENUS] = {&menu_princ, &menu1, &menu2};


#endif /* IHM_OLED_MENUS_H_ */
