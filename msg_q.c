#include "msg_q.h"
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>

// Każda funkcja zwraca 0 (fałsz) w przypadku błędu, ułatwiając obsługę w programach
mqd_t my_mq_create(const char *name, struct mq_attr *attr) {
    mqd_t mqd = mq_open(name, O_CREAT | O_EXCL | O_RDWR, 0666, attr);
    if (mqd == (mqd_t)-1) {
        perror("Blad w mq_open (create)");
        return 0; 
    }
    return mqd;
}

mqd_t my_mq_open(const char *name, int oflag) {
    mqd_t mqd = mq_open(name, oflag);
    if (mqd == (mqd_t)-1) {
        perror("Blad w mq_open (open)");
        return 0;
    }
    return mqd;
}

int my_mq_close(mqd_t mqdes) {
    if (mq_close(mqdes) == -1) {
        perror("Blad w mq_close");
        return 0;
    }
    return 1;
}

int my_mq_unlink(const char *name) {
    if (mq_unlink(name) == -1) {
        perror("Blad w mq_unlink");
        return 0;
    }
    return 1;
}

int my_mq_send(mqd_t mqdes, const char *msg_ptr, size_t msg_len, unsigned int msg_prio) {
    if (mq_send(mqdes, msg_ptr, msg_len, msg_prio) == -1) {
        perror("Blad w mq_send");
        return 0;
    }
    return 1;
}

int my_mq_receive(mqd_t mqdes, char *msg_ptr, size_t msg_len, unsigned int *msg_prio) {
    ssize_t bytes_read = mq_receive(mqdes, msg_ptr, msg_len, msg_prio);
    if (bytes_read == -1) {
        perror("Blad w mq_receive");
        return 0;
    }
    return 1;
}

int my_mq_getattr(mqd_t mqdes, struct mq_attr *mqstat) {
    if (mq_getattr(mqdes, mqstat) == -1) {
        perror("Blad w mq_getattr");
        return 0;
    }
    return 1;
}