
#ifndef GAMELIB_H
#define GAMELIB_H

//=---------------------------------------------------------------
//0.    IMPORTAZIONE DELLE BIBLIOTHECHE
//=---------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


//=---------------------------------------------------------------
//1.    ENUMERAZIONE
//=---------------------------------------------------------------

//TIPO DI ZONA
typedef enum {
    BOSCO,
    SCUOLA,
    LABORATORIO,
    CAVERNA,
    STRADA,
    GIARDINO,
    SUPERMERCATO,
    CENTRALE_ELLETRICA,
    DEPOSITO_ABBANDONATO,
    STAZIONE_POLIZIA
}Tipo_zona;


//TIPO DI NEMICO
typedef enum {
    NESSUN_NEMICO,
    BILLI,
    DEMOCANE,
    DEMOTORZONE
}Tipo_nemico;

//TIPO DI OGGETTO 
typedef enum {
    NESSUN_OGGETTO,
    BICICLETTA,
    MAGLIETA_FUOCOINFERNO,
    BUSSOLA,
    SCHITARRATA_METALICA
}Tipo_oggetto;


//SCELTA DEL MENU NEL MAIN 
typedef enum {
    IMPOSTA,
    GIOCA,
    TERMINA,
    CREDITI
}SceltaFunzioneNelMenu;

//=------------------------------------------------------
//.    STRUTTURA AGGIUNTIVA DEL NEMICO
//-------------------------------------------------------
typedef struct{
    Tipo_nemico tipo_nemico;
    int attaco_pischico;
    int difesa_pischica;
    unsigned int p_vita;
}Nemico;

//=-----------------------------------------------
//2.    DICHIARAZIONE DI FORWARD DICHIARAZIONE
//=-----------------------------------------------
typedef struct Zona_mondoreale Zona_mondoreale ;
typedef struct Zona_soprasotto Zona_soprasotto ;

//=-----------------------------------------------
//3.    DICHIARAZIONE DI STRUTTURE PER LE ZONE
//=-----------------------------------------------

//struttura per la zona del mondo reale 
 struct Zona_mondoreale{
    Tipo_zona tipo_zona ;
    Nemico* nemico; // sostituito con una struttura Nemico per gestire i nemici
    Tipo_oggetto oggetto ;

    Zona_mondoreale* avanti;
    Zona_mondoreale* indietro;

    struct Zona_soprasotto* link_soprasotto;
};

//Struttura della zona del mondo soprasotto
struct Zona_soprasotto{
    Tipo_zona tipo_zona;
    Nemico* nemico; // sostituito con una struttura Nemico per gestire i nemici

    Zona_soprasotto* avanti;
    Zona_soprasotto* indietro;

    Zona_mondoreale* link_mondoreale;
};

//=------------------------------------------------------
//4.    CREAZIONE DEL GIOCATORE
//=------------------------------------------------------

typedef struct {
    char nome[50];
    int mondo; //puo contenere sia 0 per il mondo reale sia 1 per il soprasotto

    int attaco_pischico;
    int difesa_pischica;
    int fortuna;
    unsigned int p_vita; // campo aggiuntivo per gestire i combatimenti

    Tipo_oggetto zaino[3];

    Zona_mondoreale* pos_mondoreale;
    Zona_soprasotto* pos_soprasotto;
}Giocatore;



//=------------------------------------------------------
//5.    FUNZIONE PUBLICHE
//=------------------------------------------------------

//imposta_gioco(), gioca(),termina_gioco(), crediti()
void imposta_gioco();
void gioca();
void termina_gioco();
void crediti();



#endif