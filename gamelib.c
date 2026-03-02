#include "gamelib.h"
#include <stdbool.h>

//=------------------------------------------------
//  DICHIARAZIONE FUNZIONE 
//=------------------------------------------------
static void genera_mappa();
static void svuota_il_buffer();
static void inserisci_zona();
static void cancela_zona();
static char* verifica_tipo_zona(int tipo_zona );
static char* verifica_tipo_nemico(int tipo_nemico);
static char* verifica_tipo_oggetto(int tipo_oggetto);
static void stampa_mappa();
static void stampa_zona();
static void chiudi_mappa();
static void menu_zona();
//static void ressetta_giocatori();
static void creazione_giocatore();



static void genera_ordine_casuale(unsigned int ordine_giocatori[]);
static void avanza(Giocatore* giocatore, unsigned int* movimento);
static void indietreggia();
static void cambia_mondo();
static void combatti(Giocatore* giocatore);
static void stampa_giocatore(Giocatore* giocatore);
static void stampa_zona_(Giocatore* giocatore);
static void raccogli_oggetto(Giocatore* giocatore);
static void utilizza_oggetto(Giocatore* giocatore);
static void ModalitaDiUsoOggetti();
static void stampa_nemico(Nemico* nemico);
static void menu_del_combatimento(Giocatore* giocatore, Nemico* nemico);
static void ressetta_mappa();
static void ressetta_giocatore();
static void verifica_nemico(Giocatore* giocatore);

static int numero_partite_giocate = 0; // Compteur de parties (Bonus)
char vincitori[3][50]; //per memorizzare i nomi dei vincitori
int count_vincitori = 0 ; // per controlare il numero di vincitori
int esiste_demotorzone = 0 ; // ancora non esiste

Giocatore* giocatore[4] = {NULL};
static unsigned int numero_giocatore;
static unsigned preso_undici_virgola = 0; //per controllare se l'opzione undiciVirgolaCinque e' stata gia scelta
int scelta_undici_virgola ;
unsigned int turno = 1;
unsigned short fine = 0;//per verificare se il gioco è finito
//unsigned char* vincitori_partite[3]={NULL};
//=------------------------------------------------
//  RIFERIMENTO ALLE PRIME ZONE 
//=------------------------------------------------
static Zona_mondoreale* prima_zona_mondoreale = NULL;
static Zona_soprasotto* prima_zona_soprasotto = NULL;
Zona_mondoreale* ultima_zona_mondoreale = NULL;
Zona_soprasotto* ultima_zona_soprasotto = NULL;

static unsigned int impostato = 0; //per la mappa
static unsigned imposta_giocatori =0; // per l'impostazione degi giocatori
int numero_zona = 0 ;


bool is_string_vuota(const char *str) {
    while (*str) {
        if (*str != ' ' && *str != '\n' && *str != '\t' && *str != '\r') {
            return false; // Il y a au moins un caractère non espace
        }
        str++;
    }
    return true; // La chaîne est composée uniquement d'espaces
}



//=------------------------------------------------------------------
//              FUNZIONE DI IMPOSTAZIONE
//=------------------------------------------------------------------
void imposta_gioco(){
    if (impostato == 1 && numero_giocatore > 0){       
        
        int scelta_reset;      
        printf("\n==================================================================================\n");
        printf(" ATTENZIONE: Una partita e' in corso di impostazione , in corso o gia impostata.\n");
        printf("====================================================================================\n");
        printf("Cosa vuoi fare?\n");
        printf("[1]=> Cancellare TUTTO (Nuova Partita: Mappa + Giocatori)\n");
        printf("[2]=> Cambiare solo i GIOCATORI (Mantiene la Mappa)\n");
        printf("[3]=> Cambiare solo la MAPPA (Mantiene i Giocatori)\n");
        printf("[4]=> Annulla (Torna al menu)\n");
        printf(">>>> : ");
        scanf("%d", &scelta_reset);
        svuota_il_buffer();
        
        switch(scelta_reset){
            case 1:
                // RESET TOTAL
                ressetta_mappa();       // On vide la carte
                ressetta_giocatore(); // On vide les joueurs
                impostato = 0;        // On dit que le jeu n'est plus prêt
                break; // On sort du switch et on continue la création...

            case 2:
                // RESET JOUEURS SEULEMENT
                ressetta_giocatore();
                // On ne touche pas à svuota_mappa() ni à impostato
                break; // On sort et on va recréer les joueurs...

            case 3:
                 // RESET CARTE SEULEMENT
                 ressetta_mappa(); 
                 impostato = 0; // La map n'est plus prête
                 break;

            case 4:
                return; // On quitte la fonction

            default:
                printf("Scelta non valida.\n");
                return;
        }
    }    
    int scelta_impostazione;      

        if(imposta_giocatori == 1){    
                do
                {
                    printf("Giocatore/i gia impostato/i, vuoi reimpostarlo ?\n");
                    printf("1- Si\n");
                    printf("2-No \n");
                    printf("Entra scelta >>>> : ");
                    scanf("%d",&scelta_impostazione);
                    svuota_il_buffer();
                    if (scelta_impostazione == 1)
                    {
                        //si resseta i giocatori
                        ressetta_giocatore();
                    }else if(scelta_impostazione == 2){
                        return;
                    }else{
                        printf("Input non valido\n");
                    }
                    
                } while (scelta_impostazione < 1 || scelta_impostazione > 2 );
        }
        creazione_giocatore();
        menu_zona();
        
        //OPZIONE DELLA MAPPA 
        
}

static void creazione_giocatore(){
    do
    {
        
        printf("\nINSERISCE IL NUMERO DI GIOCATORE, DEVE ESSERE COMPRESO TRA 1 - 4\n");
        printf("Entra scelta >>>> : ");
        scanf("%d", &numero_giocatore);
        svuota_il_buffer();
        
    
        if (numero_giocatore < 1 || numero_giocatore > 4)
        {
            printf("Input non accettato, RIPROVA !\n");
        }
    
    } while (numero_giocatore < 1 || numero_giocatore > 4);

    for (int i = 0; i < numero_giocatore; i++)
    {
        giocatore[i] =(Giocatore*) malloc(sizeof(Giocatore)) ;
        if (giocatore[i] == NULL)
        {
            printf("Errore di allocazione \n");
            return ;
        }
        
        do
        {
            printf("\nEntra il nome del giocatore %d: ", i+1);
            fgets(giocatore[i]->nome, 15,stdin);
            giocatore[i]->nome[strcspn(giocatore[i]->nome, "\n")] = 0; // per eliminare il carattere di fine riga
            if(is_string_vuota(giocatore[i]->nome)){
                printf("Nome non valido \n");
            }
        } while (is_string_vuota(giocatore[i]->nome));// ici on gére l'entree utilisateur avec la fonction fgets
        
        int lancio_dado;
        int dado_difesa;
        int dado_fortuna;
        lancio_dado = rand()%20; // per stabilire i valori 
        dado_difesa = rand()%20;
        dado_fortuna = rand()%20;
        giocatore[i]->attaco_pischico = lancio_dado;
        giocatore[i]->difesa_pischica = dado_difesa;
        giocatore[i]->fortuna = dado_fortuna;
        printf("\nA questo punto hai : ");
        printf("\nPer l'attaco : %d punti\n",lancio_dado );
        printf("Per la difesa : %d punti\n",dado_difesa );
        printf("Per la fortuna : %d punti\n",dado_fortuna );
        giocatore[i]->mondo = 0;
        for(int k = 0; k<3 ;k++ ){
            giocatore[i]->zaino[k] = NESSUN_OGGETTO ;
        }

        int scelta_punti;
        do
        {
            printf("\n=========================================================================================\n");
            printf("\t\t\t\t\t\tPREMI\n");
            printf("=========================================================================================\n");
            printf("\n [ 1 ]=> Se Vuoi aumentare L'ATTACO di 3 e ridurre LA DIFESA di 3 \n");
            printf("\n [ 2 ]=> Se invece vuoi aumentare LA DIFESA di 3 e ridurre L'ATTACO di 3 \n" );
            printf("\n [ 3 ]=> Se preferisci lasciare cosi\n");
            printf("\n []=> Entra la tua scelta >>>> : ");
            scanf("%d", &scelta_punti);
            svuota_il_buffer();
            switch (scelta_punti)
            {
                case 1:
                    if(giocatore[i]->difesa_pischica <= 2){
                        printf("--- [ purtroppo l'operazione non e' andata bene i tuoi punti non ti permettono di terminare quest'operazione ] ---\n");
                        break;
                    }
                    giocatore[i]->attaco_pischico += 3;
                    giocatore[i]->difesa_pischica -= 3; 
                    printf("\nHai aumentato l'attaco di +3 riducendo la difesa di 3 \n");
                    break;
                case 2:
                    if(giocatore[i]->attaco_pischico <= 2){
                        printf(" --- [ purtroppo l'operazione non e' andata bene, i tuoi punti non ti permettono di terminare quest'operazione ] ---\n");
                        break;
                    }
                    giocatore[i]->difesa_pischica += 3;
                    giocatore[i]->attaco_pischico -= 3;
                    printf("\nHai aumentato la difesa di +3 riducendo l'attaco di 3 \n");
                    break;
                case 3:
                    printf("Scelta valida, tutto rimane cosi\n");
                    break;
                default:
                    printf("Scelta non valida, devi entrare un numero tra 1 ~ 3 \n");
                    break;
            }
        } while (scelta_punti < 1 || scelta_punti >3 );

        printf("\n=========================================================================================\n");
        printf("\nEsiste anche la possibilita di diventare --UndiciVirgolaCinque-- \n");
        printf("\t*ti permette di diventare piu forte aumentando di ancora di 4 L'ATTACO e LA DIFESA \n");
        printf("\t*pero sacrificando 7 punti di FORTUNA\n");
        printf("\t\t\t PREMI\n");
        printf("=========================================================================================\n");     
        do
        {
            printf("[1]=> se sei interessato\n");
            printf("[2]=> se no\n");
            printf("[]=> entra la tua scelta >>>: ");
            scanf("%d",&scelta_undici_virgola);
            svuota_il_buffer();
           
            if (scelta_undici_virgola == 1)
            {
                if (preso_undici_virgola == 0)
                {
                    if (giocatore[i]->fortuna <=6)
                    {
                        printf(" --- [ purtroppo l'operazione non e' andata bene, i tuoi punti non ti permettono di terminare quest'operazione ] ---\n");
                        break;
                    }
                    
                    giocatore[i]->attaco_pischico +=4;
                    giocatore[i]->difesa_pischica +=4;
                    giocatore[i]->fortuna -=7;
                    printf("\nBravo, hai guadagnato +4 sulla difesa e l'attaco\n");
                    printf("Adesso il tuo nome cambia\n");
                    printf("Sei diventato -- UndiciVirgolaCinque--\n");
                    printf("Pero, hai perso 7 sulla fortuna\n"); 
                    strcpy(giocatore[i]->nome,"UndiciVirgolaCinque\n");
                    preso_undici_virgola = 1;   
                }else{
                    printf("l'opzione e' stata gia scelta gia e non e' piu disponibile\n");
                    break;
                }
                
            }else if(scelta_undici_virgola == 2){
                printf("Okey ,forse e' piu sicuro o piu sagio per te, Communque la tua scelta e' valida , si cambia niente\n");
            }else{
                printf("scelta non valida, Stai scherzzando?! , RIPROVI\n");
            }
            
        } while (scelta_undici_virgola < 1 || scelta_undici_virgola > 2);
    }
    imposta_giocatori = 1;
    printf("\nimpostazione di giocatore/i finito con succeso\n");
}


static void ressetta_giocatore(){
    for (int i = 0; i < 4; i++)
    {
        if (giocatore[i] !=NULL)
        {
            free(giocatore[i]); 
            giocatore[i] = NULL; // per evitare i puntatori invalida   
        }
        numero_giocatore = 0 ;
        preso_undici_virgola = 0 ;
        imposta_giocatori = 0;
        printf("giocatore/i settato/i con successo\n");
        

    }
    
}


//=------------------------------------------------
//      FUNZIONE GENERA MAPPA                     |
//=------------------------------------------------
static void genera_mappa(){
    
   // si controla se prima genera mappa era stata chiamata
   int scelta_genera_mappa =0;
   if(numero_zona >= 15 ){
        printf("Sembra che la funzione genera mappa fosse gia chiamata una volta\n");
        printf("se vuoi cancelllare le quindici zone per crearne altre, PREMI [1] SE NO, PREMI [2]");
        scanf("%d", &scelta_genera_mappa);
        svuota_il_buffer();

        
        if(scelta_genera_mappa == 1){
            ressetta_mappa(); 
        }else{
            printf("OKEY QUINDI TUTTO RIMANE COSI\n");
            return;
        }
   }
    

    for(int i =0 ; i < 15 ; i++){
        //creiamo due zone nuove per ogni dimensioni
        Zona_mondoreale* nuovaZona_mondoreale = (Zona_mondoreale*)calloc(1,sizeof(Zona_mondoreale));
        if(nuovaZona_mondoreale == NULL){
            printf("Error alocando memoria");
            return;
        }
        Zona_soprasotto* nuovaZona_soprasotto = (Zona_soprasotto*)calloc(1,sizeof(Zona_soprasotto));
        if(nuovaZona_soprasotto == NULL){
            printf("Error alocando memoria");
            return;
        }

        //gestione dei link tra le due dimensioni
        nuovaZona_mondoreale->link_soprasotto = nuovaZona_soprasotto;
        nuovaZona_soprasotto->link_mondoreale = nuovaZona_mondoreale;

        int tipo_zo = rand()%10; 
        nuovaZona_mondoreale->tipo_zona = tipo_zo ;
        nuovaZona_soprasotto->tipo_zona = tipo_zo ;

        
        int proba_nemico_del_soprasotto = rand()%100;

        if(proba_nemico_del_soprasotto < 60){
            nuovaZona_soprasotto->nemico = (Nemico*) malloc(sizeof(Nemico));
            nuovaZona_soprasotto->nemico->tipo_nemico =NESSUN_NEMICO;
        }else{
            nuovaZona_soprasotto->nemico = (Nemico*) malloc(sizeof(Nemico));
            if(esiste_demotorzone == 1){

                nuovaZona_soprasotto->nemico->tipo_nemico = DEMOCANE;
                nuovaZona_soprasotto->nemico->p_vita = 3;
                nuovaZona_soprasotto->nemico->attaco_pischico = 12;
                nuovaZona_soprasotto->nemico->difesa_pischica = 11;
                
            }else{
                if (proba_nemico_del_soprasotto < 80){
                    nuovaZona_soprasotto->nemico->tipo_nemico = DEMOCANE;
                    nuovaZona_soprasotto->nemico->p_vita = 3;
                    nuovaZona_soprasotto->nemico->attaco_pischico = 15;
                    nuovaZona_soprasotto->nemico->difesa_pischica = 12;
                }else{
                    nuovaZona_soprasotto->nemico->tipo_nemico = DEMOTORZONE;
                    nuovaZona_soprasotto->nemico->p_vita = 5;
                    nuovaZona_soprasotto->nemico->attaco_pischico = 18;
                    nuovaZona_soprasotto->nemico->difesa_pischica = 18;
                    esiste_demotorzone = 1;// BOSS TROVATO 
                }
            }
               
        }

        int proba_nemico = rand() % 100 ;
        if (proba_nemico < 60 ) {
           nuovaZona_mondoreale->nemico = (Nemico*) malloc(sizeof(Nemico));
           nuovaZona_mondoreale->nemico->tipo_nemico = NESSUN_NEMICO;
           // nuovaZona_soprasotto->nemico = NESSUN_NEMICO;
        }else {
            nuovaZona_mondoreale->nemico =(Nemico*) malloc(sizeof(Nemico));
            if(proba_nemico < 90){
                nuovaZona_mondoreale->nemico->tipo_nemico = BILLI;
                nuovaZona_mondoreale->nemico->p_vita = 2;
                nuovaZona_mondoreale->nemico->attaco_pischico = 8;
                nuovaZona_mondoreale->nemico->difesa_pischica = 7;

            }else {
                nuovaZona_mondoreale->nemico->tipo_nemico = DEMOCANE;
                nuovaZona_mondoreale->nemico->p_vita = 3;
                nuovaZona_mondoreale->nemico->attaco_pischico = 12;
                nuovaZona_mondoreale->nemico->difesa_pischica = 11;
                //nuovaZona_soprasotto->nemico = DEMOCANE;
            }
        }

        int proba_oggetto = rand() % 5 ;
        nuovaZona_mondoreale->oggetto = proba_oggetto;

        if (i == 0 ) {// if i = 0 siamo nella prima zona

            prima_zona_mondoreale = nuovaZona_mondoreale ;
            prima_zona_soprasotto = nuovaZona_soprasotto ;

            //provo qui ad affetare l'ultima zona alla prima zona
            ultima_zona_mondoreale = nuovaZona_mondoreale ;
            ultima_zona_soprasotto = nuovaZona_soprasotto ;

        }else {
            //leghiamo la nuova zona alla zona precedente
            nuovaZona_mondoreale->indietro = ultima_zona_mondoreale;
            nuovaZona_soprasotto->indietro = ultima_zona_soprasotto;

            ultima_zona_mondoreale->avanti = nuovaZona_mondoreale ;
            ultima_zona_soprasotto->avanti = nuovaZona_soprasotto ;

            //l'lutima zona diventa la nuova zona 
            ultima_zona_mondoreale = nuovaZona_mondoreale ;
            ultima_zona_soprasotto = nuovaZona_soprasotto ;
            
        } 
      numero_zona++;  
    }
  
    if(esiste_demotorzone == 0){
        int presenza_boss = rand()%15;

        Zona_soprasotto* zona_corrente_sopra= prima_zona_soprasotto;
        for(int i = 0 ; i < numero_zona ; i++){
            if(i == presenza_boss){
                if(zona_corrente_sopra->nemico->tipo_nemico != NESSUN_NEMICO){
                    free(zona_corrente_sopra->nemico);
                }
                zona_corrente_sopra->nemico =(Nemico*) malloc(sizeof(Nemico));
                zona_corrente_sopra->nemico->p_vita = 4;
                zona_corrente_sopra->nemico->attaco_pischico = 18;
                zona_corrente_sopra->nemico->difesa_pischica = 18;
                esiste_demotorzone = 1 ;    
                 
            }else{
                zona_corrente_sopra = zona_corrente_sopra->avanti ;
            }
        }

        
    }

    ultima_zona_mondoreale->avanti = prima_zona_mondoreale;
    ultima_zona_soprasotto->avanti = prima_zona_soprasotto;
    prima_zona_mondoreale->indietro = ultima_zona_mondoreale;
    prima_zona_soprasotto->indietro = ultima_zona_soprasotto;
    printf("\nLA/LE ZONA/E SONO/E' STATE/A GENERATAE/A CON SUCCESSO\n");
}


static void svuota_il_buffer(){
    int c ;
    while ( (c = getchar()) != '\n' && c != EOF ); 
}


static void inserisci_zona(){
    int scelta_pos_zona;
    printf("\nIn quale posizione vuoi inserire la zona [1 - 15 ] ?\n");
    printf(">>>> : ");
    scanf("%d", &scelta_pos_zona);
    svuota_il_buffer();
    scelta_pos_zona--;
    if(scelta_pos_zona > numero_zona){ // SI VERIFICA SE LA POSIZIONE RICERCATA ESISTE - SE NON ESISTE SI RITORNA UN MESSAGGIO DI ERRORE
        printf("la posizione ricercata non e' disponibile, non si puo aggiungere la zona qui\n");
        return;
    }

    Zona_mondoreale* nuova_zona_mondo_reale =(Zona_mondoreale*) malloc(sizeof(Zona_mondoreale));
    if(nuova_zona_mondo_reale == NULL){
        printf("Errore d iallocazione \n");
        return ;
    }

    Zona_soprasotto* nuova_zona_sopra_sotto = (Zona_soprasotto*)malloc(sizeof(Zona_soprasotto));
    if(nuova_zona_sopra_sotto == NULL){
        printf("Erroe di allocazione \n");
        return ;
    }

    nuova_zona_mondo_reale->link_soprasotto = nuova_zona_sopra_sotto ;
    nuova_zona_sopra_sotto->link_mondoreale = nuova_zona_mondo_reale ;

    int tipo_zo = rand()%10; 
    nuova_zona_mondo_reale->tipo_zona = tipo_zo ;
    nuova_zona_sopra_sotto->tipo_zona = tipo_zo ;
    
    int scelta_tipo_nemico_mondo_reale;

    do
    {
        printf("\n=======================================================\n");
        printf("\nSCELTA CAMPI MONDO REALE\n");
        printf("\n=======================================================\n");
        printf("IL TIPO DI NEMICO DEL MONDO REALE\n");
        printf("[0]=> NESSUN_NEMICO \n");
        printf("[1]=> BILLI \n");
        printf("[2]=> DEMOCANE\n");
        printf("entra la tua scelta : ");
        scanf("%d", &scelta_tipo_nemico_mondo_reale);
        svuota_il_buffer();

        switch(scelta_tipo_nemico_mondo_reale){
            case 0 :
                nuova_zona_mondo_reale->nemico =(Nemico*) malloc(sizeof(Nemico));
                //nuova_zona_mondo_reale->nemico =NULL;
                nuova_zona_mondo_reale->nemico->tipo_nemico = NESSUN_NEMICO;
                printf("scelta effetuata con successo \n");
                break;
            case 1 :
                nuova_zona_mondo_reale->nemico =(Nemico*) malloc(sizeof(Nemico));
                nuova_zona_mondo_reale->nemico->tipo_nemico = BILLI;
                nuova_zona_mondo_reale->nemico->p_vita = 2;
                nuova_zona_mondo_reale->nemico->attaco_pischico = 8;
                nuova_zona_mondo_reale->nemico->difesa_pischica = 7;

                printf("scelta effetuata con successo \n");
                break;
            case 2 :
                nuova_zona_mondo_reale->nemico =(Nemico*) malloc(sizeof(Nemico));
                nuova_zona_mondo_reale->nemico->tipo_nemico = DEMOCANE;
                nuova_zona_mondo_reale->nemico->p_vita = 3;
                nuova_zona_mondo_reale->nemico->attaco_pischico = 12;
                nuova_zona_mondo_reale->nemico->difesa_pischica = 11;
                printf("scelta effetuata con successo \n");
                break;
            default :
                printf("Input invalide \n");
        }     
    } while ( scelta_tipo_nemico_mondo_reale < 0 || scelta_tipo_nemico_mondo_reale >2);

    int scelta_tipo_nemico_mondo_sopra;
   do
   {
        
        
        printf("\n=======================================================\n");
        printf("\nSCELTA CAMPI MONDO SOTTO\n");
        printf("\n=======================================================\n");
        printf("1- NESSUN_NEMICO \n");
        printf("2- DEMOCANE \n");
        
        if(esiste_demotorzone == 0){
            printf("3-DEMOTORZONE [SCELTA ACCETTATA SOLO UNA VOLTA]\n");
        }
        printf("\n=============================================================\n");
        printf("Purtroppo l'opzione BILLI NON E ACCETTATO NEL SOPRASOTTO      ||\n");
        printf("===============================================================\n");
        printf("Entra la tua scelta \n");
        printf(">>> : ");
        scanf("%d", &scelta_tipo_nemico_mondo_sopra);
        svuota_il_buffer();
        printf(" <<<");

        switch(scelta_tipo_nemico_mondo_sopra){
            case 1 :
                nuova_zona_sopra_sotto->nemico =(Nemico*) malloc(sizeof(Nemico));
                nuova_zona_sopra_sotto->nemico->tipo_nemico = NESSUN_NEMICO;
                printf("scelta effetuata con successo \n");
                break;

            case 2 :
                nuova_zona_sopra_sotto->nemico =(Nemico*) malloc(sizeof(Nemico));
                nuova_zona_sopra_sotto->nemico->tipo_nemico = DEMOCANE;
                nuova_zona_sopra_sotto->nemico->p_vita = 3;
                nuova_zona_sopra_sotto->nemico->attaco_pischico = 12;
                nuova_zona_sopra_sotto->nemico->difesa_pischica = 11;
                printf("scelta effetuata con successo \n");
                break;
            case 3 :
                if(esiste_demotorzone ==1 ){
                    printf("--[NON SI PUO AVERE DUE DEMOTORZONE NEL GIOCO\n");
                    break;
                }else{
                    nuova_zona_sopra_sotto->nemico =(Nemico*) malloc(sizeof(Nemico));
                    nuova_zona_sopra_sotto->nemico->tipo_nemico = DEMOTORZONE;
                    nuova_zona_sopra_sotto->nemico->p_vita = 5;
                    nuova_zona_sopra_sotto->nemico->attaco_pischico = 18;
                    nuova_zona_sopra_sotto->nemico->difesa_pischica = 18;
                    printf("scelta effetuata con successo \n");
                    esiste_demotorzone = 1;
                }
                break;
            default :
                printf("Input invalide \n");
        }

   } while (!(scelta_tipo_nemico_mondo_sopra >= 0 || scelta_tipo_nemico_mondo_sopra <= 3));// ho modificato la condizione di uscita perche' mi serveva il demotorzone

   int scelta_tipo_oggetto ;
    do
     {
         
        
        printf("\nADESSO SI SCELGA IL TIPO DI OGGETTO, TIPO PRESENTE SOLO NEL MONDO REALE\n");
        printf("0- NESSUN_OGGETTO\n");
        printf("1- BICICLETTA \n");
        printf("2- MAGLIETA_FUOCOINFERNO \n");
        printf("3- BUSSOLA \n");
        printf("4- SCHITARRATA_METALICA \n");
        scanf("%d",&scelta_tipo_oggetto);
        switch (scelta_tipo_oggetto)
        {
        case  0:
            nuova_zona_mondo_reale->oggetto = NESSUN_OGGETTO ;
            printf("scelta effetuata con successo \n");
            break;
        case 1 :
            nuova_zona_mondo_reale->oggetto = BICICLETTA ;
            printf("scelta effetuata con successo \n");
            break;
        case 2:
            nuova_zona_mondo_reale->oggetto = MAGLIETA_FUOCOINFERNO;
            printf("scelta effetuata con successo \n");
            break;
        case 3 :
            nuova_zona_mondo_reale->oggetto = BUSSOLA;
            printf("scelta effetuata con successo \n");
            break;
        case 4:
        nuova_zona_mondo_reale->oggetto = SCHITARRATA_METALICA;
        printf("scelta effetuata con successo \n");
            break;
        
        default:
            printf("Input invalide \n");
            break;
        }

    } while (scelta_tipo_oggetto < 0 || scelta_tipo_oggetto > 4);

      
    Zona_mondoreale* zona_attuale = prima_zona_mondoreale ;
    Zona_soprasotto* zona_attuale_sopprasotto = prima_zona_soprasotto ;

    int i = 0;

   /* while(i < scelta_pos_zona && zona_attuale->avanti != NULL){
        zona_attuale = zona_attuale->avanti ;
        zona_attuale_sopprasotto = zona_attuale_sopprasotto->avanti ;
        i++;
        }*/

    
        //on verifie si la mappa est vide au depart
    if(prima_zona_mondoreale == NULL ){

        // si c'est vide il faut qu'on ajoute qu'en position un 
        if(scelta_pos_zona ==i){    // MODIFICATION ===== DECREMENTATION DU NUMERO DE LA ZONE PAR RAPPORT AUX INCIDE DE DEPART
                prima_zona_mondoreale = nuova_zona_mondo_reale  ;
                prima_zona_soprasotto = nuova_zona_sopra_sotto ;

                nuova_zona_mondo_reale->avanti = nuova_zona_mondo_reale; // giro su se stesso
                nuova_zona_sopra_sotto->avanti = nuova_zona_sopra_sotto ;

                nuova_zona_mondo_reale->indietro = nuova_zona_mondo_reale;
                nuova_zona_sopra_sotto->indietro = nuova_zona_sopra_sotto ;

                ultima_zona_mondoreale = nuova_zona_mondo_reale ;
                ultima_zona_soprasotto = nuova_zona_sopra_sotto ;

        }else{
            printf("NON C'E POSSIBILITA DI INSERIRE LA ZONA IN QUESTA POSIZIONE PERCHE LA LISTA E' ANCORA VUOTA\n");
            return;
        }
                
    }else{ // verifica zone successivi 
        do{
            if(i == scelta_pos_zona){ // si c'est la 1ere zona 
                if(scelta_pos_zona ==0){

                    zona_attuale->indietro = nuova_zona_mondo_reale ;
                    zona_attuale_sopprasotto->indietro = nuova_zona_sopra_sotto; 


                    nuova_zona_mondo_reale->indietro = zona_attuale;
                    nuova_zona_sopra_sotto->indietro = zona_attuale_sopprasotto;

                    nuova_zona_mondo_reale->avanti = zona_attuale ;
                    nuova_zona_sopra_sotto->avanti = zona_attuale_sopprasotto;

                    
                    break;// puisque on a le break on va sortir de la boucle 
                }else {
                    //au milieu
                    nuova_zona_mondo_reale->avanti = zona_attuale;
                    nuova_zona_sopra_sotto->avanti = zona_attuale_sopprasotto;

                    nuova_zona_mondo_reale->indietro = zona_attuale->indietro ;
                    nuova_zona_sopra_sotto->indietro = zona_attuale_sopprasotto->indietro;

                    zona_attuale->indietro->avanti = nuova_zona_mondo_reale ;
                    zona_attuale_sopprasotto->indietro->avanti = nuova_zona_sopra_sotto ;

                    zona_attuale->indietro = nuova_zona_mondo_reale ;
                    zona_attuale_sopprasotto->indietro = nuova_zona_sopra_sotto ;    
                    break;
                    // si c'est la derniere salle l'operation se passe sans probleme aussi 
                }
            }else{
                zona_attuale = zona_attuale->avanti ;
                zona_attuale_sopprasotto = zona_attuale_sopprasotto->avanti ;
                i++;
            }
        } while (zona_attuale != prima_zona_mondoreale);
    }
   
    numero_zona++;
    printf("ZONA INSERITA CON SUCCESSO \n");
}

//=------------------------------------------------------
//          FUNZIONE DI CANCELLAZIONE 
//=------------------------------------------------------

static void  cancela_zona(){
    if(prima_zona_mondoreale ==NULL && prima_zona_soprasotto == NULL){
        printf("\n--- [ ANCORA NON CI SONO ZONA, NON SI PUO CANCELLARE UNA ZONA CHE NON ESISTE, DEVI CONTROLARE L'IMPOSTAZIONE ] ---\n");
        return;
    }

    Zona_mondoreale* z_attuale_m_reale = prima_zona_mondoreale;
    Zona_soprasotto* z_attuale_m_soprasotto = prima_zona_soprasotto ;

    int scelta_zona_da_cancelare;
    printf(" Qual'e' la posizione della zona che vuoi cancellare  \n"); 
    printf("Prima posizione : 1 \n");

    // a questo punto credo che serve un numero per controlalle il numero delle zone
    scanf("%d", &scelta_zona_da_cancelare);
    svuota_il_buffer();
    scelta_zona_da_cancelare--; // si decrementa perche' si parte da l'indice 0 

    int conto = 0;
    if(scelta_zona_da_cancelare > numero_zona){
        printf("\nla posizione richiesta e introvabile, controlla che hai entrato un numero valabile rispetto al numero di zona gia creata\n");
        return;
    }

    do{
        //Zona ricercata trovata
        if(conto == scelta_zona_da_cancelare){
            if (scelta_zona_da_cancelare == 1)
            {
                //primo caso : Prima Zona
                prima_zona_mondoreale = z_attuale_m_reale->avanti;
                prima_zona_soprasotto = z_attuale_m_soprasotto->avanti;
                z_attuale_m_reale->avanti->indietro = ultima_zona_mondoreale;
                z_attuale_m_soprasotto->avanti->indietro = ultima_zona_soprasotto;
                free(z_attuale_m_reale->nemico);
                free(z_attuale_m_soprasotto->nemico);
                free(z_attuale_m_reale);
                free(z_attuale_m_soprasotto);

                numero_zona--;
                break;
                
                //secondo caso : Ultima Zona
            }else if( z_attuale_m_reale->avanti == prima_zona_mondoreale){
                z_attuale_m_reale->indietro->avanti = prima_zona_mondoreale;
                z_attuale_m_soprasotto->indietro->avanti = prima_zona_soprasotto;
                free(z_attuale_m_reale->nemico);
                free(z_attuale_m_soprasotto->nemico);
                free(z_attuale_m_reale);
                free(z_attuale_m_soprasotto);
                numero_zona--;
                break;

                //ultimo caso : Zona in mezzo
            }else{
                z_attuale_m_reale->avanti->indietro = z_attuale_m_reale->indietro ; 
                z_attuale_m_soprasotto->avanti->indietro = z_attuale_m_soprasotto->indietro;

                z_attuale_m_reale->indietro->avanti = z_attuale_m_reale->avanti;
                z_attuale_m_soprasotto->indietro->avanti = z_attuale_m_soprasotto->avanti;

                
                free(z_attuale_m_reale);
                free(z_attuale_m_soprasotto);
                numero_zona--;
                break;
            }
            
            //Zona ricercata non trovata
        }else{
            z_attuale_m_reale = z_attuale_m_reale->avanti;
            z_attuale_m_soprasotto = z_attuale_m_soprasotto->avanti;

            conto++;
        }
        

    }
    while(z_attuale_m_reale != prima_zona_mondoreale);
}

///=-----------------------------------------------------------
//  FUNZIONE PER AIUTARE A STAMPARE I CAMPI ENUM DEI TIPI
//=------------------------------------------------------------
static char* verifica_tipo_zona(int tipo_zona ){
    switch (tipo_zona)
    {
    case 0:
        return "BOSCO" ;  
        break;
    case 1:
        return "SCUOLA";
        break;
    case 2:
        return "LABORATORIO";
        break;
    case 3:
        return "CAVERNA";
        break;
    case 4:
        return "STRADA";
        break;
    case 5:
        return "GIARDINO";
        break;
    case 6:
        return "SUPERMERCATO";
        break;
    case 7:
        return "CENTRALE_ELLETRICA";
        break;
    case 8:
        return "DEPOSITO_ABBANDONATO";
        break;
    case 9:
        return "STAZIONE_POLIZIA";
        break;
    
    default:
        printf("Tipo non riconosciuto\n");
        return "";
        break;
    }
}

static char* verifica_tipo_nemico(int tipo_nemico){
    switch (tipo_nemico)
    {
    case 0:
        return "NESSUN_NEMICO";
        break;

    case 1:
        return "BILLI";
        break;

    case 2:
        return "DEMOCANE";
        break;
    case 3:
        return "DEMOTORZONE";
        break;

    default:
        printf("Tipo non riconosciuto\n");
        return "";
        break;
    }
}


static char* verifica_tipo_oggetto(int tipo_oggetto){
    switch (tipo_oggetto)
    {
    case 0:
        return "NESSUN_OGGETTO";
        break;
    
    
    case 1:
        return "BICICLETTA";
        break;
    
    case 2:
        return "MAGLIETA_FUOCOINFERNO";
        break;
    
    case 3:
        return "BUSSOLA";
        break;
    
    case 4:
        return "SCHITARRATA_METALICA";
        break;
    
    default:
        printf("Tipo non riconosciuto\n");
        return "";
        break;
    }
}

//=----------------------------------------------------------------------
//          FUNZIONE CHI STAMPA LA MAPPA SECONDO LA SCELTA DEL GIOCATORE
//=----------------------------------------------------------------------
static void stampa_mappa(){
    if(prima_zona_mondoreale ==NULL && prima_zona_soprasotto == NULL){
        printf("==========================================================================================================================\n");
        printf("\n\t--- [ ANCORA NON CI SONO ZONA,NON SI PUO STAMPARE UNA MAPPA VUOTA DEVI CONTROLARE L'IMPOSTAZIONE ] ---\n");
        printf("==========================================================================================================================\n\n");
        return;
    }
    
    int scelta_zona_stampa;
    Zona_mondoreale* zona_corrente = prima_zona_mondoreale;
    Zona_soprasotto* zona_corrente_soprasotto = prima_zona_soprasotto ;

    do{
        printf("\n\n==================================================\n\n");    
        printf("\n[=] QUALI ZONA VUOI STAMPARE \n");
        printf("==================================================\n\n");
        printf("[1]=> Zona del mondo reale \n");
        printf("[2]=> Zona del mondo soprasotto \n");
        printf("Entra la tua scelta >>> : ");
        scanf("%d",&scelta_zona_stampa);
        svuota_il_buffer();
        printf("\n============I==N==T==E==R==A====M==A==P==P==A=================================\n");
        
        
        //Zona del mondo reale
        int id_zona = 0 ;
        if (scelta_zona_stampa == 1) 
        {   
            printf("\n=================Z==O==N==A====M==O==N==D==O==R==E==A==L==E=======================\n");
            do{
                printf(" ZONA  %d\n ", id_zona);
                printf("===============================\n");
                printf("[Tipo di zona] ; %s \n",verifica_tipo_zona(zona_corrente->tipo_zona));
                printf("[Tipo di nemico] : %s \n",verifica_tipo_nemico(zona_corrente->nemico->tipo_nemico));
                printf("[Tipo di oggetto] : %s \n",verifica_tipo_oggetto(zona_corrente->oggetto));

                printf("\n[Zona avanti] : %s \n",verifica_tipo_zona(zona_corrente->avanti->tipo_zona));      
                printf("\n[Zona precedente] : %s \n",verifica_tipo_zona(zona_corrente->indietro->tipo_zona));
    
                printf("\n[link verso il mondo soprasotto] : %s \n",verifica_tipo_zona(zona_corrente->link_soprasotto->tipo_zona));

                //pour passer a la zone suivante
                zona_corrente = zona_corrente->avanti;
                id_zona++;
            }while(zona_corrente != prima_zona_mondoreale);

            //Zona del mondo soprasotto
        }else if(scelta_zona_stampa == 2){
            printf("\n=================Z==O==N==A====M==O==N==D==O===S==P==R==A==S==O==T==T==O===============\n");
            do{ 
                printf(" ZONA  %d\n ", id_zona);
                printf("[Tipo di zona ] : %s \n",verifica_tipo_zona(zona_corrente_soprasotto->tipo_zona) );
                printf("[Tipo di nemico] : %s \n",verifica_tipo_nemico(zona_corrente_soprasotto->nemico->tipo_nemico));

                printf("\n[Zona avanti] : %s \n",verifica_tipo_zona(zona_corrente_soprasotto->avanti->tipo_zona));
                printf("[Zona precedente] : %s \n",verifica_tipo_zona(zona_corrente_soprasotto->indietro->tipo_zona));
                
                printf("\nlink verso il mondo reale : %s \n", verifica_tipo_zona(zona_corrente_soprasotto->link_mondoreale->tipo_zona));

                //pour passer a la zone suivante
                zona_corrente_soprasotto = zona_corrente_soprasotto->avanti;
                id_zona++;
            }
            while (zona_corrente_soprasotto != prima_zona_soprasotto);
    
        }else{
            printf("Errore di Input devi Entrare una scelta valida \n");
        }
        
    } while (scelta_zona_stampa < 1 || scelta_zona_stampa >2);
    
}


//=-----------------------------------------------------------------------
//          FUNZIONE CHE STAMPA UNA ZONA DEL MONDO REALE IN UNA POSIZIONE
//          E LA SUA ZONA SOPRASOTTO CORRISPONDENTE
//=-----------------------------------------------------------------------
static void stampa_zona() {
    if(prima_zona_mondoreale ==NULL && prima_zona_soprasotto == NULL){
        printf("--- [ ANCORA NON CI SONO ZONA,NON SI PUO STAMPARE UNA ZONA CHE ANCORA NON ESISTE, ==RIFLETTI UN PO'== , DEVI CONTROLARE L'IMPOSTAZIONE ] ---\n");
        return;
    }
    
    Zona_mondoreale* zona_corrente = prima_zona_mondoreale ;
    int count = 0 ;
    int scelta_zona_da_stampare;
    printf("\nqual'e la posizione della zona che vuoi stampare ?\n");
    printf("posizione initiale : 1 \n");
    printf("Entra la tua scelta : ");
    scanf("%d",&scelta_zona_da_stampare);
    svuota_il_buffer();
    scelta_zona_da_stampare --;
    if(scelta_zona_da_stampare > numero_zona){
        printf("la posizione richiesta non e disponibile\n");
        return;
    }

    do {
        //SE la zona da stampare e' ritrovato
        if(scelta_zona_da_stampare == count){
            
            printf("=====================================================================\n");
            printf("\t\t MONDO REALE \n");
            printf("=====================================================================\n");
            printf("\t\t\n [ ZONA : %s] \n", verifica_tipo_zona(zona_corrente->tipo_zona));

            printf("[]= Nemico : %s \n",verifica_tipo_nemico(zona_corrente->nemico->tipo_nemico) );
            printf("[]= Oggetto : %s \n",verifica_tipo_oggetto(zona_corrente->oggetto));
            printf("[]= Avanti : %s \n", verifica_tipo_zona(zona_corrente->avanti->tipo_zona));
            printf("[]= Indietro : %s\n",verifica_tipo_zona(zona_corrente->indietro->tipo_zona));
        
            printf("[]= Sotto : %s \n", verifica_tipo_zona(zona_corrente->link_soprasotto->tipo_zona));

            printf("=====================================================================\n");
            printf("\t\t MONDO SOPRASOTTO \n");
            printf("=====================================================================\n");
            printf("[ ZONA : %s ] \n", verifica_tipo_zona(zona_corrente->link_soprasotto->tipo_zona));
            printf("[]= Nemico : %s \n",verifica_tipo_nemico(zona_corrente->link_soprasotto->nemico->tipo_nemico));
            printf("[]= Avanti : %s\n", verifica_tipo_zona(zona_corrente->link_soprasotto->avanti->tipo_zona));
            printf("[]=> Tipo zona indietro (soprasotto) : %s \n", verifica_tipo_zona(zona_corrente->link_soprasotto->indietro->tipo_zona));

            printf("[]=> Link verso il mondo reale : %s \n", verifica_tipo_zona(zona_corrente->link_soprasotto->link_mondoreale->tipo_zona));

            break;

            //Se la zona da stampare non e ritrovato
        }else{
            zona_corrente = zona_corrente->avanti ; //si passa alla zona successiva 
            count ++;
        }
    }while (zona_corrente != prima_zona_mondoreale);
}


//=-----------------------------------------------------------------------
//      FUNZIONE PER CHIUDERE LA MAPPA , VERIFICANDO CHE L'IMPOSTAZIONE 
//                      E TERMINATA CORRETAMENTE
//=-----------------------------------------------------------------------
static int presenza_Demotorzone(){
    Zona_soprasotto* zona_corente_sopra = prima_zona_soprasotto; 
    int count = 0 ;
    do{
        if(zona_corente_sopra->nemico->tipo_nemico == DEMOTORZONE){
            count ++;
        }
        zona_corente_sopra = zona_corente_sopra->avanti;
    }while (zona_corente_sopra != prima_zona_soprasotto);

    return count ;
} 

static void chiudi_mappa(){
    if(numero_zona >= 15 && presenza_Demotorzone() == 1){
        printf("Si puo chiudere la mappa senza problema \n");
        impostato =1 ;
        return ;
    }else{
        printf("Non si puo chiudere la mappa il numero di zona deve essere almeno uguale 15 controlla sia il numero di zona sia il numero di demotorzone\n");
        return menu_zona();
    }

}

//=--------------------------------------------------------------
//      MENU DI GEZIONE DELLA MAPPA
//=--------------------------------------------------------------
static void menu_zona(){
    int scelta_menu_mappa = 0;
    
    do
    {
        printf("\nEcco le funzione per la gezione della mappa\n");
        printf("[1]=> genera mappa\n");
        printf("[2]=> inserisci zona\n");
        printf("[3]=> cancella zona\n");
        printf("[4]=> stampa mappa\n");
        printf("[5]=> stampa zona\n");
        printf("[6]=> chiudi mappa\n");
        printf("entra scelta >>> : ");
        scanf("%d", &scelta_menu_mappa);
        svuota_il_buffer();
       

       switch (scelta_menu_mappa)
       {
            case  1:
                genera_mappa();
                break;
            case 2:
                inserisci_zona();
                break;
            case 3:
                cancela_zona();
                break;
            case 4:
                stampa_mappa();
                break;
            case 5:
                stampa_zona();
                break;
            case 6:
                chiudi_mappa();
                break;
            default:
            printf("--- Input non valido ---\n");
                break;
       }
    } while (scelta_menu_mappa != 6);
    
}



//=-------------------------------------------------------------------------------
//                          INIZIO FUNZIONE DI GIOCO 
//=-------------------------------------------------------------------------------

//si controlla se il gioco e' stato imposato 
void gioca(){
    
    if(impostato != 1){
        printf("Il gioco non e' stato impostato, non si puo giocare senza impostare il gioco\n");
        return;
    }else if(imposta_giocatori != 1){
        printf("i giocatori non sono stati impostati, lo devi fare prima di giocare\n");
        return;
    }else{
        printf("il gioco e' stato impostato con successo\n");
        printf("adesso sei pronto per giocare \n");
        printf("IN BOCCA AL LUPO\n");
    }

    fine = 0; //il gioco inizia
    numero_partite_giocate++;

    //se sta fatto si passa al gioco
    // tutti giocatori iniziano nella prima zona del mondo reale
    for(int i = 0 ; i < numero_giocatore ; i++){
        giocatore[i]->pos_mondoreale = prima_zona_mondoreale;
        giocatore[i]->mondo = 0;
        giocatore[i]->pos_soprasotto = NULL;
        giocatore[i]->p_vita = 3;
    
    } 
    //variabile per gestire gli ordini
    unsigned int ordine_giocatori[numero_giocatore]; 

    //ciclo del gioco
    do
    {
       genera_ordine_casuale(ordine_giocatori);
       //ciclo dei gioccatori (per turno)
       for (int i = 0; i < numero_giocatore; i++)
       {
            //si verifica se il giocatore e' morto
            if(giocatore[ordine_giocatori[i]] == NULL){
                continue;
            }

            printf("===================================\n");
            printf("\t\t\n TURNO %d \n",turno);
            printf("===================================\n");

            //elenco dei giocatori
            for (int j = 0; j < numero_giocatore; j++){
                if(giocatore[j] != NULL) {
                    printf("\nGiocatore [%d]=>  %s", (j+1), giocatore[j]->nome);
                }
            }
            unsigned short scelta_move;
            unsigned int movimento = 0;
            
            //menu des fonction par tour
            do
            {
                
                if(giocatore[ordine_giocatori[i]]->p_vita <= 0){
                        printf("STATO GIOCATORE %s : MORTO\n\n",giocatore[ordine_giocatori[i]]->nome);
                        break;
                    }
                verifica_nemico(giocatore[ordine_giocatori[i]]);
                
                printf("\n===========================================\n");
                printf("\n\nturno del gioccatore : [ %s ] \n", giocatore[ordine_giocatori[i]]->nome);
                printf("===========================================\n\n");
                printf("\t \n ===== SCEGLI AZIONE =====\n ");
                printf(" (1) : avanza \n");
                printf(" (2) : indietreggia \n");
                printf(" (3) :  cambia mondo \n");
                printf(" (4) : combatti \n");
                printf(" (5) : stampa giocatore\n");
                printf(" (6) : stampa zona \n");
                printf(" (7) : raccogli oggetto \n");
                printf(" (8) : utilizza oggetto\n");
                printf(" (9) : passa \n");
                printf("la tua scelta : ");
                scanf("%hu", &scelta_move);
                svuota_il_buffer();
                switch (scelta_move)
                {
                case 1:
                    avanza(giocatore[ordine_giocatori[i]], &movimento); 
                    break;
                    
                case 2:
                    indietreggia(giocatore[ordine_giocatori[i]]);
                    break;
                    
                case 3:
                    cambia_mondo(giocatore[ordine_giocatori[i]], &movimento);
                    break;

                case 4:
                    combatti(giocatore[ordine_giocatori[i]]);
                    break;
                    
                case 5:
                    stampa_giocatore(giocatore[ordine_giocatori[i]]);
                    break;
     
                case 6:
                    stampa_zona_(giocatore[ordine_giocatori[i]]);
                    break;
                    
                case 7:
                    raccogli_oggetto(giocatore[ordine_giocatori[i]]);
                    break;
                    
                case 8:
                    utilizza_oggetto(giocatore[ordine_giocatori[i]]);
                    break;
                    
                case 9:
                    printf("\nil giocatore %s ha terminato il suo turno\n", giocatore[ordine_giocatori[i]]->nome);
                    break;
                default:
                    printf("input non accetato premi un valore tra 1 - 9\n" );
                    break;
                }
                if(fine ==1 ){
                    break;
                }
            } while (scelta_move!=9);
            
            if(giocatore[ordine_giocatori[i]]->p_vita == 0){
                printf("\nIl giocatore %s e' morto \n", giocatore[ordine_giocatori[i]]->nome);

                free(giocatore[ordine_giocatori[i]]);
                giocatore[ordine_giocatori[i]] = NULL;

                int conta_giocatore_vivi = 0;
                for(int k = 0; k < numero_giocatore; k++){
                // On compte combien de pointeurs ne sont pas NULL
                    if(giocatore[k] != NULL){
                        conta_giocatore_vivi++;
                    }
                }
                if(conta_giocatore_vivi == 0){
                    printf("\n============================================\n");
                    printf(" TUTTI I GIOCATORI SONO MORTI. GAME OVER.\n");
                    printf("============================================\n");
                    printf("il gioco sta per essere ressetata, devi impostare di nuovo per giocare\n");
                    ressetta_giocatore();
                    ressetta_mappa();

                    fine = 1;
                    esiste_demotorzone = 0;
                    numero_giocatore = 0;   // On remet le nombre de joueurs à 0
                    imposta_giocatori = 0;  // On signale que les joueurs ne sont plus configurés
                    preso_undici_virgola = 0;
                    impostato = 0 ;
                    break;
                }
            }
            
       }         
       turno++;
    } while (fine == 0); 
}

static void verifica_nemico(Giocatore* giocatore){
    if(giocatore->mondo == 0 && giocatore->pos_mondoreale !=NULL){
        if(giocatore->pos_mondoreale->nemico->tipo_nemico == NESSUN_NEMICO){
            printf("\nZONA SICURA - NESSUN NEMICO IN VISTA\n");
        }else{
            printf("\nATTENTO : NEMICO PRESENTE QUI \n");
        }

        if (giocatore->pos_mondoreale->oggetto != NESSUN_OGGETTO )
        {
            printf("ATTENTO : C'E UN OGGETTO QUI \n");
        }
        
    }
}

static void genera_ordine_casuale(unsigned int ordine_giocatori[]){
   for(int i = 0 ; i <numero_giocatore ; i++){
        int valore ; 
        int esiste ;
        do
        {
            valore = rand()%numero_giocatore;
            esiste = 0;
            for(int j = 0 ; j<i ; j++){
                if(ordine_giocatori[j]== valore){
                    esiste = 1 ;
                    break;
                }
            }
        } while (esiste == 1);
        ordine_giocatori[i] = valore ;
   }

}

static void avanza(Giocatore* giocatore, unsigned int* movimento){

    //controllo di movimento
    if(*movimento >= 1){
        printf("Hai gia spostato il giocatore in questo turno\n");
        return;
    }
    
    //se mondo = 0 : mondo reale
    //se mondo = 1 : mondo soprasotto
   //si avanza nella zona successiva in cui ci si trova
   if (giocatore->mondo == 0) // SE SIAMO NEL MONDO REALE
   {    
        //prima di avanzare, combattere il nemico presente se c'e 
        if(giocatore->pos_mondoreale->nemico->tipo_nemico != NESSUN_NEMICO && giocatore->pos_mondoreale->nemico->p_vita > 0){
            printf("ATTENTO!!!!! Dove ti trovi c'e un nemico, e non puo avanzare prima di combattere\n");
            return;
        }else{
            printf("non c'e un nemico qui, puo avanzare senza problema\n");    
            }
        giocatore->pos_mondoreale = giocatore->pos_mondoreale->avanti;
        *movimento = 1;
        printf("Hai avanzato una volta\n");  
   }else{
       
        if(giocatore->pos_soprasotto->nemico->tipo_nemico != NESSUN_NEMICO && giocatore->pos_soprasotto->nemico->p_vita >0){
            printf("Dove ti trovi c'e un nemico, e non puo avanzare prima di combattere\n");
            return;
        }else{
            printf("non c'e un nemico qui , puo avanzare senza problema\n");
        }
        giocatore->pos_soprasotto = giocatore->pos_soprasotto->avanti;
        *movimento = 1;
        printf("Hai avanzato una volta (Soprasotto).\n");            
   }
}

static void indietreggia(Giocatore* giocatore){
    // si indietreggia nella zona precedente a quella in cui ci si trova
    if (giocatore->mondo == 0)
    {  
        if(giocatore->pos_mondoreale->nemico->tipo_nemico != NESSUN_NEMICO || giocatore->pos_mondoreale->nemico->p_vita >0 ){
            printf("Dove ti trovi c'e un nemico, e non puo indietreggiare prima devi combattere\n");
            return;
        }else{
            printf("non c'e un nemico qui, puo indietreggiare senza problema\n");
        }
        giocatore->pos_mondoreale = giocatore->pos_mondoreale->indietro ;
        printf("Sei indietreggiato con successo\n");

    }else{
        
        if(giocatore->pos_soprasotto->nemico->tipo_nemico != NESSUN_NEMICO && giocatore->pos_soprasotto->nemico->p_vita > 0){
            printf("Dove ti trovi c'e un nemico, e non puo indietreggiare prima devi combattere\n");
            return;
                
        }else{
            printf("non c'e un nemico qui , puo indietreggiare senza problema\n");
        }
        giocatore->pos_soprasotto = giocatore->pos_soprasotto->indietro;
        printf("Sei indietreggiato con successo\n"); 
    }   
    // Prima di indietreggiare, si deve combattere il nemico, se nella stanza in cui ci si trova ce n’è uno
}

static void cambia_mondo(Giocatore* giocatore,unsigned int* movimento){
   
    if(*movimento >= 1 ){ 
            printf("Hai gia avanzato in questo turno,non puoi cambiare mondo ora!\n");
            return;
        }
    
    //se siamo nel mondo reale
    if(giocatore->pos_mondoreale != NULL && giocatore->mondo == 0){
        if(giocatore->pos_mondoreale->nemico->tipo_nemico != NESSUN_NEMICO && giocatore->pos_mondoreale->nemico->p_vita > 0){
            printf("Non puoi cambiare mondo se c'e un nemico vivo qui!\n");
            return;
        }

        printf("Stai entrando nel Soprasotto...\n");
        giocatore->pos_soprasotto = giocatore->pos_mondoreale->link_soprasotto;
        giocatore->pos_mondoreale = NULL;
        giocatore->mondo = 1;

        *movimento = 1;
        
    }else if(giocatore->mondo==1 && giocatore->pos_soprasotto != NULL){
        int scelta_dado;
        printf("puo spostarti verso il mondo reale, pero devi lanciare un dado di apertura del portale\n");
        printf("1-Lanciare il dado\n");
        printf("2-Rimanere qui\n");
        printf("entra scelta : ");
        scanf("%d", &scelta_dado);
        svuota_il_buffer();

        if(scelta_dado == 1){
            scelta_dado = rand()%20;
            if(scelta_dado < giocatore->fortuna){
                printf("Stai tornando nel mondo reale...\n");
                giocatore->pos_mondoreale = giocatore->pos_soprasotto->link_mondoreale;
                giocatore->pos_soprasotto = NULL;
                giocatore->mondo = 0;
            }else{
                printf("non puo spostarti PER ORA, le condizioni non sono verificati\n");
            }
        }else if(scelta_dado == 2 ){
            printf("okey\n");
            return;
        }
    }/*else{
        printf(".");
        return;
    }*/
}

static void combatti(Giocatore* giocatore){
    Nemico* nemico_corrente =NULL;
    if(giocatore->pos_mondoreale != NULL){
        // si controla la presenza di un nemico
        if(giocatore->pos_mondoreale->nemico->tipo_nemico == NESSUN_NEMICO ){
            printf("Qui non c'e un nemico quindi non serve combattere\n");
            return;
        }else{
            nemico_corrente = giocatore->pos_mondoreale->nemico;
            printf("\n\t--[ %s ]--- Presente nella zona per combarti, in bocca al lupo\n", verifica_tipo_nemico(giocatore->pos_mondoreale->nemico->tipo_nemico));     
        }                                                                                                                                                                                                                 
    }else{
        if(giocatore->pos_soprasotto->nemico->tipo_nemico == NESSUN_NEMICO){
            printf("Qui non c'e un nemico quindi non serve combattere\n");
            return;
        }else{
            nemico_corrente = giocatore->pos_soprasotto->nemico;
            printf("--[ %s ]--- Presente nella zona per combarti, in bocca al lupo\n", verifica_tipo_nemico(giocatore->pos_soprasotto->nemico->tipo_nemico));
            printf("\t\t---[ FIGHT ]---\n");         
        } 
    }
    
    if(nemico_corrente->p_vita == 0){// si verifica se prima un giocatore aveva sconfito il nemico per gestire la probabilita di riapparzione    
        printf("C'e un corpo a terra, ATTENTO!!!!\n");
        if(nemico_corrente->tipo_nemico == BILLI) nemico_corrente->p_vita = 2;
        else if(nemico_corrente->tipo_nemico == DEMOCANE) nemico_corrente->p_vita = 3;
        else if(nemico_corrente->tipo_nemico == DEMOTORZONE) nemico_corrente->p_vita = 4;
        
    }
    
            //DOPO QUESTO INIZA L'IMPLEMENTAZIONE DEL COMBATTIMENTO 
            /*

                -SI LANCIA UN DADO PER SCEGLIERE CHI INIZIA AD ATTACARE
                (IF - ELSE )
                -IF(JOUEUR) : 
                    - SI LANCIA UN DADO(0 - 20 ) PER L'ATTACO DEL GIOCATORE E UN DADO PER LA DIFESA DEL NEMICO  
                    - SI CALCOLA GLI EFFETI : 
                        * PER IL GIOCATORE [VALORE_DI_ATTACO ]: ATTACO + VALORE_DEL_DADO + VALORE FORTUNA
                        
                        * PER IL NEMICO []: 
                            - IF [ RAND %FORTUNA_GIOCATORE > 10 ] : DIFESA + VALORE_DEL_DADO - FORTUNA
                            - ELSE :  DIFESA + VALORE_DEL_DADO + FORTUNA
                    - SI CONFRONTA PER SAPERE CHI PERDE UN PUNTO DI VITA 

                -ELSE(NEMICO) :  
                    - SI LANCIA UN DADO(0 - FORTUNA_GIOCATORE) PER L'ATTACO DEL NEMICO E UN DADO PER LA DIFESA DEL GIOCATORE
                    - SI CALCOLA GLI EFFETI : 
                        * PER IL GIOCATORE : DIFESA + VALORE_DEL_DADO + VALORE FORTUNA
                        * PER IL NEMICO []: 
                            - IF [ RAND %FORTUNA_GIOCATORE > 7 ] : ATTACO + VALORE_DEL_DADO - FORTUNA
                            - ELSE :  ATTACO + VALORE_DEL_DADO + FORTUNA
                        * SI CONFRONTA PER SAPERE CHI PERDE UN PUNTO DI VITA 

            */
    int dado_turno_attaco = 0;
    int dado_attaco = 0;
    int dado_difesa = 0;
    int punteggio_giocatore = 0 ;
    int punteggio_nemico = 0;
    int fine_lotta = 1;

    do
    {   
        // -----  [ QUI INIZIA IL COMBATIMENTO ] -------
        menu_del_combatimento(giocatore, nemico_corrente );
        fine_lotta =0 ;
        dado_turno_attaco = rand()%2+1;
        printf("--- [ LANCIO DEL DADO ] ---   ..... RISULTATO :%d\n", dado_turno_attaco);
        if (dado_turno_attaco == 1) {
        printf(">> Inizia il GIOCATORE!\n");
            // Code pour l'attaque du joueur...
            printf(".... IL GIOCATORE ATTACA, IL NEMICO SI DIFENDE\n");
            if(giocatore->fortuna ==0){
                giocatore->fortuna=1;// per evitare la divisione per 0
            }
            dado_attaco = rand()%20;
            dado_difesa = rand()%giocatore->fortuna;
            punteggio_giocatore = giocatore->attaco_pischico + dado_attaco + giocatore->fortuna ;
            
            if(dado_difesa > 6){
                punteggio_nemico = nemico_corrente->difesa_pischica + dado_difesa - giocatore->fortuna;
            }else{
                punteggio_nemico = nemico_corrente->difesa_pischica + dado_difesa + (giocatore->fortuna * 2);
            }

            if(punteggio_giocatore == punteggio_nemico){
                printf("Entrambi riescono supportare i colpi nessuno perde un punto di vita\n");
            }else if(punteggio_giocatore > punteggio_nemico){
                printf("Il giocatore ha fatto bel combo..... il nemico perde un punto di vita\n");
                nemico_corrente->p_vita --; 
                if(nemico_corrente->p_vita == 0){
                    if(nemico_corrente->tipo_nemico ==DEMOTORZONE){
                        printf("EVIVA !!!!, IL GIOCATORE : [ %s ] HA UCCISO IL BOSS DEL GIOCO, PARTITA TERMINATA\n",giocatore->nome);
                        //registra_vincitore(giocatore->nome);

                        if (count_vincitori < 3) {
                            strcpy(vincitori[count_vincitori], giocatore->nome);
                            count_vincitori++;
                        }else{
                            for (int i = 1; i < 3; i++) {
                                strcpy(vincitori[i-1], vincitori[i]);
                            }
                            strcpy(vincitori[2], giocatore->nome);
                        }
                        
                        fine = 1;
                        return ;
                    }else{   
                    printf("Il giocatore ha ucciso il nemico di questa zona\n");
                   

                    int proba_scompaia = rand() % 100;
                    if (proba_scompaia < 50){
                        printf("Il nemico si dissolve in polvere oscura... Scompare per sempre.\n");
                        nemico_corrente->tipo_nemico = NESSUN_NEMICO;
                    }else{
                        printf("Il nemico cade a terra , ma il corpo rimane li.\n");
                    
                    }
                     fine_lotta = 1;
                    return;
                    }
                }
            }else if(punteggio_giocatore < punteggio_nemico){
                printf("Il nemico si e' difeso bene ..... subisce quasi niente da parte del giocatore\n");

            }
        } 
        else {
            printf(">> Inizia il NEMICO!\n");
            // Code pour l'attaque de l'ennemi...
            printf(".... IL NEMICO ATTACA, IL GIOCATORE SI DIFENDE\n");
            dado_attaco = rand()%giocatore->fortuna;
            dado_difesa = rand()%20;
            punteggio_giocatore = giocatore->difesa_pischica + dado_difesa + giocatore->fortuna;
            if(dado_attaco > 6){
                punteggio_nemico = nemico_corrente->attaco_pischico + dado_attaco - giocatore->fortuna;
            }else{
                punteggio_nemico = nemico_corrente->attaco_pischico + dado_attaco + (giocatore->fortuna *2);
            }
            if(punteggio_giocatore == punteggio_nemico){
                printf("Entrambi riescono supportare i colpi nessuno perde un punto di vita\n");
            }else if(punteggio_giocatore > punteggio_nemico){
                printf("Il giocatore si e' difeso bene ..... subisce quasi niente da parte del nemico \n");
                
            }else if(punteggio_giocatore < punteggio_nemico){
                printf("Il nemico ha fatto bel combo..... il giocatore perde un punto di vita\n");
                giocatore->p_vita --;
                if(giocatore->p_vita == 0){
                    printf("Il nemico ha ucciso il gioctaore %s\n", giocatore->nome);
                    fine_lotta = 1;
                    return;
                }
            }
        }

    } while (fine_lotta != 1);
    
}

static void menu_del_combatimento(Giocatore* giocatore,Nemico* nemico){
    
    int scelta_opzione_lottta = 0;
    do
    {
        printf("\n----[ AREA DEL COMBATIMENTO ]----\n");
        printf("1- VEDERE L'USO DEI OGGETTI\n");
        printf("2- VEDERE LE PROPRIE STATISTICHE\n");
        printf("3- VEDERE LE STATISTCHE DEL NEMICO\n");
        printf("4- APRIRE LO ZAINO\n");
        printf("5- UTILIZZA OGGETTO IN POSSESSO \n");
        printf("6->>>>>>>>>>. FIGHT <<<<<<<<< \n");
        printf("Entra una scelta >>>>  ");
        scanf("%d", &scelta_opzione_lottta);
        svuota_il_buffer();
        

        switch (scelta_opzione_lottta)
        {
        case 1:
            ModalitaDiUsoOggetti();
            break;
        case 2:
            stampa_giocatore(giocatore);
            break;
        case 3:
            stampa_nemico(nemico);
            break;
        case 4:
            printf("\n\t====[ZAINO APERTO]====\n");
            for(int k= 0 ; k < 3 ; k++){
                printf(" [ Tasca %d ] : %s ", k+1, verifica_tipo_oggetto(giocatore->zaino[k]));
                if (giocatore->zaino[k] != NESSUN_OGGETTO)
                {
                    printf("\t [ OGGETTO UTILIZZABILE ]\n");
                }else{
                    printf("\t [ Tasca %d ] : [ VUOTO ]\n",k+1);
                }    
            }
            break;
        case 5 :
            utilizza_oggetto(giocatore);
            break;
        case 6 :
            printf("\t------ [ COMBATTI!!!! ] ------\n\n");
            break;
        default:
            printf("SCELTA SBAGLIATA\n");
            break;
        }
    } while (scelta_opzione_lottta != 6);
            
}


static void stampa_giocatore(Giocatore* giocatore){
    // stampa i valori di tutti i campi del giocatore
    printf("\n================================================================\n");
    printf("\t\t-------- [ Campi del giocatore ] ----------------\n");
    printf("================================================================\n");
    printf("nome : %s\n",giocatore->nome);
    printf("indice del mondo : %d\n", giocatore->mondo);
    printf("valore di attaco : %d\n", giocatore->attaco_pischico);
    printf("valore di difesa : %d\n",giocatore->difesa_pischica);
    printf("Valore di fortuna : %d\n",giocatore->fortuna);
    printf("Punti vita : %d\n", giocatore->p_vita);
    printf("[======== ZAINO ] ========\n");
    for (int i = 0; i < 3; i++)
    {
        printf("Tasca [%d] : %s\n", i+1 , verifica_tipo_oggetto(giocatore->zaino[i]));
    }
    printf("=================================================================\n");

    if (giocatore->pos_mondoreale != NULL) {
        printf("Mondo Reale : %s\n", verifica_tipo_zona(giocatore->pos_mondoreale->tipo_zona));
    } else {
        printf("Mondo Reale : giocatore non presente qui\n");
    }

    if (giocatore->pos_soprasotto != NULL) {
        printf("Soprasotto  : %s\n", verifica_tipo_zona(giocatore->pos_soprasotto->tipo_zona));
    } else {
        printf("Soprasotto  : giocatore non presente qui \n\n");
    }
   printf("========================================================================\n\n");
}

static void stampa_nemico(Nemico* nemico){
    printf("\n-------- [ Campi del nemico ] ----------------\n");
    printf("[]=> Tipo di nemico : %s\n", verifica_tipo_nemico(nemico->tipo_nemico));
    printf("[]=> valore di attaco : %d\n", nemico->attaco_pischico);
    printf("[]=> valore di difesa : %d\n",nemico->difesa_pischica);
    printf("[]=> Punti vita : %d\n\n", nemico->p_vita);
    printf("==============N===E===M===I===C===O==============\n\n");

}

//questa funziona stampa la zona dove si trova il giocatore 
static void stampa_zona_(Giocatore* giocatore){

    if (giocatore->pos_mondoreale != NULL)
    {

        printf("===================================================================\n");
        printf("\t\t ----[Tipo di zona : %s] ----\n",verifica_tipo_zona(giocatore->pos_mondoreale->tipo_zona));
        printf("===================================================================\n\n");
        printf("[]=>Tipo di nemico : %s\n",verifica_tipo_nemico(giocatore->pos_mondoreale->nemico->tipo_nemico));
        printf("[]=>Tipo di ogetto : %s\n", verifica_tipo_oggetto(giocatore->pos_mondoreale->oggetto));
        printf("[]=>Tipo zona avanti : %s\n", verifica_tipo_zona(giocatore->pos_mondoreale->avanti->tipo_zona));
        printf("[]=>Tipo zona precedente : %s\n",verifica_tipo_zona(giocatore->pos_mondoreale->indietro->tipo_zona));

        printf("[]=>link verso il soprasotto : %s\n", verifica_tipo_zona(giocatore->pos_mondoreale->link_soprasotto->tipo_zona));

    }else{
        printf("===================================================================\n");
        printf("\t\t ----[Tipo di zona (soprasotto) : %s]----\n",verifica_tipo_zona(giocatore->pos_soprasotto->tipo_zona));
        printf("===================================================================\n");
        printf("[]=>Tipo di nemico (soprasotto): %s\n",verifica_tipo_nemico(giocatore->pos_soprasotto->nemico->tipo_nemico));
        printf("[]=>Tipo zona avanti (soprasotto) : %s\n", verifica_tipo_zona(giocatore->pos_soprasotto->avanti->tipo_zona));
        printf("[]=>Tipo zona precedente soprasotto: %s\n",verifica_tipo_zona(giocatore->pos_soprasotto->indietro->tipo_zona));
        
        printf("[]=>link verso il mondo reale: %s\n", verifica_tipo_zona(giocatore->pos_soprasotto->link_mondoreale->tipo_zona));
        printf("===================================================================\n\n");
    }
    
}


static void raccogli_oggetto(Giocatore* giocatore){
   //verifica presenza di un ogetto
   if(giocatore->pos_mondoreale == NULL){
    printf("non si puo cercare un ogetto qui nel soprasotto, perche' non ce ne sono in questo mondo\n");
    return;
   }else{
    //ne mondo reale si controlla se c'e realemente un ogetto
    if(giocatore->pos_mondoreale->oggetto == NESSUN_OGGETTO){
        printf("\n\t\t--[ in questa zona non c'e un ogetto ]--\n");
        return;
    }else{
    
        if (giocatore->pos_mondoreale->nemico->tipo_nemico == NESSUN_NEMICO || giocatore->pos_mondoreale->nemico->p_vita == 0)
        {
            printf("\nnon c'e un nemico qui per fortuna o il nemico e' stato sconfito, si puo ricuperare l'ogetto\n");
            //se ci sono ogetti si verifica lo spazio nello zaino
            for (int k = 0; k < 3; k++)
            {
                if(giocatore->zaino[k] != NESSUN_OGGETTO){
                    int scelta_lascia_oggetto= 0;
                    do
                    {
                        printf("tasca [%d] OCCUPATA CON L'OGGETTO %s SE VUOI DAVVERRO RACCOGLIERE L'OGGETTO DEVI LASCIARE QUEST'OGGETTO PRIMA\n", k+1, verifica_tipo_oggetto(giocatore->zaino[k]));
                        printf("PREMI\n");
                        printf("[1]=> Per lasciare l'oggetto, cosi raccogli l'oggetto\n");
                        printf("[2]=> PER non lasciare l'oggetto\n");
                        scanf("%d",&scelta_lascia_oggetto);
                        svuota_il_buffer();
                        switch (scelta_lascia_oggetto)
                        {
                        case 1 :
                            printf("OGGETTO LASCIATO\n");
                            giocatore->zaino[k] = giocatore->pos_mondoreale->oggetto;
                            //si rimuove l'ogetto dopo averlo preso
                            giocatore->pos_mondoreale->oggetto = NESSUN_OGGETTO ;
                            printf("Ogetto recuperato\n");
                            break;
                        case 2 :
                            printf("APPOSTO, OGGETTO NON LASCATIO \n");
                            break;
                        default:
                            printf("INPUT NON ACCETTATO\n");
                            break;
                        }
                    } while (scelta_lascia_oggetto <1 || scelta_lascia_oggetto > 2);
                    
                }else{  
                    printf("tasca [%d]: NON OCCUPATA\n", k);
                    giocatore->zaino[k] = giocatore->pos_mondoreale->oggetto;
                    //si rimuove l'ogetto dopo averlo preso
                    giocatore->pos_mondoreale->oggetto = NESSUN_OGGETTO ;
                    printf("Ogetto recuperato\n");
                    return;
                }
            }   
        }else{
            //se c'e un nemico non nsi puo racogliere l'ogetto
            printf("qui c'e ancore un nemico non sconfito, per prendere l'ogetto serve prima sconfigere il nemico\n");
            return;
        }
        
    }
   }
}

static void utilizza_oggetto(Giocatore* giocatore){
    int scelta_oggetto;
    int count = 0;
    int zaino_vuoto = 1;  // per controllare che lo zaino e vuoto 
    //prima si controla se c'e un'oggetto nello zaino e vediamo prima di utilizzarlo
    for(int k= 0 ; k < 3 ; k++){
        printf(" [ Tasca %d ] : %s ", k+1, verifica_tipo_oggetto(giocatore->zaino[k]));
        if (giocatore->zaino[k] != NESSUN_OGGETTO)
        {
            zaino_vuoto = 0; //zaino occupato
            printf("\t [ OGGETTO UTILIZZABILE ]\n");
            count++;
        }else{
            printf("\t [ Tasca %d ] : [ VUOTO ]\n",k+1);
        }    
    }

    //se il zaino e vuoto niente dev'essere fatto
    if(zaino_vuoto == 1){
        printf("Il tuo zaino e' vuoto! Non hai niente da usare \n");
        return;
    }

    printf("Premi quale oggetto utilizzabile vuoi utilizzare\n");
    printf("Premi 0 per annullare\n>>> ");
    scanf("%d",&scelta_oggetto);
    svuota_il_buffer();

    if(scelta_oggetto == 0) return ;// per annullare

    scelta_oggetto--; // per la gezione rispetto agli indici degli enum
    if (scelta_oggetto < 0 || scelta_oggetto > 2)
    {
        printf("Scelta non accettata\n");
        return;
    }
    
    //USO DEL OGGETTO
    switch (giocatore->zaino[scelta_oggetto])
    {
    case NESSUN_OGGETTO:
        printf("Peccato, non c'e oggetto da usare in questa tasca\n");
        break;
    case BICICLETTA :
        printf("---- [ FORTUNA PRIMA DEL USO ] ---- : %d \n", giocatore->fortuna);
        giocatore->fortuna +=3;
        printf("---- AUMENTATA DI TRE (3) ----\n");
        printf("---- [ FORTUNA  CON LA BICICLETTA] ---- : %d ", giocatore->fortuna);   
        giocatore->zaino[scelta_oggetto] = NESSUN_OGGETTO ;
        break;

    case MAGLIETA_FUOCOINFERNO:
        printf("Indossi gia la maglietta. Ti senti potente! (Aumenta le tue statische in automatico).\n");
        giocatore->attaco_pischico *=2;
        giocatore->zaino[scelta_oggetto] = NESSUN_OGGETTO ;
        break;

    case BUSSOLA:
        //stampera la posizione del giocatore
        if(giocatore->mondo == 0 && giocatore->pos_mondoreale != NULL){
            if (giocatore->pos_mondoreale->avanti != NULL)
            {
                printf("AVANTI c'e : %s", verifica_tipo_zona(giocatore->pos_mondoreale->avanti->tipo_zona));
            }
            if (giocatore->pos_mondoreale->indietro != NULL)
            {
                printf("INDIETRO c'e: %s\n",verifica_tipo_zona(giocatore->pos_mondoreale->indietro->tipo_zona));
            }
            printf("SOTTO (ALTRO MONDO) :%s", verifica_tipo_zona(giocatore->pos_mondoreale->link_soprasotto->tipo_zona));                  
        }else if(giocatore->mondo == 1 && giocatore->pos_soprasotto != NULL){
            if (giocatore->pos_soprasotto->avanti != NULL)
            {
                printf("AVANTI c'e : %s", verifica_tipo_zona(giocatore->pos_soprasotto->avanti->tipo_zona));
            }
            if (giocatore->pos_soprasotto->indietro != NULL)
            {
                printf("INDIETRO c'e: %s\n",verifica_tipo_zona(giocatore->pos_soprasotto->indietro->tipo_zona));
            }
            printf("SOPRA (ALTRO MONDO) :%s", verifica_tipo_zona(giocatore->pos_soprasotto->link_mondoreale->tipo_zona));               
        }
        break;

    case SCHITARRATA_METALICA:
        printf("Fai urlare lo stumento facendo un accordo potente! cosi aumenta la potente del'attaco\n");
        int potenza_attaco_schitarrata = rand()%3+1 ;
        giocatore->attaco_pischico *= potenza_attaco_schitarrata ;
        giocatore->zaino[scelta_oggetto] = NESSUN_OGGETTO ;
        break;

    default:
        printf("Errore di manipolazione\n");
        break;
    }

}

static void ModalitaDiUsoOggetti(){

    printf("\n[BICICLETTA]=>  PERMETTE DI AUMENTARE LA TUA FORTUNA di TRE (3) PUNTI\n");
    printf("[MAGLIETA_FUOCOINFERNO]=> MOLTIPLICA LA DIFESA E L'ATTACO DEL GIOCATORE PER DUE (2)\n");
    printf("[BUSSOLA]=> MOSTRA DOVE SIAMO NELLA MAPPA\n");
    printf("[SCHITARRATA_METALICA]=> AUMENTA LA POTENZA DI ATTACO MOLTIPLICANDO PER IL VALORE DEL LANCIO DI UN DADO (1 ~ 3)\n");
    printf("======M=O=D=A=L=I=T=A===D=I===U=S=O===O=G=G=E=T=T=O======\n\n");

}

void termina_gioco(){
    printf("--[ GRAZIE PER AVER GIOCATO CON NOI, SPERIAMO CHE TORNI PRESTO ]--\n");

}

void crediti(){
    printf("\n=================================================\n");
    printf("              CREDITI E STATISTICHE              \n");
    printf("=================================================\n");
    printf(" Sviluppato da: BRUNEL MAKOUANGOU\n");
    printf(" Partite giocate totali in questa sessione: %d\n", numero_partite_giocate);
    printf("-------------------------------------------------\n");
    printf(" --- [ Ultimi 3 Vincitori ] ---\n\n");
    if(count_vincitori == 0){
        printf("\n Nessun vincitori fin qui \n");
    }else{
        for(int i =0 ; i < count_vincitori; i++){
            printf("%d : %s \n", i+1, vincitori[i]);
        }
    
    printf("=================================================\n");
    }
}

static void ressetta_mappa(){
        Zona_mondoreale* zona_corrente = prima_zona_mondoreale;
        Zona_soprasotto* zona_corrente_soprasotto = prima_zona_soprasotto;
        for(int k = 0 ; k < numero_zona ; k++){
            Zona_mondoreale* zona_prossima_r = zona_corrente->avanti;
            Zona_soprasotto* zona_prossima_sopra = zona_corrente_soprasotto->avanti;

            if (zona_corrente->nemico != NULL)
            {
                free(zona_corrente->nemico);
                
            }
                
            if(zona_corrente_soprasotto->nemico != NULL){
                free(zona_corrente_soprasotto->nemico);
            }

            free(zona_corrente);
            free(zona_corrente_soprasotto);

            zona_corrente = zona_prossima_r;
            zona_corrente_soprasotto = zona_prossima_sopra;

            numero_zona--; 
            }
        prima_zona_mondoreale = NULL;
        prima_zona_soprasotto = NULL;
        ultima_zona_mondoreale = NULL;
        ultima_zona_soprasotto = NULL;
        esiste_demotorzone = 0; //settare la variabile di controllo del demotorzone
        printf("Mappa cancellata con successo\n");
}
