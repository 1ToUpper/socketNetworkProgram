/*
    信号与signal函数：void (*signal(int, void (*)(int)))(int)
        信号是进程间通信的一种方式，signal函数用于设置信号的处理函数
        返回值是一个函数指针，指向原来的信号处理函数    
        SIGALRM：定时器信号，进程在指定时间后收到该信号
        SIGINT：中断信号，通常由用户按下Ctrl+C产生
        SIGCHLD：子进程终止信号，父进程在子进程终止时收到该信号
*/

#include "../header.h"

void timeout(int sig)
{
    if(sig == SIGALRM)
    {
        puts("Time out!");
    }
    alarm(2);
}

void keycontrol(int sig)
{
    if(sig == SIGINT)
    {
        puts("CTRL+C pressed");
    }
}

int main(int argc, char** argv)
{
    int i;
    signal(SIGALRM, timeout);
    signal(SIGINT, keycontrol);
    alarm(2);

    for(int i = 0; i < 3; i++)
    {
        puts("wait...");
        sleep(100);
    }
    return 0;
}

/*
    运行结果分析：
        1. 程序运行后，每隔2秒钟会输出一次"Time out!"，表示定时器信号被触发
        2. 当用户按下Ctrl+C时，会输出"CTRL+C pressed"，表示中断信号被触发
        3. 程序会在等待过程中持续输出"wait..."，直到循环结束
    原理：
        1. signal函数用于设置信号处理函数，当指定信号发生时，操作系统会调用对应的处理函数
        2. alarm函数用于设置定时器，当指定时间到达时，会发送SIGALRM信号给进程
        3. sleep函数用于让进程休眠指定的时间，期间为了调用信号处理器，将会唤醒阻塞的进程，就导致刚休眠2秒，timeout就发出alarm信号
*/