#include "gamelib.h"
#include <time.h>


int main(void){
        
    time_t t ;
    srand((unsigned)time(&t));
    //=--------------------------------------------
    //                  MENU
    //=--------------------------------------------
    int input;
    do
    {
        printf("\n========================================\n");
        printf("\t \t MENU DI GIOCO \n");
        printf("========================================\n");
        printf("1-imposta gioco \n");
        printf("2-gioca\n");
        printf("3-termina gioco\n");
        printf("4-crediti\n");
        printf("Ecco le opzioni del gioco, devi entrare il numero della tua scelta\n");
        printf(">>>> : ");
        scanf("%d", &input);
        printf(" <<<\n");

        //conversione
        SceltaFunzioneNelMenu scelta = (SceltaFunzioneNelMenu)input - 1 ; //facciamo - 1 perche' la prima enumerazione a indice 0
        switch (scelta){
            case IMPOSTA :
                imposta_gioco();
                break;
            case GIOCA:
                    gioca();
                    
                    break;
            case TERMINA:
                    //termina_gioco();
                    printf("termina gioco \n");
                    break;
            case CREDITI:
                    //crediti();
                    crediti();
                    break;
            default:
                    printf("Errore, hai entrato una scelta non corretto. RIPROVI !\n");
        }
    } while (input != 3);
    

    return 0 ;
}