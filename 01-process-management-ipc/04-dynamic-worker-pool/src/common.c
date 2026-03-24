#include "common.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

off_t calculateChunks(int fd) {
    off_t size = lseek(fd, 0, SEEK_END);
    if (size < 0) {
        perror("Error finding size");
        exit(1);
    }
    int nChunksTotal = size / CHUNK_SIZE + 1;

    return nChunksTotal;
}

int showPSTree(pid_t p) {
    char pid_str[40];
    sprintf(pid_str, "/bin/pstree -aGcp %d", p);
    if (system(pid_str)) {
        perror("system failed");
        return 1;
    }
    return 0;
}