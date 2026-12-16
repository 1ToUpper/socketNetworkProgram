/*
    僵尸进程: 当子进程结束运行后，其进程描述符仍然保留在系统中，直到父进程调用wait()或waitpid()函数获取子进程的退出状态为止。这段时间内，子进程被称为僵尸进程。
    通常来说，父进程要对子进程负责，将其主动关闭。
*/

#include "../header.h"

int main(int argc, char** argv)
{
    pid_t pid = fork();
    if(pid == 0)
    {
        printf("Hi, i am child process.\n");
    }
    else
    {
        printf("Child Process ID: %d\n", pid);
        sleep(30);  //主线程休眠30秒，使用ps au命令查看子进程的状态
    }

    if(pid == 0)
    {
        puts("End child process.");
    }
    else
    {
        puts("End parent process.");
    }
    return 0;
}