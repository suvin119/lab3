#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/wait.h>

#define BUF_SIZE 1024
#define SMALL_BUF 100
#define PORT 8080 

void error_handling(const char *message);
void handle_request(int clnt_sock);
void send_data(FILE *fp, const char *content_type, const char *filename);
void execute_cgi(int clnt_sock, const char *method, const char *query);

int main() {
    int serv_sock, clnt_sock;
    struct sockaddr_in serv_addr, clnt_addr;
    socklen_t clnt_addr_size;

    // TCP 서버 소켓 생성
    serv_sock = socket(PF_INET, SOCK_STREAM, 0);
    if (serv_sock == -1)
        error_handling("socket() error");

    // 포트(8080) 및 IP 바인딩
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(serv_sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1)
        error_handling("bind() error");
    if (listen(serv_sock, 5) == -1)
        error_handling("listen() error");

    printf("Server is running on port %d...\n", PORT);

    while (1) {
        clnt_addr_size = sizeof(clnt_addr);
        // 클라이언트의 HTTP 요청 수락
        clnt_sock = accept(serv_sock, (struct sockaddr *)&clnt_addr, &clnt_addr_size);
        if (clnt_sock == -1) {
            perror("accept() error");
            continue;
        }
        // HTTP 요청 분석 및 응답 처리
        handle_request(clnt_sock);
        close(clnt_sock);
    }
    close(serv_sock);
    return 0;
}

// HTTP 요청 라인과 헤더를 파싱해 GET / POST 분기 처리
void handle_request(int clnt_sock) {
    char req_line[SMALL_BUF];
    char method[10], path[SMALL_BUF], protocol[10];

    // 소켓 디스크립터를 표준 입출력 파일 스트림으로 변환
    FILE *clnt_read = fdopen(clnt_sock, "r");
    FILE *clnt_write = fdopen(dup(clnt_sock), "w"); 

    // 첫 번째 줄 읽기
    if (fgets(req_line, SMALL_BUF, clnt_read) == NULL) {
        fclose(clnt_read);
        fclose(clnt_write);
        return;
    }

    // 공백 기준으로 메소드, 요청 경로, 프로토콜 분리
    sscanf(req_line, "%s %s %s", method, path, protocol);

    if (strcmp(method, "GET") == 0) {
        // 루트 경로 요청 시 기본 파일인 index.html로 연결
        if (strcmp(path, "/") == 0)
            strcpy(path, "/index.html");
        // 파일명으로 html 응답 전송
        send_data(clnt_write, "text/html", path + 1);
    } else if (strcmp(method, "POST") == 0) {
        char content[BUF_SIZE] = {0};
        // 빈 줄이 나올 때까지 http 헤더 부분을 건너뜀
        while (fgets(req_line, SMALL_BUF, clnt_read) && strcmp(req_line, "\r\n") != 0);
        // 헤더 뒤에 오는 post 본문 데이터 읽기
        int n = fread(content, 1, BUF_SIZE - 1, clnt_read);
        content[n] = '\0';
        // 출력 함수로 전달
        execute_cgi(clnt_sock, method, content);
    } else {
        fprintf(clnt_write, "HTTP/1.1 405 Method Not Allowed\r\n\r\n");
    }

    fflush(clnt_write);
    fclose(clnt_read);
    fclose(clnt_write);
}

void send_data(FILE *fp, const char *content_type, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(fp, "HTTP/1.1 404 Not Found\r\n\r\n");
        fprintf(fp, "<html><body><h1>404 Not Found</h1></body></html>");
        return;
    }

    fprintf(fp, "HTTP/1.1 200 OK\r\n");
    fprintf(fp, "Content-Type: %s\r\n\r\n", content_type);

    // HTML 파일 내용을 한 줄씩 읽어 클라이언트에 전송
    char buf[BUF_SIZE];
    while (fgets(buf, BUF_SIZE, file) != NULL)
        fputs(buf, fp);

    fclose(file);
}

void execute_cgi(int clnt_sock, const char *method, const char *query) {
    pid_t pid = fork();

    if (pid == 0) {
        FILE *fp = fdopen(dup(clnt_sock), "w");

        fprintf(fp, "HTTP/1.1 200 OK\r\n");
        fprintf(fp, "Content-Type: text/html\r\n\r\n");
        fprintf(fp, "<html><body>");
        fprintf(fp, "<h1>CGI Program Output</h1>");
        fprintf(fp, "<p>Method: %s</p>", method);
        fprintf(fp, "<p>Query: %s</p>", query);
        fprintf(fp, "</body></html>");
        fflush(fp);
        fclose(fp);
        exit(0);
    }
    else if (pid > 0) {
        waitpid(pid, NULL, 0);
    }
}

void error_handling(const char *message) {
    perror(message);
    exit(1);
}