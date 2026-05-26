#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <time.h>
#include "common.h"
#include "msg_q.h"

mqd_t server_mq;

void cleanup(void) {
    printf("\n[SERWER] Zamykanie i usuwanie kolejki glownej...\n");
    if (server_mq > 0) {
        my_mq_close(server_mq);
    }
    my_mq_unlink(SERVER_QUEUE_NAME);
}

void sigint_handler(int sig) {
    exit(EXIT_SUCCESS); // Przerwanie Ctrl+C bezpiecznie wywoła atexit(cleanup)
}

int main(void) {
    atexit(cleanup);
    signal(SIGINT, sigint_handler);
    srand(time(NULL) ^ getpid());

    struct mq_attr attr;
    attr.mq_flags = 0;
    attr.mq_maxmsg = MAX_MSGS;
    attr.mq_msgsize = MAX_MSG_SIZE;
    attr.mq_curmsgs = 0;

    // Krytyczny błąd - jeśli serwer nie może stworzyć własnej kolejki, to nie ma sensu działać
    server_mq = my_mq_create(SERVER_QUEUE_NAME, &attr);
    CheckError(server_mq != 0, "KRYTYCZNE: Nie mozna utworzyc kolejki serwera");

    struct mq_attr current_attr;
    CheckError(my_mq_getattr(server_mq, &current_attr) != 0, "KRYTYCZNE: Nie mozna pobrac atrybutow");
    
    printf("[SERWER] Uruchomiony poprawnie.\n");
    printf("         Nazwa: %s | Deskryptor: %d\n", SERVER_QUEUE_NAME, (int)server_mq);
    printf("         Max komunikatow: %ld | Max rozmiar: %ld bajtow\n\n", current_attr.mq_maxmsg, current_attr.mq_msgsize);

    char buffer[MAX_MSG_SIZE];
    
    while (1) {
        printf("[SERWER] Oczekuje na zadania...\n");
        CheckError(my_mq_receive(server_mq, buffer, MAX_MSG_SIZE, NULL) != 0, "KRYTYCZNE: Blad odbioru glownego");

        int sleep_time = rand() % 3 + 1;
        printf("[SERWER] Otrzymano: '%s'. Przetwarzam (%ds)...\n", buffer, sleep_time);
        sleep(sleep_time);

        pid_t client_pid;
        float num1, num2, result = 0.0;
        char op;
        
        if (sscanf(buffer, "%d %f %c %f", &client_pid, &num1, &op, &num2) != 4) {
            fprintf(stderr, "[SERWER-BŁĄD] Nierozpoznany format komunikatu od klienta.\n\n");
            continue; // Pomijamy zły komunikat, ale nie ubijamy serwera
        }

        int valid_op = 1;
        switch (op) {
            case '+': result = num1 + num2; break;
            case '-': result = num1 - num2; break;
            case '*': result = num1 * num2; break;
            case '/': 
                if (num2 != 0) result = num1 / num2; 
                else valid_op = 0;
                break;
            default: valid_op = 0; break;
        }

        char response[MAX_MSG_SIZE];
        if (valid_op) {
            if (snprintf(response, MAX_MSG_SIZE, "Wynik: %.2f", result) < 0) {
                fprintf(stderr, "[SERWER-BŁĄD] Blad formatowania odpowiedzi.\n");
                continue;
            }
            printf("[SERWER] Obliczono: %.2f %c %.2f = %.2f\n", num1, op, num2, result);
        } else {
            snprintf(response, MAX_MSG_SIZE, "Bledna operacja lub dzielenie przez zero.");
            printf("[SERWER] Odrzucono nieprawidlowe wyrazenie (blad matematyczny).\n");
        }

        // Przygotowanie nazwy kolejki klienta
        char client_queue_name[64];
        if (snprintf(client_queue_name, sizeof(client_queue_name), "/%d", client_pid) < 0) {
            fprintf(stderr, "[SERWER-BŁĄD] Blad budowania nazwy kolejki klienta.\n");
            continue;
        }
        
        // Obsługa błędów wysyłania (NIE KRYTYCZNE dla serwera)
        mqd_t client_mq = my_mq_open(client_queue_name, O_WRONLY);
        if (client_mq == 0) {
            fprintf(stderr, "[SERWER-OSTRZEŻENIE] Klient %s zniknal (nie mozna otworzyc kolejki).\n\n", client_queue_name);
            continue;
        }

        if (my_mq_send(client_mq, response, strlen(response) + 1, 0) == 0) {
            fprintf(stderr, "[SERWER-OSTRZEŻENIE] Nie udalo sie wyslac odpowiedzi do %s.\n", client_queue_name);
        } else {
            printf("[SERWER] Odeslano wynik do kolejki klienta %s\n", client_queue_name);
        }
        
        my_mq_close(client_mq); 
        printf("\n");
    }
    return 0;
}