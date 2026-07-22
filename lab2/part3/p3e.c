#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>


int main(int argc, char* argv[])
{
    if(argc != 2)
    {
        printf("Usage: %s N\n", argv[0]);
        return 1;
    }
    int N = atoi(argv[1]);
    if(N <= 0)
    {
        printf("N must be a positive integer\n");
        return 1;
    }
    printf("Parent PID: %d\n", getpid());
    int level;
    pid_t pid;
    int status;
    for(level = 1; level <= N; level++)
    {
        pid = fork();
        if(pid < 0)
        {
            perror("Fork failed");
            return 1;
        }
        if(pid == 0)
        {
            printf("Level: %d | PID: %d\n", level, getpid());
            continue;
        }
        else
        {
            wait(&status);
            int val;
            if(WIFEXITED(status))
            {
                val = WEXITSTATUS(status);
            }
            else
            {
                val = 0;
            }
            if(level == N)
            {
                val = 1;
            }
            else{
                val *= 2;
            }
            printf("Level: %d | PID: %d | Exiting with value: %d\n", level, getpid(), val);
            if (level == 1) {
                printf("Parent(%d) returned Power: %d\n", getpid(), val*2);
                return 0;
            }
            exit(val);
        }
    }
    return 0;
}