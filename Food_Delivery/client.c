#include "lib.h"


L lista [50];


int main(int argc , char **argv){
    int n;
    int sockfd;
    struct sockaddr_in server;
    int scelta;
    char buffer1[1024];


// CREAZIONE SOCKET PER COMUNICARE CON IL SERVER
   if((sockfd = socket(AF_INET, SOCK_STREAM,0)) < 0){
       fprintf(stderr,"Socket non creata\n");
       exit (1);

    }
    puts(" \n * * * * * * * * * Client Avviato Correttamente * * * * * * * * *");
    //Struttura socketaddr_in
    //DEFINIZIONE STRUTTURA PER COMUNICARE CON SERVER C
    if(inet_pton(AF_INET,argv[1], &server.sin_addr) < 0){
            perror(" * * * * * Errore Conversione Indirizzo * * * * * *\n\n");
            return -1;
                }
    server.sin_family = AF_INET;
    server.sin_port = htons(2000); // numero messo a caso

    // CONNESSIONE AL SERVER
    if(connect(sockfd,(struct sockaddr *)&server , sizeof(server))){
        perror("\n * * * * * * * * Connessione Fallita * * * * * * * *" );
        return 1;
    }
    printf("CIAo Alberto ");

    //FullRead(sockfd,&lista,sizeof(lista));
    stampa_lista();
    printf("**************************");
    int o = 0;
    FullRead(sockfd,&o,sizeof(int));
printf("o: %d", o);
printf("xiaooo");

    // Ricevu la lista dei ristoranti e la stampo
   /* while(( n = read(sockfd,buffer1,sizeof(buffer1))) != 0 ){
        buffer1[n] = '\0';
        printf("%s\n",buffer1);
        if(!buffer1[n])
            break;
    }*/

}

void stampa_lista(){
    int i = 0 ;
    puts("* * * * * * LISTA RISTORANTI * * * * * ");
    while(lista[i].indice != 0){
        printf("%d | %s\n",lista[i].indice,lista[i].nome);
        i++;
    }
 }

    /*printf("-- Benvenuti nel Client --\n");
    printf("-> Selezionare la vostra scelta <-\n");
    printf("1) Registrazione nuovo Utente\n");
    printf("2) Login\n");
    printf(">>");*/

    // RICEZIONE E STAMPA LISTA RISTORANTI INVIATI DAL SERVER , E' DOVERE DEL SERVER APRIRE IL FILE LEGGERLO E MANDARLO AL CLIENT
   /* FullRead(sockfd, lista, sizeof(lista));
    stampa_lista();

    // L'UTENTE SCEGLIE IL RISTORANTE
    printf("\n * * * * BENVENUTO UTENTE SCEGLIERE RISTORANTE * * * * ");
    scanf("%d",&scelta);
     FullWrite(sockfd, &scelta, sizeof(scelta));

    switch (scelta) {
        case 1:
            puts("COMPLIMENTI HAI SCELTO IL RISTORANTE NUMERO 1");
            break;
        case 2:
            puts("COMPLIMENTI HAI SCELTO IL RISTORARENTE NUMERO 2");
            break;
        case 3 :
            if (scelta <=0 || scelta
                <3) {
                puts("* * * * *SCELTA NON VALIDA* * * * * ");
                puts("* * * * * CHIUSURA CONNESSIONE* * * * * *");
                close(sockfd);
            }

            //Il server richiede al ristorante scelto una lista di cibi e bevande ordinabili e la invia al client da cui l’utente effettua l’ordine.

                // da qui il client leggerà questa lista  con una FullRead e poi farà le sue ordinazioni e invierà le sue scelte al server con FullWrite

            // QUINDI RICEVO LISTA CIBI E BEVANDE DAL SERVER C

    }




}
 FUNZIONE PER LA STAMPA DELLA LISTA


/* ///////SERVER////////
void leggimenu(){

    int i = 0;
    int j = 0;
    FILE *fp;
    char linea[121];
    char *buffer;
    fp = fopen("lista_ristoranti", "r");
    while (fgets(linea,2000, fp)) {     // la funzione fgets legge una stringa e la memorizza in linea
        buffer = strtok(linea," "); // tronco il buffer al primo spazio disponibile e facendo dopo l'atoi il buffer sa che li ci sarà un numero che sarà l'indice del ristorante
        lista[i].indice = atoi(buffer);

        buffer = strtok(NULL,"\n"); // In questa fase tronco il buffer da null a fine stringa e copio il contenuto nel campo nome
        strcpy(lista[i].nome, buffer);
        i++;
    }
    fclose(fp);

    printf("* * * * * * * Lista Ristoranti * * * * * * \n\n");
    for (j=0; j<i; j++){
        printf("\n%d | %s\n",lista[j].indice,lista[j].nome);
}
 }*/
