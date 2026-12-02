/*
 * communication_pc.c
 *
 *  Created on: Apr 23, 2021
 *      Author: nicol
 */

#include "communication_pc.h"
#include "peripheriques.h"
#include "uart.h"
#include <stdio.h>

#define TAILLE_BUFFER	255			// Taille du buffer de lecture. (MAX : 255)

static bool_e lecture_com_serie(char* buffer);

/**
 * @brief Cette procedure initialise la liaison UART et redirige le printf vers cette liaison.
 */
void init_communication_pc(void){

	UART_init(UART_PC, BAUDRATE_UART_PC);

}

/**
 * @brief Cette procedure procede à la lecture du port serie et traitement defini par l'utilisateur
 * 		  avec l'adresse de la fonction de traitement en parametre.
 * @pre   La liaison UART doit etre initialis�e.
 */
void process_communication_pc(fonction_process_commandes fonction_traitement, void* parametre){
	static char buffer[TAILLE_BUFFER];
	if(lecture_com_serie(buffer)){
		fonction_traitement(buffer, parametre);
	}
}

/**
 * @brief  R�cup�re les octets re�us sur l�UART , et les rassemble dans un buffer et renvoie true si il se finit par \n.
 * @pre    La liaison UART doit etre initialis�e.
 * @pre    cette fonction doit �tre appel�e r�guli�rement dans la t�che de fond
 * @pre    les trames re�ues doivent se terminer par un '\n' et ne pas d�passer BUFFER_SIZE
 * @post   la taille du buffer est limit�e. Si de trop nombreux caract�res sont re�us, ils s'�crasent � la fin.
 * @post   le traitement des trames re�ues est sous-trait�
 * @param  buffer : Tableau de caract�res qui stocke les octets re�us.
 * @retval Cette fonction renvoie un boolean, true si la chaine se finit par \n, false sinon.
 **/
static bool_e lecture_com_serie(char* buffer){
	static uint8_t index = 0;
	uint8_t caractere;
	bool_e message_recu = FALSE;
	while (UART_data_ready(UART_PC)){
		caractere = UART_getc(UART_PC);
		buffer[index] = caractere;
		if (caractere == '\n'){
			buffer[index] = '\0';
			index = 0;
			message_recu = TRUE;
		}
		else if (index < (TAILLE_BUFFER - 1)){
			index++;
		}
	}
	return message_recu;
}

/**
 * @brief  Cette fonction verifie que le buffer (chaine de caracteres) possède le mot souhaité
 * 		   avec l'index "index" mise aussi en parametre.
 * @retval Retourne un boolean VRAIE si le mot est present à l'index dans le buffer, sinon FAUX.
 */
bool_e contient(char* buffer, char* mot, uint8_t* index){
	uint8_t index_start = *index;
	bool_e is_containt = TRUE;
	while(mot[*index - index_start] != '\0'){
		if(mot[*index - index_start] != buffer[*index]){
			*index = index_start;
			is_containt = FALSE;
			break;
		}
		(*index)++;
	}
	return is_containt;
}

/**
 * @brief  Cette fonction retourne le floatant commançant à l'index.
 * @retval Retourne un entier ou 0 si les caracteres à l'index ne forment pas un floatant..
 */
uint16_t get_nombre(char* buffer, uint8_t* index){
	uint16_t nombre = 0;
	uint8_t deplacement = 0;
	deplacement = sscanf(buffer + *index, "%d", (int*)&nombre);
	*index += deplacement;
	return nombre;
}


