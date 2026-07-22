#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main()
{
    printf("Parent PID: %d\n", getpid());
    pid_t c1 = fork();
    if(c1 == 0)
    {
        printf("Child1 PID: %d | Parent PID: %d\n", getpid(), getppid());
        sleep(3);
        printf("Child exiting...\n");
        exit(0);
    }
    else{
        pid_t c2 = fork();
        if(c2 == 0)
        {
            printf("Child2 PID: %d | Parent PID: %d\n", getpid(), getppid());
            sleep(20);
            printf("Child exiting normally...\n");
            exit(0);
        }
    }
    printf("Parent waiting for children to terminate...\n");
    int status;
    pid_t pid;
    while(1)
    {
        pid = waitpid(-1, &status, WNOHANG);
        if(pid > 0)
        {
            printf("Parent: %d | Reaped child (PID): %d\n", getpid(), pid);
            if(WIFEXITED(status))
            {
                printf("Child exited normally\n");
                printf("Exit code: %d\n", WEXITSTATUS(status));
            }
            else if(WIFSIGNALED(status))
            {
                printf("Child was terminated by a signal\n");
                printf("Signal number: %d\n", WTERMSIG(status));
            }
        }
        else if(pid == 0)
        {
            printf("No child has terminated yet. Parent doing other work...\n");
            sleep(1);
        }
        else
        {
            printf("Parent: %d | No more children to reap!\n", getpid());
            break;
        }
    }
    printf("Parent exiting...\n");
    return 0;
}