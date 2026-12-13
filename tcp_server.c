#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MYPORT 3490  
#define BACKLOG 10 
#define MAXBUF 100 

int main() {
    int ssock, csock; // ssock: 서버 소켓, csock: 클라이언트 소켓
    struct sockaddr_in serv_addr, clnt_addr;
    char buf[MAXBUF];
    socklen_t sin_size;

    // 서버 소켓 생성 (IPv4, TCP 스트림 방식)
    if ((ssock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    // 서버 주소 구조체 초기화 및 IP/포트 할당
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;                
    serv_addr.sin_port = htons(MYPORT);       
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // 소켓에 IP와 포트 번호 바인딩
    if (bind(ssock, (struct sockaddr *)&serv_addr, sizeof(struct sockaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    // 클라이언트 연결 요청 대기 상태로 전환
    if (listen(ssock, BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        sin_size = sizeof(struct sockaddr_in);
        // 클라이언트의 연결 요청 수락 (연결될 때까지 대기 후 새 소켓 반환)
        if ((csock = accept(ssock, (struct sockaddr *)&clnt_addr, &sin_size)) == -1) {
            perror("accept");
            continue;
        }
        printf("server: got connection from %s\n", inet_ntoa(clnt_addr.sin_addr));

        // 클라이언트로부터 데이터 수신
        memset(buf, 0, MAXBUF);
        if (recv(csock, buf, MAXBUF, 0) == -1) {
            perror("recv");
            close(csock);
            exit(0);
        }

        // 수신한 데이터를 그대로 클라이언트에게 다시 전송(Echo)
        if (send(csock, buf, strlen(buf), 0) == -1) {
            perror("send");
            close(csock);
            exit(0);
        }

        // 클라이언트 소켓 종료
        close(csock);
    }
    return 0;
}