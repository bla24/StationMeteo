/*
 * bh1750fvi.c
 *
 *  Created on: 24 nov. 2016
 *      Author: C�cile Lebrun
 */

/**
 * Ce pilote permet d'interfacer le capteur de luminosit� BH1750FVI.
 * Ce capteur permet de mesurer la luminosit� ambiante pour ensuite, par exemple, ajuster la luminosit� d'un �cran
 * de smartphone ou encore le r�tro-�clairage d'un clavier.
 *
 * Comment utiliser ce pilote :
 * 		1. L'initialiser (initialiser son bus I2C) avec la fonction BH1750FVI_init.
 * 		2. L'allumer avec la fonction BH1750FVI_powerOn.
 * 		3. Choisir son mode de mesure. Il est possible de choisir entre une mesure en continu ou une mesure en "one-shot".
 * 		   On peut �galement choisir la r�solution du capteur. Les r�solutions disponibles (en lux) sont les suivantes :
 *
 * 		   										Temps de mesure		Resolution
 * 		   			High resolution mode 2			120 ms			0.5 lx
 * 		   			High resolution mode 1			120 ms			1 lx
 * 		   			Low resolution					16 ms			4 lx
 *
 * 		   Le constructeur conseille l'utilisation du high resolution mode 1, celui-ci �tant �galement adapt� � la mesure
 * 		   de la luminosit� dans l'obsurit� (quand la luminosit� est inf�rieure � 10 lx).
 * 		   Cette �tape se fait via l'appel de la fonction BH1750FVI_measureMode en lui passant comme argument le mode souhait�
 * 		   (les diff�rents modes possibles sont list�s dans le fichier bh1750fvi.h).
 *
 * 		 4. Eteindre le capteur. Dans le cas du mode de mesures en continu, il faut l'�teindre � la main � la fin des mesures
 * 		 	en appelant la fonction BH1750FVI_powerDown. Dans le cas d'une mesure en one-shot, l'extinction se fait automatiquement
 * 		 	apr�s que la mesure ait �t� effectu�e.
 *
 *
 * Par d�faut, les broches utilis�es sont celles de l'I2C1 : PB8 pour SCL et PB9 pour SDA.
 * Le basculement sur l'I2C2 (PB10 pour SCL et PB11 pour SDA) peut se faire en modifiant la fonction BH1750FI_init().
 * Il est possible de brancher 2 capteurs BH1750FVI sur le m�me I2C, pour ce faire l'un doit avoir sa broche ADDR reli�e
 * � la masse (son adresse sera alors 0x23), l'autre ayant sa broche ADDR aliment�e par une tension de 3,3V (son adresse
 * sera alors 0x5C).
 * Le capteur est aliment� sur sa broche Vcc en 3,3V.
 */

#include "BH1750.h"
#include "I2C_1.h"

#define BH1750FVI_ON		0x00
#define BH1750FVI_OFF		0x01
#define BH1750FVI_RESET		0x07

//Adresses possible des capteurs
#define BH1750FVI_ADDR_L	0x23 //Si ADDR est reli�e � la masse.
#define BH1750FVI_ADDR_H	0x5C //Si ADDR est reli�e � 3,3V.

//Si la pin ADDR n'est pas reli�e � la masse mais � 3,3V, changer cette macro en lui donnant la valeur BH1750FVI_ADDR_H
#define BH1750FVI_ADDR BH1750FVI_ADDR_L

static uint16_t BH1750FVI_read();

/**
 * @brief	Fonction d'initialisation du bus I2C du capteur.
 */
void BH1750FVI_init()
{
	init_I2C();
}

/**
 * @brief	Fonction d'allumage du capteur.
 */
void BH1750FVI_powerOn()
{
	i2c_write_byte(BH1750FVI_ADDR<<1, BH1750FVI_ON);
}

/**
 * @brief	Fonction d'extinction du capteur.
 */
void BH1750FVI_powerDown()
{
	i2c_write_byte(BH1750FVI_ADDR<<1, BH1750FVI_OFF);
}

/**
 * @brief	Fonction de reset du capteur.
 */
void BH1750FVI_reset()
{
	i2c_write_byte(BH1750FVI_ADDR<<1, BH1750FVI_RESET);
}

/**
 * @brief	Fonction permettant de lancer les/la mesure en choisissant un mode de mesure.
 * @param	mode: Mode de mesure souhait�. Le mode conseill� par le constructeur est le mode BH1750FVI_CON_H1
 * 			(ou BH1750FVI_OT_H1 pour une unique mesure), ce mode permettant d'avoir une sensibilit�	suffisante pour
 * 			mesurer la luminosit� dans l'obscurit�. Pour conna�tre les autres modes disponibles, voir le fichier bh1750fvi.h.
 */
void BH1750FVI_measureMode(uint8_t mode)
{
	i2c_write_byte(BH1750FVI_ADDR<<1, mode);
}


/**
 * @brief	Fonction permettant de lire la luminosit� mesur�e par le capteur.
 * @return	Cette fonction retourne la valeur de la luminosit� en lux.
 */
uint16_t BH1750FVI_readLuminosity()
{
	uint16_t luminositeNonConvertie = 0;
	uint32_t luminosite = 0;
	luminositeNonConvertie = BH1750FVI_read();
	luminosite = (((uint32_t)(luminositeNonConvertie))*53)/64; //La datasheet du capteur indique qu'il faut diviser par 1.2
	return (uint16_t)luminosite;
}

/**
 * @brief	Fonction permettant de lire un registre du capteur, typiquement les registres contenant les
 * 			mesures effectu�es par la capteur.
 * @return 	La valeur du registre (deux octets).
 */
static uint16_t BH1750FVI_read()
{
	uint8_t ret[3];
	i2c_read_block(BH1750FVI_ADDR<<1, ret, 3);
	return ret[1] | ((uint16_t)(ret[0])) << 8;
}

