/*
 * @title 编写UDP回声服务端
 * @user zys
 * @date 2026/3/12
 * @details 
 * 1.服务器将收到的数据发回
 * @using ./[obj] [port]
 */

#include "header.h"

int main(int argc, char* argv[])
{
    int serv_sock;
    char message[MAX_SIZE];
    int str_len;
    socklen_t clnt_adr_sz;
    struct sockaddr_in serv_stru, clnt_stru;
    if(argc != 2)
    {
        printf("Usage: %s <port>\n", argv[0]);
        exit(1);
    }
    if((serv_sock = socket(PF_INET, SOCK_DGRAM, 0)) == -1)
    {
        handle_err("socket error!");
    }
    memset(&serv_stru, 0, sizeof(serv_stru));
    serv_stru.sin_family = AF_INET;
    serv_stru.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_stru.sin_port = htons(atoi(argv[1]));
    if(-1 == bind(serv_sock, (struct sockaddr*)&serv_stru, sizeof(serv_stru)))
    {
        handle_err("bind error!");
    }
    clnt_adr_sz = sizeof(clnt_stru);
    while(1)
    {
        str_len = recvfrom(serv_sock, message, MAX_SIZE, 0, 
            (struct sockaddr*)&clnt_stru, &clnt_adr_sz);
        printf("client ip:%s, port:%d\n", inet_ntoa(clnt_stru.sin_addr), ntohs(clnt_stru.sin_port));
        sendto(serv_sock, message, str_len, 0, (struct sockaddr*)&clnt_stru, clnt_adr_sz);
    }
    close(serv_sock);
    return 0;
}