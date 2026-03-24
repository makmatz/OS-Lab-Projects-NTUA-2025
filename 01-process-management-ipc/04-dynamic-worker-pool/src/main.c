#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/prctl.h>
#include <sys/wait.h>
#include <unistd.h>

#include "common.h"
#include "dispatcher.h"
#include "frontend.h"

void showHelp(char *path) {
    printf("Usage: %s [input file] [char to read]\n\n\
Runtime commands:\n\
\"%c\" -> Add 1 worker\n\
\"%c\" -> Remove 1 worker\n\
\"%c\" -> Show list of workers\n\
\"%c\" -> Show counting progress\n\
\"%c\" -> Exit\n",
           path, CMD_ADD, CMD_RM, CMD_TREE, CMD_PROGRESS, CMD_EXIT);
}

int main(int argc, char **argv) {
    // First arg: file to read
    // Second arg: char to count
    if (argc < 3) {
        showHelp(argv[0]);
        exit(0);
    }

    char c2c;

    // Open the file to read
    int rfd = open(argv[1], O_RDONLY);
    if (rfd == -1) {
        perror("Error opening file to read");
        exit(1);
    }
    c2c = argv[2][0];

    // Create command pipe
    int frontEnd_dispatcher[2], dispatcher_frontEnd[2];
    pipe(frontEnd_dispatcher);
    pipe(dispatcher_frontEnd);
    fcntl(frontEnd_dispatcher[0], F_SETFL, O_NONBLOCK);

    // Create front end and dispatcher processes
    pid_t p;
    frontEnd fe =
        frontEnd_create(frontEnd_dispatcher[1], dispatcher_frontEnd[0]);
    dispatcher dp = dispatcher_create(frontEnd_dispatcher[0],
                                      dispatcher_frontEnd[1], rfd, c2c);

    p = fork();
    if (p < 0) {
        perror("fork");
        exit(1);
    } else if (p == 0) {
        prctl(PR_SET_NAME, "FrontEnd", 0, 0, 0);
        int res = frontEnd_execute(&fe);
        exit(res);
    }

    p = fork();
    if (p < 0) {
        perror("error using fork");
        exit(1);
    } else if (p == 0) {
        prctl(PR_SET_NAME, "Dispatcher", 0, 0, 0);
        int res = dispatcher_execute(&dp);
        exit(res);
    }

    wait(NULL);
    wait(NULL);
    close(rfd);

    return 0;
}