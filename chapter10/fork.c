/*
    fork()函数，从父进程中复制出子进程，子进程与父进程几乎完全相同，除了返回值不同。父进程返回子进程的PID，子进程返回0。
    fork()函数在成功时返回两次，在父进程中返回子进程的PID，在子进程中返回0；在失败时返回-1，并设置errno以指示错误原因。
    fork()函数的返回值：
    1. 在父进程中，fork()返回子进程的PID。
    2. 在子进程中，fork()返回0。
    3. 在失败时，fork()返回-1，并设置errno以指示错误原因。
    fork()函数的使用场景：
    1. 创建新进程：fork()函数可以用于创建新的进程，从而实现多进程并发执行。
    2. 父子进程通信：父进程和子进程可以通过管道、共享内存、信号等方式进行通信和数据交换。
    3. 进程控制：父进程可以通过fork()函数创建子进程，并对子进程进行控制和管理，例如等待子进程结束、终止子进程等。
    4. 资源隔离：父进程和子进程拥有独立的地址空间和资源，可以实现资源隔离和保护
*/
#include "../header.h"

int gval = 10;
int main(int argc, char** argv)
{
    pid_t pid;
    int lval = 20;
    gval++, lval += 5;
    pid = fork();
    if(pid == 0) //this child process
    {
        gval += 2, lval += 2;
    }
    else    //this parent process
    {
        gval -= 2, lval -= 2;
    }

    if(pid == 0)
    {
        printf("Child Proc: [%d, %d] \n", gval, lval);
    }
    else
    {
        printf("Parent Proc: [%d, %d] \n", gval, lval);
    }
    return 0;
}
