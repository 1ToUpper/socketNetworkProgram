/*
    Reuse Address Server
    四次挥手的过程中，服务端发出FIN后，客户端会发送ACK确认，服务端收到ACK后进入TIME_WAIT状态，等待一段时间后才会真正关闭连接。
    在此期间，如果客户端没有收到服务端的ACK确认，可能会再次发送FIN请求，导致服务端再次进入TIME_WAIT状态。
    如果服务端再次启动并尝试绑定相同的端口，可能会遇到“Address already in use”的错误。
    为了解决这个问题，可以在创建套接字时设置SO_REUSEADDR选项，使得服务端可以在TIME_WAIT状态下重新绑定端口。
*/
#include "../header.h"

#define TRUE 1
#define FALSE 0

int main(int argc, char** argv)
{
    int ser_sock, clnt_sock;
    char message[30];
    int option, str_len;
    socklen_t optlen, clnt_adr_sz;
    struct sockaddr_in serv_addr, clnt_addr;
    if(argc != 2)
    {
        printf("Usage : %s <port>\n", argv[0]);
        exit(1);
    }

    ser_sock = socket(PF_INET, SOCK_STREAM, 0);
    if(ser_sock == -1)
    {
        error_handling("socket() error");
    }
    //设置SO_REUSEADDR套接字选项
    optlen = sizeof(option);
    option = TRUE;
    setsockopt(ser_sock, SOL_SOCKET, SO_REUSEADDR, (void*)&option, optlen);

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(atoi(argv[1]));

    if(bind(ser_sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)))
    {
        error_handling("bind() error");
    }
    if(listen(ser_sock, 5) == -1)
    {
        error_handling("listen() error");    
    }
    clnt_adr_sz = sizeof(clnt_addr);
    clnt_sock = accept(ser_sock, (struct sockaddr*)&clnt_addr, &clnt_adr_sz);
    while((str_len = read(clnt_sock,message,sizeof(message))) != 0)
    {
        write(clnt_sock, message, str_len);
        write(1, message, str_len);
    }
    close(clnt_sock);
    close(ser_sock);
    return 0;
}
