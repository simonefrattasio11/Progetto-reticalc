
#include "lib.h"

L lista[20];

ssize_t FullRead (int fd, void *buf, size_t count);
ssize_t FullWrite(int fd, const void *buf, size_t count);
void leggilista();

int main(int argc , char **argv){
    int sock_server,sock_client;
    int conn_fd,one = 1;
    FILE *listar;
    int fd_lista;
    int nread,nwrite;
    char buffer[1024];
    struct sockaddr_in server,client;

    puts("\n * * * * Benvenuto nel Server Principale * * * * *");

    /*if(argc != 2)
{ 
   fprintf(stderr,"usage: %s <hostname>\n",argv[0]);
    exit(1);
}*/

    sock_server = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_server < 0) {
        printf("\n Socket non creato");
    }


    puts("\n * * * * * * * * Server Avviato Correttamente * * * * * * * ");
    server.sin_family = AF_INET;
    //server.sin_addr.s_addr = inet_addr(argv[1]);
    server.sin_port = htons(2000);
    if (inet_pton(AF_INET, "127.0.0.2", &server.sin_addr) < 0)
     {
        fprintf(stderr,"inet error fo %s\n", argv[1]);
       exit(1);
     }
      if(setsockopt(sock_server, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one))<0){
       printf("errore");
       exit(1);
 }

    if(bind(sock_server, (struct sockaddr * )&server, sizeof(server)) < 0 ){
        perror("\nErrore Creazione Bind faliita\n");
        exit(1);
    }

    if(listen(sock_server, 5) < 0){
   perror("\n listen fallita\n");
        exit(1);
   }

   int cli_len = sizeof(client);
   if(conn_fd = accept(sock_server,(struct sockaddr*)&client, (socklen_t*)&cli_len) < 0){

   perror("accept ");
   exit(1);
   }
 
/*while(1)
{*/
   leggilista();
   int c = 1000;
   FullWrite(sock_server,&c,sizeof(int)); 
    
//}

   //Apro il file contenente la lista in sola lettura

   //FullWrite(sock_server,&lista,sizeof(lista));
 

  // close(conn_fd);
   //close(sock_server);

   /* Apro il file contenente la lista in sola lettura
   listar = fopen("/home/emiliano/Scrivania/Food_Delivery/lista_ristoranti.txt","r");
   if(fgets(buffer,70,listar) != NULL){
        while ( nread = read(fd_lista,buffer,sizeof(buffer)) != 0 ){
        nwrite = FullWrite(conn_fd,buffer,nread);
        if(nwrite <0 ){
            perror("write error ");
            return 0;
        }

   }
   }
    fclose(listar);



   close(conn_fd);
   close(sock_server);
    //while((sock_client = accept(sock_server,(struct sockaddr*)&client),(socklen_t*)&cli_len)){

   /*if(conn_fd = accept(conn_fd,(struct sockaddr*) &client , &cli_len)< 0) {

    perror("accept error ");
    exit(3);
   }
}*/
printf("Connessione avvenuta");
printf("******");
printf("CHIUDO");
close(conn_fd);
close(sock_server);
printf("CHIUSO\n'");

}

void leggilista(){

    int i = 0;
    int j = 0;
    FILE *fp;
    char linea[121];
    char *buffer;
    fp = fopen("lista_ristoranti.txt", "r");
    while (fgets(linea,121, fp)) {     // la funzione fgets legge una stringa e la memorizza in linea
        buffer = strtok(linea," "); // tronco il buffer al primo spazio disponibile e facendo dopo l'atoi il buffer sa che li ci sarà un numero che sarà l'indice del ristorante
        lista[i].indice = atoi(buffer);

        buffer = strtok(NULL,"\n"); // In questa fase tronco il buffer da null a fine stringa e copio il contenuto nel campo nome
        strcpy(lista[i].nome, buffer);
        i++;
    }
    fclose(fp);
    printf("* * * * * * Lista Ristoranti * * * * * *");
    for (j=0; j<i; j++){
        printf("\n%d | %s\n",lista[j].indice,lista[j].nome);
}
 }
