#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
    for (int i = 1; i < argc; i++) {
        struct stat fileStat;

        if (stat(argv[i], &fileStat) == -1) {
            perror(argv[i]);
            continue;
        }

        printf("File: %s  Inode Number: %llu\n",
               argv[i], (unsigned long long)fileStat.st_ino);
    }

    return 0;
}

