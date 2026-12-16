/*
    销毁僵尸进程方法2：waitpid()
    waitpid()函数用于等待指定的子进程结束，并获取其退出状态。
    调用时，如果指定的子进程已经结束，则立即返回，进程返回值(return 或 exit)；如果指定的子进程没有结束，则阻塞等待，直到指定的子进程结束。
*/

#include "../header.h"

int main(int argc, char** argv)
{
    int status;
    pid_t pid = fork();

    if(pid == 0)
    {
        sleep(15);
        return 24;
    }
    else
    {
        printf("Child Pid: %d\n", pid);
        while(!waitpid(-1, &status, WNOHANG))    //-1代表匹配任意pid的子进程，WNOHANG代表没有终止的子进程也不会进入阻塞状态
        {
            sleep(3);
            puts("sleep 3sec.");
        }
        if(WIFEXITED(status))
        {
            printf("Child send %d \n", WEXITSTATUS(status));
        }
    }
    return 0;
}