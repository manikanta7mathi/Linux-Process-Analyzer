#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: ./%s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    int input_fd, output_fd;

    // TODO: open input fd
    input_fd = open(argv[1], O_RDONLY);
    if(input_fd < 0)
    {
        perror("Failed to open input file");
        return 1;
    }

    // TODO: open output fd
    output_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if(output_fd < 0)
    {
        perror("Failed to open output file");
        return 1;
    }

    // TODO: fork a child process
    pid_t pid = fork();
    if (pid < 0) {  // fork failed
        perror("fork failed");
        return 1;
    } else if (pid == 0) {  // Child
        // TODO: replace stdin with input_fd
        dup2(input_fd, STDIN_FILENO);

        // TODO: replace stdout with output_fd
        dup2(output_fd, STDOUT_FILENO);

        // TODO: exec cat
        execlp("cat", "cat", NULL);
        perror("exec failed");
        return 1;
    } else {  // Parent
        // TODO: wait for child to finish
        wait(NULL);
    }

    return 0;
}
