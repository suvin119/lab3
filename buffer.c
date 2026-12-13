#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFFER_SIZE 5

static int buffer[BUFFER_SIZE];
static int count = 0, in = 0, out = 0;
pthread_mutex_t mutex;
sem_t empty;
sem_t full;

void *producer(void *arg) {
    int producer_id = *(int *)arg;
    while (1) {
        int item = rand() % 100 + 1;
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);

        buffer[in] = item;
        in = (in + 1) % BUFFER_SIZE;
        count++;
        printf("[Producer %d] Produced: %d | Buffer Size: %d\n", producer_id, item, count);

        pthread_mutex_unlock(&mutex);
        sem_post(&full);
        sleep(rand() % 2 + 1);
    }
    return NULL;
}

void *consumer(void *arg) {
    int consumer_id = *(int *)arg;
    while (1) {
        sem_wait(&full);
        pthread_mutex_lock(&mutex);

        int item = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        count--;
        printf("[Consumer %d] Consumed: %d | Buffer Size: %d\n", consumer_id, item, count);

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);
        sleep(rand() % 3 + 1);
    }
    return NULL;
}

int main() {
    pthread_t producers[3];
    pthread_t consumers[2];
    int producer_ids[3] = {0, 1, 2};
    int consumer_ids[2] = {0, 1};

    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);

    for (int i = 0; i < 3; i++)
        pthread_create(&producers[i], NULL, producer, &producer_ids[i]);
    for (int i = 0; i < 2; i++)
        pthread_create(&consumers[i], NULL, consumer, &consumer_ids[i]);

    for (int i = 0; i < 3; i++)
        pthread_join(producers[i], NULL);
    for (int i = 0; i < 2; i++)
        pthread_join(consumers[i], NULL);

    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}