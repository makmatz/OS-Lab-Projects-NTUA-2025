#include "dispatcher.h"

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/prctl.h>
#include <sys/wait.h>

#include "common.h"
#include "worker.h"

void _readCode(dispatcher *self) {
    read(self->cmdReadPipe, &self->inCode, sizeof(self->inCode));
}

int _addWorker(dispatcher *self) {
    if (self->nWorkers >= MAX_WORKERS) {
        printf("Max number of workers reached!\n");
        return 0;
    }
    printf("Adding 1 worker!\n");

    self->currCmdPipe = self->workerCmdPipes[self->nWorkers];
    self->currResPipe = self->workerResPipes[self->nWorkers];
    pipe(self->currCmdPipe);
    pipe(self->currResPipe);

    pid_t p = fork();
    if (p < 0) {
        perror("fork");
        return 1;
    } else if (p == 0) {
        prctl(PR_SET_NAME, "Worker", 0, 0, 0);
        if (runWorker(self->currCmdPipe[0], self->currResPipe[1], self->rfd,
                      self->c2c) != 0)
            return 1;
        exit(0);
    }
    self->nWorkers++;

    return 0;
}

int _removeWorker(dispatcher *self) {
    self->nWorkers--;
    self->currCmdPipe = self->workerCmdPipes[self->nWorkers];
    self->currResPipe = self->workerResPipes[self->nWorkers];

    int ter = CODE_EXIT;
    if (write(self->currCmdPipe[1], &ter, sizeof(ter)) != sizeof(ter)) {
        perror("error writing in dispatcher->workers pipe");
        return 1;
    }
    printf("a\n");
    wait(NULL);
    printf("b\n");
    close(self->currCmdPipe[0]);
    close(self->currCmdPipe[1]);
    close(self->currResPipe[0]);
    close(self->currResPipe[1]);

    printf("Removed 1 worker!\n");
    return 0;
}

void _showProgress(dispatcher *self) {
    if (self->nChunk < 1)
        self->percentage = 0.0;
    else if (self->nChunk < self->nChunksTotal)
        self->percentage = (self->nChunk - 1) * 100.0 / self->nChunksTotal;
    else
        self->percentage = 100.0;

    printf("Progress: %f%% | %d \'%c\'s found.\n", self->percentage,
           self->totalCount, self->c2c);
}

// Give the next n = nWorkers chunks to the workers to process
int _distributeChunks(dispatcher *self) {
    for (int i = 0;
         (i < self->nWorkers) && (self->nChunk <= self->nChunksTotal); ++i) {
        self->currCmdPipe = self->workerCmdPipes[i];
        if (write(self->currCmdPipe[1], &self->nChunk, sizeof(self->nChunk)) !=
            sizeof(self->nChunk)) {
            perror("error writing in dispatcher->workers pipe");
            return 1;
        }
        self->nChunk++;
    }

    return 0;
}

int _readResults(dispatcher *self) {
    int rd, count = 0;
    for (int i = 0;
         (i < self->nWorkers) && (self->nChunk <= self->nChunksTotal); ++i) {
        self->currResPipe = self->workerResPipes[i];
        if (read(self->currResPipe[0], &rd, sizeof(rd)) != sizeof(rd)) {
            perror("error dispatcher reading from workers");
            return 1;
        }
        count += rd;
    }
    self->totalCount += count;

    return 0;
}

int _sendStatus(dispatcher *self, code status) {
    if (status == CODE_FINISHED || self->inCode == CODE_READY)
        if (write(self->statusWritePipe, &status, sizeof(status)) !=
            sizeof(status)) {
            perror("error writing status");
            return 1;
        }

    return 0;
}

dispatcher dispatcher_create(int cmdReadPipe, int statusWritePipe, int rfd,
                             char c2c) {
    dispatcher r = {cmdReadPipe, statusWritePipe,      rfd, c2c, 0,
                    0,           calculateChunks(rfd), 0,   0.0};

    return r;
}

int dispatcher_execute(dispatcher *self) {
    pid_t pid = getpid();
    LOOP {
        read(self->cmdReadPipe, &self->inCode, sizeof(code));

        switch (self->inCode) {
        case CODE_ADD:
            if (_addWorker(self) != 0)
                return 1;
            break;

        case CODE_RM:
            if (_removeWorker(self) != 0)
                return 1;
            break;

        case CODE_TREE:
            if (showPSTree(pid) != 0) {
                return 1;
            }
            break;

        case CODE_PROGRESS:
            _showProgress(self);
            break;

        case CODE_EXIT:
            printf("Exiting...\n");
            for (int i = 0; i < self->nWorkers; ++i) {
                int ter = CODE_EXIT;
                self->currCmdPipe = self->workerCmdPipes[i];
                if (write(self->currCmdPipe[1], &ter, sizeof(ter)) !=
                    sizeof(ter)) {
                    perror("error writing in dispatcher->workers pipe");
                    return 1;
                }
            }
            for (int i = 0; i < self->nWorkers; ++i)
                wait(NULL);

            return 0;

        default:
            break;
        }

        if (_distributeChunks(self) != 0)
            return 1;

        if (_readResults(self) != 0)
            return 1;

        if (self->nChunk - 1 == self->nChunksTotal) {
            printf("\nCounting finished! Character \'%c\' appears %d times in "
                   "the file.\n",
                   self->c2c, self->totalCount);
            return _sendStatus(self, CODE_FINISHED);
        }

        if (_sendStatus(self, CODE_OK) != 0)
            return 1;
    }

    return 0;
}