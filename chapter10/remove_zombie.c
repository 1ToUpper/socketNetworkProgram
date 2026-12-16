/*
    处理僵尸进程方法，子进程绑定信号处理函数，父进程在收到子进程退出信号时调用waitpid()函数回收子进程资源
*/

#include "../header.h"

void read_childproc(int sig)
{
    int status;
    pid_t id = waitpid(-1, &status, WNOHANG);
    if(WIFEXITED(status))
    {
        printf("Remove proc id: %d \n", id);
        printf("Child send: %d \n", WEXITSTATUS(status));
    }
}

int main(int argc, char** argv)
{
    pid_t pid;
    struct sigaction act;
    act.sa_handler = read_childproc;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;
    sigaction(SIGCHLD, &act, 0);

    pid = fork();
    if(pid == 0)
    {
        puts("Hi, i'm child process.");
        sleep(10);
        return 12;
    }
    else
    {
        printf("Child proc id: %d\n", pid);
        pid = fork();
        if(pid == 0)
        {
            puts("Hi! i'm child prcess2");
            sleep(12);
            exit(24);
        }
        else
        {
            int i;
            printf("Child proc2 id: %d\n", pid);
            for(int i = 0; i < 5; i++)
            {
                puts("wait...");
                sleep(5);
            }
        }
    }
    return 0;
}