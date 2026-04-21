
#ifndef LIB_H_INCLUDED
#define LIB_H_INCLUDED


#include <unistd.h>// interfaccia Unix standard
#include <errno.h>// codici di errore
#include <sys/types.h> // tipi predefiniti
#include <arpa/inet.h>// per convertire ind. IP
#include <sys/socket.h>// socket
#include <stdio.h>// i/o
#include <stdlib.h>// utilita’standard
#include <string.h>// stringhe
#include <fcntl.h>// file a basso livello
#include <time.h> // tempo
#include <sys/stat.h>
#include <netinet/in.h>
#include <pthread.h>
#include <math.h>
#include <string.h>

#define MAX_SEND_BUF 256
#define MAX_RECV_BUF 256

typedef struct{
    int indice;
    char nome [50];
} L;




// prototipi funzioni client utente
void stampa_lista();


/*----FUNZIONI----*/
ssize_t FullRead (int fd, void *buf, size_t count)
    {
    size_t nleft;
    ssize_t nread;
    nleft = count;
    while (nleft > 0) // La lettura è ripetuta nel ciclo fino all'esaurimento del numero di byte richiesti
        {

            if ((nread = read (fd, buf, nleft)) < 0)
                {
                    if (errno == EINTR) // In caso di errore si controlla se è dovuto a un'interruzione della chiamata di sistema dovuta ad un segnale
                        continue; // Ripeto l'accesso
            else
                return (nread); // Altrimenti l'errore viene ritornato al programma chiamante
                }
            else if (nread == 0) // Fine del file o socket chiusa
                return 0; // Si esce dal ciclo

            nleft -= nread; // Setta la variabile left per la funzione read
            buf += nread; // Setta il puntatore
        }
    return(nleft);
    }


ssize_t FullWrite(int fd, const void *buf, size_t count)
    {
    size_t nleft;
    ssize_t nwritten;
    nleft = count;
    while (nleft > 0) // La scrittura è ripetuta nel ciclo fino all'esaurimento del numero di byte richiesti
    {
        if ((nwritten = write(fd, buf, nleft)) < 0)
            {
                if (errno == EINTR) // In caso di errore si controlla se Ã¨ dovuto a un'interruzione della chiamata di sistema dovuta ad un segnale
                    continue; // Ripeto l'accesso
                else
                    return(nwritten); // Altrimenti l'errore viene ritornato al programma chiamante
            }
        nleft -= nwritten; // Setta la variabile left per la funzione write
        buf +=nwritten; // Setta il puntatore
    }
    return (nleft);
    }
// Questa function restituisce 0 in caso di successo e un valore negativo in caso di errore
// Restituisce il numero di byte non letti in caso di end of file prematuro


#endif // LIB_H_INCLUDED
