#include "worker.h"
#include "common.h"
#include <stdio.h>
#include <unistd.h>

// Counts character c2c within the given chunk of the file
int _workerCount(int rfd, int nChunk, char c2c) {
    char buffer[CHUNK_SIZE];
    ssize_t readCount;
    int count = 0;
    off_t offset = nChunk * CHUNK_SIZE;

    readCount = pread(rfd, buffer, CHUNK_SIZE, offset);

    if (readCount < 0) {
        perror("error reading file");
        return -1;
    }

    for (int i = 0; i < readCount; ++i) {
        if (buffer[i] == c2c)
            ++count;
    }

    return count;
}

int runWorker(int chunkPipe, int resPipe, int rfd, char c2c) {
    int nChunk, count;
    LOOP {
        // Read which chunk to process
        if ((read(chunkPipe, &nChunk, sizeof(nChunk))) != sizeof(nChunk)) {
            perror("read pipe");
            return 1;
        }

        if (nChunk == CODE_EXIT) {
            printf("1");
            return 0;
        }

        // Counts the amount of characters inside the chunk
        count = _workerCount(rfd, nChunk, c2c);

        // Send the result to the dispatcher
        if ((write(resPipe, &count, sizeof(count))) != sizeof(count)) {
            perror("write pipe");
            return 1;
        }
    }

    return 0;
}