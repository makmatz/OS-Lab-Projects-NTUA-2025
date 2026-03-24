#ifndef _WORKER_H
#define _WORKER_H

int runWorker(int chunkPipe, int resPipe, int rfd, char c2c);
int _workerCount(int rfd, int nChunk, char c2c);

#endif