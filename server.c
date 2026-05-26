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
    printf("\n[SERVER] Zamykanie i usuwanie kolejki serwera...\n");
    my_mq_close(server_mq);
    my_mq_unlink(SERVER_QUEUE_NAME);
}

void sigint_handler(int sig) {
    exit(EXIT_SUCCESS); // This will trigger atexit(cleanup) [cite: 515]
}

int main(void) {
    atexit(cleanup); // [cite: 515]
    signal(SIGINT, sigint_handler); // [cite: 515]
    srand(time(NULL) ^ getpid());

    struct mq_attr attr;
    attr.mq_flags = 0;
    attr.mq_maxmsg = MAX_MSGS;
    attr.mq_msgsize = MAX_MSG_SIZE;
    attr.mq_curmsgs = 0;

    // Create server queue [cite: 506]
    server_mq = my_mq_create(SERVER_QUEUE_NAME, &attr);
    CheckError(server_mq != 0, "Blad tworzenia kolejki serwera");

    // Print attributes
    struct mq_attr current_attr;
    CheckError(my_mq_getattr(server_mq, &current_attr) != 0, "Blad getattr");
    printf("[SERVER] Kolejka gotowa. Nazwa: %s, Deskryptor: %d\n", SERVER_QUEUE_NAME, (int)server_mq);
    printf("         Max msg: %ld, Max size: %ld\n\n", current_attr.mq_maxmsg, current_attr.mq_msgsize);

    char buffer[MAX_MSG_SIZE];
    
    // Infinite loop [cite: 512]
    while (1) {
        printf("[SERVER] Oczekuje na zadania...\n");
        CheckError(my_mq_receive(server_mq, buffer, MAX_MSG_SIZE, NULL) != 0, "Blad odbioru");

        // Random sleep
        int sleep_time = rand() % 3 + 1;
        printf("[SERVER] Otrzymano komunikat: '%s'. Przetwarzam (%ds)...\n", buffer, sleep_time);
        sleep(sleep_time);

        pid_t client_pid;
        float num1, num2, result = 0.0;
        char op;
        
        // Parse message: "PID num1 op num2" [cite: 510, 513, 514]
        if (sscanf(buffer, "%d %f %c %f", &client_pid, &num1, &op, &num2) != 4) {
            fprintf(stderr, "[SERVER] Blad formatu komunikatu.\n");
            continue;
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

        // Prepare response
        char response[MAX_MSG_SIZE];
        if (valid_op) {
            snprintf(response, MAX_MSG_SIZE, "Wynik: %.2f", result); // [cite: 514]
            printf("[SERVER] Obliczono %f %c %f = %.2f\n", num1, op, num2, result);
        } else {
            snprintf(response, MAX_MSG_SIZE, "Bledna operacja lub dzielenie przez zero.");
            printf("[SERVER] Odrzucono nieprawidlowe wyrazenie.\n");
        }

        // Open client queue and send [cite: 513, 514]
        char client_queue_name[64];
        snprintf(client_queue_name, sizeof(client_queue_name), "/%d", client_pid); // [cite: 513]
        
        mqd_t client_mq = my_mq_open(client_queue_name, O_WRONLY); // [cite: 513]
        if (client_mq != 0) {
            CheckError(my_mq_send(client_mq, response, strlen(response) + 1, 0) != 0, "Blad wysylania do klienta");
            my_mq_close(client_mq); // [cite: 514]
            printf("[SERVER] Odeslano wynik do kolejki %s\n\n", client_queue_name);
        } else {
            printf("[SERVER] Nie udalo sie otworzyc kolejki klienta %s\n\n", client_queue_name);
        }
    }
    return 0;
}