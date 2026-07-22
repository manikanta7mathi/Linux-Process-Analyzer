#include <stdio.h>
#include <unistd.h>

int main() {
    // TODO: create new process using fork and complete if else blocks
    int pid = fork();
    if (pid < 0){
        printf("fork failed\n");
        return 1;
    } else if (pid == 0){
        // TODO: print pid and ppid
        int x = getpid();
        int y = getppid();
        printf("child PID: %d | parent PID: %d\n ",x,y);
    } else {  // Parent
        // TODO: print pid and child pid
        printf("parent PID: %d | child PID: %d\n ",getpid(), pid);
    }

    return 0;
}