#ifndef MSG_Q_H
#define MSG_Q_H

#include <mqueue.h>

// Makro do twardej weryfikacji błędów (kończy program, używane dla krytycznych operacji)
#define CheckError(cond, msg) \
    do { \
        if (!(cond)) { \
            perror(msg); \
            exit(EXIT_FAILURE); \
        } \
    } while (0)

// Deklaracje funkcji "opakowujących"
mqd_t my_mq_create(const char *name, struct mq_attr *attr);
mqd_t my_mq_open(const char *name, int oflag);
int my_mq_close(mqd_t mqdes);
int my_mq_unlink(const char *name);
int my_mq_send(mqd_t mqdes, const char *msg_ptr, size_t msg_len, unsigned int msg_prio);
int my_mq_receive(mqd_t mqdes, char *msg_ptr, size_t msg_len, unsigned int *msg_prio);
int my_mq_getattr(mqd_t mqdes, struct mq_attr *mqstat);

#endif