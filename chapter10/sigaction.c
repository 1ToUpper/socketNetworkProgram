/*
    sigaction函数与signal函数的区别：
        1. sigaction函数提供了更强大的信号处理功能，可以设置更多的信号处理选项
        2. sigaction函数可以同时设置信号处理函数和信号屏蔽字，而signal函数只能设置信号处理函数
        3. sigaction函数可以获取原来的信号处理函数和信号屏蔽字，而signal函数只能获取原来的信号处理函数
    sigaction函数的使用：
        1. 定义一个sigaction结构体变量，用于设置新的信号处理函数和信号屏蔽字
        2. 使用sigaction函数设置信号处理函数和信号屏蔽字
        3. 使用sigaction函数获取原来的信号处理函数和信号屏蔽字
    sigaction函数的返回值：
        1. 成功返回0，失败返回-1，并设置errno
    sigaction函数的参数：
        1. signum：要设置信号处理函数的信号编号
        2. act：指向sigaction结构体的指针，用于设置新的信号处理函数和信号屏蔽字
        3. oldact：指向sigaction结构体的指针，用于获取原来的信号处理函数和信号屏蔽字
    sigaction结构体的成员：
        1. sa_handler：指向信号处理函数的指针
        2. sa_mask：信号屏蔽字，用于指定在信号处理函数执行期间要屏蔽的信号
        3. sa_flags：用于指定信号处理函数的行为，可以设置多个标志位
        4. sa_restorer：用于指定信号处理函数执行完毕后要恢复的信号处理函数，一般不需要设置
*/

#include "../header.h"

void timeout(int sig)
{
    if(sig == SIGALRM)
    {
        puts("Time Out!");
    }
    alarm(2);
}

int main(int argc, char** argv)
{
    int i;
    struct sigaction act;
    act.sa_handler = timeout;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;
    sigaction(SIGALRM, &act, 0);

    alarm(2);

    for(int i = 0; i < 3;i++)
    {
        puts("wait...");
        sleep(100);
    }
    return 0;
}