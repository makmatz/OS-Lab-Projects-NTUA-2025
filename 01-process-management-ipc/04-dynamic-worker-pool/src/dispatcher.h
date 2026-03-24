#ifndef _DISPATCHER_H
#define _DISPATCHER_H

#include <unistd.h>
#include "common.h"

typedef struct {
    int cmdReadPipe;
    int statusWritePipe;
    int rfd;
    char c2c;

    int nWorkers, nChunk, nChunksTotal, totalCount;
    float percentage;

    code inCode;

    int *currCmdPipe, *currResPipe;
    int workerCmdPipes[MAX_WORKERS][2];
    int workerResPipes[MAX_WORKERS][2];
} dispatcher;

dispatcher dispatcher_create(int cmdReadPipe, int statusWritePipe, int rfd, char c2c);
int dispatcher_execute(dispatcher *self);

#endif