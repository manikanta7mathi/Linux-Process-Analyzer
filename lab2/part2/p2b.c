#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: ./%s <input_file>\n", argv[0]);
        return 1;
    }

    int input_fd = -1;
    char ch;

    // TODO: open the argv[1] file into input_fd for reading
    input_fd = open(argv[1],O_RDONLY);

    if(input_fd < 0)
    {
        perror("Error opening input file\n");
        return 1;
    }

    // TODO: complete the following syscalls
    // read from input_fd
    // write to STDOUT_FILENO
    while(1)
    {
        ssize_t bytes_read = read(input_fd, &ch, 1);
        if(bytes_read <= 0)
        {
            exit(0);
        }
        write(STDOUT_FILENO, &ch, 1);
    }

    // TODO: close the input file descriptor
    close(input_fd);

    return 0;
}
