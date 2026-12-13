#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <pthread.h>

#define BUF_SIZE 100
#define NORMAL_SIZE 40
#define MYPORT 4444

void *send_msg(void *arg);
void *recv_msg(void *arg);
void error_handling(char *msg);

char name[NORMAL_SIZE] = "[DEFAULT]"; // 사용자 이름 태그
char msg[BUF_SIZE];

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in serv_addr;
    pthread_t snd_thread, rcv_thread;
    void *thread_return;

    // 실행 인자 확인 (<실행파일> <서버IP> <닉네임>)
    if (argc != 3) {
        printf("Usage: %s <ip> <name>\n", argv[0]);
        exit(1);
    }

    // [닉네임/IP] 말머리 설정
    sprintf(name, "[%s/%s]", argv[2], argv[1]);

    // 소켓 생성 및 서버 접속
    sock = socket(PF_INET, SOCK_STREAM, 0);
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(MYPORT);

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1)
        error_handling("connect() error");

    printf("chatting Start!!!\n");

    // 키보드 입력 전송 쓰레드와 서버 메시지 수신 쓰레드를 동시에 실행
    pthread_create(&snd_thread, NULL, send_msg, (void *)&sock);
    pthread_create(&rcv_thread, NULL, recv_msg, (void *)&sock);

    // 두 쓰레드가 종료될 때까지 대기
    pthread_join(snd_thread, &thread_return);
    pthread_join(rcv_thread, &thread_return);

    close(sock);
    return 0;
}

// 키보드 입력을 받아 서버로 전송하는 쓰레드
void *send_msg(void *arg) {
    int sock = *((int *)arg);
    char name_msg[NORMAL_SIZE + BUF_SIZE];
    char myInfo[BUF_SIZE];

    // 최초 접속 시 입장 알림 메시지 전송
    sprintf(myInfo, "%s join.\n", name);
    write(sock, myInfo, strlen(myInfo));

    while (1) {
        if (fgets(msg, BUF_SIZE, stdin) == NULL) break;
        // 말머리와 입력 메시지를 합쳐서 서버로 전송
        sprintf(name_msg, "%s %s", name, msg);
        write(sock, name_msg, strlen(name_msg));
    }
    return NULL;
}

// 서버로부터 다른 사람들의 채팅 메시지를 수신해 화면에 출력하는 쓰레드
void *recv_msg(void *arg) {
    int sock = *((int *)arg);
    char name_msg[NORMAL_SIZE + BUF_SIZE];
    int str_len;

    while (1) {
        str_len = read(sock, name_msg, NORMAL_SIZE + BUF_SIZE - 1);
        if (str_len <= 0)
            return (void *)-1;
        name_msg[str_len] = 0;      // 문자열 끝 널 문자 추가
        fputs(name_msg, stdout);    // 터미널에 출력
    }
    return NULL;
}

void error_handling(char *msg) {
    fputs(msg, stderr);
    fputc('\n', stderr);
    exit(1);
}