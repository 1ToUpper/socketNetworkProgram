/*
 * @title 编写UDP客户端测试数据边界
 * @user zys
 * @date 2026/3/17
 * @details 
 * 1.UDP中调用I/O函数的次数非常重要
 * 2.
 * @using ./[obj] [ip] [port]
 */
#include "header.h"

int main(int argc, char* argv[])
{
    int sock;
    char msg1[] = "Hi!";
    char msg2[] = "I'm another UDP host.";
    char msg3[] = "Nice to meet you!";
    struct sockaddr_in you_addr;
    socklen_t adr_sz;
    int str_len;

    if(argc != 3)
    {
        printf("Usage : %s <ip> <port> \n", argv[0]);
        exit(1);
    }

    if(-1 == (sock = socket(PF_INET, SOCK_DGRAM, 0)))
    {
        handle_err("socket err -1.");
    }

    memset(&you_addr, 0, sizeof(you_addr));
    you_addr.sin_family = PF_INET;
    you_addr.sin_addr.s_addr = inet_addr(argv[1]);
    you_addr.sin_port = htons(atoi(argv[2]));

    sendto(sock, msg1, sizeof(msg1), 0, (struct sockaddr*)&you_addr, sizeof(you_addr));
    sendto(sock, msg2, sizeof(msg2), 0, (struct sockaddr*)&you_addr, sizeof(you_addr));
    sendto(sock, msg3, sizeof(msg3), 0, (struct sockaddr*)&you_addr, sizeof(you_addr));
    close(sock);
    return 0;
}