/*
    销毁僵尸进程方法1：wait()
    wait()函数用于等待子进程结束，并获取其退出状态。
    调用时，如果已经有子进程结束，则立即返回，进程返回值(return 或 exit)；如果没有子进程结束，则阻塞等待，直到有子进程结束。
*/

#include "../header.h"

int main(int argc, char** argv)
{
    int states;
    pid_t pid = fork();

    if(pid == 0)
    {
        return 3;
    }
    else 
    {
        printf("Child PID: %d\n", pid);
        pid = fork();
        if(pid == 0)
        {
            exit(7);
        }
        else
        {
            printf("Child PID: %d\n", pid);
            wait(&states);
            if(WIFEXITED(states)) //子进程正常终止时返回真
            {
                printf("Child send one: %d \n",WEXITSTATUS(states)); //打印子进程1的返回值 3
            }
            wait(&states);
            if(WIFEXITED(states)) //子进程正常终止时返回真
            {
                printf("Child send two: %d \n",WEXITSTATUS(states)); //打印子进程2的返回值 7
            }
            sleep(30);
        }
    }
    return 0;
}