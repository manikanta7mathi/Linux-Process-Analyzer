#include <stdio.h>
#include <unistd.h>

int main() {
    char ch;
    // TODO: complete the following syscalls
    // read from STDIN_FILENO ->0
    // write to STDOUT_FILENO ->1;
    while(1)
    {
        ssize_t bytes_read = read(STDIN_FILENO, &ch, 1);
        if(bytes_read <= 0)
        {
            exit(0);
        }
        write(STDOUT_FILENO, &ch, 1);
    }
    return 0;
}
