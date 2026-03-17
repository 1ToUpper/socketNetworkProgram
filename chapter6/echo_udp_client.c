/*
 * @title 编写UDP回声客户端
 * @user zys
 * @date 2026/3/12
 * @details 
 * 1.服务器将收到的数据发回
 * @using ./[obj] [ip] [port]
 */
#include "header.h"

int main(int argc, char* argv[])
{
    int sock;
    char message[MAX_SIZE+1];
    int str_len;
    socklen_t adr_sz;
    struct sockaddr_in serv_stru, from_stru;
    if(argc != 3)
    {
        printf("Usage: %s <ip> <port>\n", argv[0]);
        exit(1);
    }
    sock = socket(PF_INET, SOCK_DGRAM, 0);
    if(sock == -1)
    {
        handle_err("socket() error");
    }

    memset(&serv_stru, 0, sizeof(serv_stru));
    serv_stru.sin_family = AF_INET;
    serv_stru.sin_addr.s_addr = inet_addr(argv[1]);
    serv_stru.sin_port = ntohs(atoi(argv[2]));

    while(1)
    {
        fputs("Insert message(q to quit): ", stdout);
        fgets(message, sizeof(message), stdin);
        if(!strcmp(message, "q\n") || !strcmp(message, "Q\n"))
        {
            break;
        }

        sendto(sock, message, strlen(message), 0, (struct sockaddr*)&serv_stru, sizeof(serv_stru));
        adr_sz = sizeof(from_stru);
        str_len = recvfrom(sock, message, MAX_SIZE, 0, (struct sockaddr*)&from_stru, &adr_sz);
        message[str_len] = 0;
        printf("Message from server: %s\n", message);
    }
    close(sock);
    return 0;
}