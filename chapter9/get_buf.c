/*
    设置输入缓冲区 SO_RCVBUF
    设置输出缓冲区 SO_SNDBUF
    tip: 内核不一定会按照用户设置的缓冲区大小来设置，内核会根据系统资源和网络情况来调整缓冲区大小
*/

#include "../header.h"

int main(int argc, char** argv)
{
    int sock;
    int snd_buf, rcv_buf, state;
    const int set_snd_buf = 1024*3;
    const int set_rcv_buf = 1024*3;
    socklen_t len;

    sock=socket(PF_INET, SOCK_STREAM, 0);
    state=setsockopt(sock, SOL_SOCKET, SO_RCVBUF, (void*)&set_snd_buf, sizeof(set_snd_buf));
    if(state)
    {
        error_handling("setsockopt() error");
    }
    state=setsockopt(sock, SOL_SOCKET, SO_SNDBUF, (void*)&set_rcv_buf, sizeof(set_rcv_buf));
    if(state)
    {
        error_handling("setsockopt() error");
    }
    len=sizeof(snd_buf);
    state=getsockopt(sock, SOL_SOCKET, SO_SNDBUF, (void*)&snd_buf, &len);
    if(state)
    {
        error_handling("getsockopt() error");
    }
    state=getsockopt(sock, SOL_SOCKET, SO_RCVBUF, (void*)&rcv_buf, &len);
    if(state)
    {
        error_handling("getsockopt() error");
    }
    printf("Input buffer size: %d \n", snd_buf);
    printf("OutPut buffer size: %d \n", rcv_buf);
    return 0;
}