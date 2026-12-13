/* 쓰레드 인자 전달 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

#define NUM_THREADS 3

void *hello_thread(void *arg)
{
    printf("Thread %ld: Hello, World!\n", (long)(intptr_t)arg);
    return arg;
}

int main(void)
{
    pthread_t tid[NUM_THREADS];
    int i, status;

    for (i = 0; i < NUM_THREADS; i++) {
        status = pthread_create(&tid[i], NULL, hello_thread, (void *)(intptr_t)i);
        if (status != 0) {
            fprintf(stderr, "Create thread %d: %d\n", i, status);
            exit(1);
        }
    }
    pthread_exit(NULL);
}
