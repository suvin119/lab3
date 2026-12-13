#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

void *cancel_thread(void *arg)
{
    int i, state;

    for (i = 0;; i++) {
        pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &state);
        printf("Thread: cancel state disabled\n");
        sleep(1);  // 취소 요청 보류
        pthread_setcancelstate(state, &state);
        printf("Thread: cancel state restored\n");
        if (i % 5 == 0)
            pthread_testcancel(); // 취소 지점
    }
    return arg;
}

int main(int argc, char *argv[])
{
    pthread_t tid;
    int status;
    void *result;

    if (argc < 2) {
        fprintf(stderr, "Usage: cancel_thread time(sec)\n");
        exit(1);
    }
    status = pthread_create(&tid, NULL, cancel_thread, NULL);
    if (status != 0) {
        fprintf(stderr, "Create thread: %d\n", status);
        exit(1);
    }
    sleep(atoi(argv[1]));

    status = pthread_cancel(tid);
    if (status != 0) {
        fprintf(stderr, "Cancel thread: %d\n", status);
        exit(1);
    }
    status = pthread_join(tid, &result);
    if (status != 0) {
        fprintf(stderr, "Join thread: %d\n", status);
        exit(1);
    }
    if (result == PTHREAD_CANCELED)
        printf("Main: thread was canceled\n");
    return 0;
}
