#include "frontend.h"
#include "common.h"

#include <stdio.h>
#include <unistd.h>

code _readNextCmd() {
    code res;
    char cmd;

    printf("Enter command: ");
    scanf(" %c", &cmd);
    getchar();

    // Convert char to code command
    switch (cmd) {
    case CMD_ADD:
        res = CODE_ADD;
        break;
    case CMD_RM:
        res = CODE_RM;
        break;
    case CMD_TREE:
        res = CODE_TREE;
        break;
    case CMD_PROGRESS:
        res = CODE_PROGRESS;
        break;
    case CMD_EXIT:
        res = CODE_EXIT;
        break;
    default:
        res = CODE_WAITING;
        break;
    }

    return res;
}

void _readFromDispatcher(frontEnd *self) {
    if (read(self->statusReadPipe, &self->inCode, sizeof(code)) < 0) {
        perror("error reading cmd finished");
    }
}

void _sendToDispatcher(frontEnd *self, code cmd) {
    if (write(self->cmdWritePipe, &cmd, sizeof(code)) != sizeof(code)) {
        perror("error front-end writing to dispatcher");
    }
}

frontEnd frontEnd_create(int cmdWritePipe, int statusReadPipe) {
    frontEnd r = {cmdWritePipe, statusReadPipe, 0};
    return r;
}

int frontEnd_execute(frontEnd *self) {
    LOOP {
        _sendToDispatcher(self, CODE_READY);
        _sendToDispatcher(self, CODE_WAITING);
        usleep(50);
        _readFromDispatcher(self);
        switch (self->inCode) {
        case CODE_OK:
            break;
        case CODE_FINISHED:
            return 0;
        default:
            _sendToDispatcher(self, CODE_EXIT);
            printf("\nFront end received invalud status.\n");
            return 1;
        }

        code cmd = _readNextCmd();
        _sendToDispatcher(self, cmd);

        if (cmd == CODE_EXIT)
            return 0;
    }

    return 0;
}