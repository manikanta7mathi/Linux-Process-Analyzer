#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: ./%s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    int input_fd = -1;
    int output_fd = -1;
    char ch;

    // TODO: open (copy from p2b.c)
    input_fd = open(argv[1],O_RDONLY);
    if(input_fd < 0)
    {
        perror("Error opening input file");
        return 1;
    }

    // TODO: open the argv[2] file into output_fd for writing
    // (create it if it doesn't exist, truncate it if it does)
    output_fd = open(argv[2],O_WRONLY | O_CREAT | O_TRUNC,0644);
    if(output_fd < 0)
    {
        perror("Error opening output file");
        close(input_fd);
        return 1;
    }

    // TODO: complete the following syscalls
    // read from input_fd
    // write to output_fd
    while(1)
    {
        ssize_t read_bytes = read(input_fd, &ch, 1);
        if(read_bytes < 0)
        {
            perror("Read error");
            close(input_fd);
            close(output_fd);
            return 1;
        }
        if(read_bytes == 0)
        {
            break;
        }
        ssize_t write_bytes = write(output_fd, &ch, 1);
        if(write_bytes < 0)
        {
            perror("Write error");
            close(input_fd);
            close(output_fd);
            return 1;
        }
    }

    // TODO: close the input and output file descriptors
    close(input_fd);
    close(output_fd);

    return 0;
}
