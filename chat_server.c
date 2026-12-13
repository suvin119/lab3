#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>
#include <time.h>

#define BUF_SIZE 100
#define MYPORT 4444
#define MAX_CLNT 100

void *handle_clnt(void *arg);
void send_msg(char *msg, int len);
void error_handling(char *msg);

int clnt_cnt = 0; 
int clnt_socks[MAX_CLNT];
pthread_mutex_t mutx; 

int main(int argc, char *argv[]) {
    int serv_sock, clnt_sock;
    struct sockaddr_in serv_adr, clnt_adr;
    socklen_t clnt_adr_sz;
    pthread_t t_id;
    struct tm *t;
    time_t timer;

    // 뮤텍스 초기화 및 서버 소켓 생성
    pthread_mutex_init(&mutx, NULL);
    serv_sock = socket(PF_INET, SOCK_STREAM, 0);

    // 서버 주소 설정 및 바인딩
    memset(&serv_adr, 0, sizeof(serv_adr));
    serv_adr.sin_family = AF_INET;
    serv_adr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_adr.sin_port = htons(MYPORT);

    if (bind(serv_sock, (struct sockaddr *)&serv_adr, sizeof(serv_adr)) == -1)
        error_handling("bind() error");
    if (listen(serv_sock, 5) == -1)
        error_handling("listen() error");

    printf("Server start!!\n");

    while (1) {
        clnt_adr_sz = sizeof(clnt_adr);
        // 새 클라이언트 연결 수락
        clnt_sock = accept(serv_sock, (struct sockaddr *)&clnt_adr, &clnt_adr_sz);

        // 클라이언트 목록 배열에 새 소켓 추가
        pthread_mutex_lock(&mutx);
        clnt_socks[clnt_cnt++] = clnt_sock;
        pthread_mutex_unlock(&mutx);

        // 해당 클라이언트를 전담 처리할 쓰레드 생성 및 분리
        pthread_create(&t_id, NULL, handle_clnt, (void *)&clnt_sock);
        pthread_detach(t_id); // 쓰레드 종료 시 자원 자동 회수

        // 접속 시간 및 현재 인원 로그 출력
        timer = time(NULL);
        t = localtime(&timer);
        printf("Connected client IP: %s (%d-%d-%d %d:%d)\n",
               inet_ntoa(clnt_adr.sin_addr),
               t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min);
        printf("chatter (%d/100)\n", clnt_cnt);
    }
    close(serv_sock);
    return 0;
}

// 개별 클라이언트로부터 메시지를 받아 전체에게 전송하는 쓰레드 함수
void *handle_clnt(void *arg) {
    int clnt_sock = *((int *)arg);
    int str_len = 0, i;
    char msg[BUF_SIZE];

    // 클라이언트가 연결을 끊을 때까지(read == 0) 메시지 수신 후 방송
    while ((str_len = read(clnt_sock, msg, sizeof(msg))) != 0)
        send_msg(msg, str_len);

    // 연결 종료된 클라이언트를 배열에서 제거 (임계 영역)
    pthread_mutex_lock(&mutx);
    for (i = 0; i < clnt_cnt; i++) {
        if (clnt_sock == clnt_socks[i]) {
            // 뒤쪽 요소들을 한 칸씩 앞으로 당김
            while (i < clnt_cnt - 1) {
                clnt_socks[i] = clnt_socks[i + 1];
                i++;
            }
            break;
        }
    }
    clnt_cnt--;
    pthread_mutex_unlock(&mutx);

    close(clnt_sock);
    return NULL;
}

// 접속해 있는 모든 클라이언트에게 메시지 전송
void send_msg(char *msg, int len) {
    pthread_mutex_lock(&mutx);
    for (int i = 0; i < clnt_cnt; i++)
        write(clnt_socks[i], msg, len);
    pthread_mutex_unlock(&mutx);
}

void error_handling(char *msg) {
    fputs(msg, stderr);
    fputc('\n', stderr);
    exit(1);
}