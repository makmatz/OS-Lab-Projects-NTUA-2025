#ifndef _COMMON_H
#define _COMMON_H

#include <fcntl.h>

#define CMD_ADD             'a'
#define CMD_RM              'r'
#define CMD_TREE            'w'
#define CMD_PROGRESS        'p'
#define CMD_EXIT            'q'

#define CODE_EMPTY          0x0
#define CODE_ADD            0x1
#define CODE_RM             0x2
#define CODE_TREE           0x3
#define CODE_PROGRESS       0x4
#define CODE_OK             0x5
#define CODE_FINISHED       0x6
#define CODE_WAITING        0x7
#define CODE_READY          0x8
#define CODE_EXIT           -0x1

#define LOOP                while (1)

#define CHUNK_SIZE          2048
#define MAX_WORKERS         128

typedef int code;

off_t calculateChunks(int fd);
int showPSTree(pid_t p);

#endif