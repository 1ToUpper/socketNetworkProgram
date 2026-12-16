/*
    IP地址和域名转换函数
    gethostbyname()和gethostbyaddr()函数
    gethostbyname()函数用于将域名转换为IP地址
    gethostbyaddr()函数用于将IP地址转换为域名
*/

#include "header.h"

bool getHostByName(char* host)
{
    struct hostent* hostinfo;
    struct in_addr addr;

    hostinfo = gethostbyname(host);
    if(!hostinfo)
    {
        error_handling("gethost... error");
        return false;
    }
    printf("Official name: %s\n", hostinfo->h_name);
    for(int i = 0; hostinfo->h_aliases[i]; i++)
        printf("Aliases %d: %s\n", i + 1, hostinfo->h_aliases[i]);
    printf("Address type: %s\n", (hostinfo->h_addrtype == AF_INET) ? "AF_INET" : "AF_INET6");
    for(int i = 0; hostinfo->h_addr_list[i]; i++)
    {
        memcpy(&addr, hostinfo->h_addr_list[i], sizeof(addr));
        printf("IP addr %d: %s\n", i + 1, inet_ntoa(addr));
    }
    return true;
}

bool getHostByAddr(char* ip)
{
    struct hostent* hostinfo;
    struct sockaddr_in addr;

    memset(&addr, 0, sizeof(addr));
    addr.sin_addr.s_addr = inet_addr(ip);
    hostinfo = gethostbyaddr((char*)&addr.sin_addr, 4, AF_INET);
    if(!hostinfo)
    {
        error_handling("gethost... error");
        return false;
    }  
    printf("Official name: %s\n", hostinfo->h_name);
    for(int i = 0; hostinfo->h_aliases[i]; i++)
        printf("Aliases %d: %s\n", i + 1, hostinfo->h_aliases[i]);  
    printf("Address type: %s\n", (hostinfo->h_addrtype == AF_INET) ? "AF_INET" : "AF_INET6");
    for(int i = 0; hostinfo->h_addr_list[i]; i++)
        printf("IP addr %d: %s\n", i + 1, inet_ntoa(*(struct in_addr*)hostinfo->h_addr_list[i]));
    return true;
}

int main(int argc, char* argv[])
{
    if(argc != 2)
    {
        printf("Usage : %s <IP/Domain>\n", argv[0]);
        exit(1);
    }
    if(!getHostByName(argv[1]))
    {
        if(!getHostByAddr(argv[1]))
        {
            error_handling("gethost... error");
        }
    }
    return 0;
}