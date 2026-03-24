#ifndef _FRONT_END_H
#define _FRONT_END_H

#include "common.h"

typedef struct {
    int cmdWritePipe;
    int statusReadPipe;

    code inCode;
} frontEnd;

frontEnd frontEnd_create(int cmdWritePipe, int statusReadPipe);
int frontEnd_execute(frontEnd *self);

#endif