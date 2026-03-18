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
    char message[MAX_SIZE];
    struct sockaddr_in my_addr, you_addr;
    socklen_t adr_sz;
    int str_len;

    if(argc != 2)
    {
        printf("Usage : %s <port> \n", argv[0]);
        exit(1);
    }

    if(-1 == (sock = socket(PF_INET, SOCK_DGRAM, 0)))
    {
        handle_err("socket err -1.");
    }
    
    memset(&my_addr, 0, sizeof(my_addr));
    my_addr.sin_family = AF_INET;
    my_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    my_addr.sin_port = htons(atoi(argv[1]));

    if(bind(sock, (struct sockaddr*)&my_addr, sizeof(my_addr)) == -1)
    {
        handle_err("bind error -1.");
    }

    for(int i = 0; i < 3; i++)
    {
        sleep(3);
        adr_sz = sizeof(you_addr);
        str_len = recvfrom(sock, message, MAX_SIZE, 0, (struct sockaddr*)&you_addr, &adr_sz);
        printf("Message %d: %s \n", i+1, message);
    }
    close(sock);
    return 0;
}
