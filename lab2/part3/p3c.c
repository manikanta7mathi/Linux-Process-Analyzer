#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    // TODO: fork and complete if-else (copy from p3b.c)
    int pid = fork();
    if (pid < 0){
        printf("fork failed\n");
        return 1;
    } else if (pid == 0){
        // TODO: print (copy from p3b.c)
        printf("Child: %d | PPID: %d\n", getpid(), getppid());
        // TODO: sleep for 5 secs using sleep syscall
        sleep(5);
        printf("Child: %d | Terminating...\n", getpid());
        return 0;

    } else
        {  // Parent
            printf("Parent: %d | Waiting for child to terminate...\n", getpid());
        // TODO: wait for user input before waiting for child
            getchar();
        // TODO: wait for child to terminate using wait syscall
            int status;
            pid_t child_pid = wait(&status);
        // TODO: print (copy from p3b.c)
        printf("Parent: %d | Child terminated!\n", getpid());
        printf("Parent: %d | Child PID: %d\n", getpid(), child_pid);
        }

    return 0;
}
