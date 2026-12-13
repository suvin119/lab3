#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

void *join_thread(void *arg)
{
    pthread_exit(arg); 
}

int main(int argc, char *argv[])
{
    pthread_t tid;
    int arg, status;
    void *result;

    if (argc < 2) {
        fprintf(stderr, "Usage: join_thread <number>\n");
        exit(1);
    }
    arg = atoi(argv[1]);

    status = pthread_create(&tid, NULL, join_thread, (void *)(intptr_t)arg);
    if (status != 0) {
        fprintf(stderr, "Create thread: %d\n", status);
        exit(1);
    }
    status = pthread_join(tid, &result);
    if (status != 0) {
        fprintf(stderr, "Join thread: %d\n", status);
        exit(1);
    }
    return (int)(intptr_t)result;
}
