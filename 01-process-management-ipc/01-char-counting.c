#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
  char c2c = '\0';
  int count = 0;

  int rfd;
  rfd = open(argv[1], O_RDONLY);
  if (rfd == -1) {
    perror("Problem opening file to read");
    return -1;
  }

  int wfd;
  wfd = open(argv[2], O_CREAT | O_WRONLY | O_TRUNC, 0777);
  if (wfd == -1) {
    perror("Error opening file to write");
    return -1;
  }

  c2c = argv[3][0];

  char buffer[BUF_SIZE];
  ssize_t rdcnt;
  while (1) {
    rdcnt = read(rfd, buffer, BUF_SIZE);
    if (rdcnt == 0)
      break;
    if (rdcnt == -1) {
      perror("Error reading from file");
      return -1;
    }
    for (int i = 0; i < rdcnt; i++) {
      if (buffer[i] == c2c)
        count++;
    }
  }
  close(rfd);

  char *outText;
  if (0 > asprintf(&outText,
                   "The character '%c' appears %d times in file %s.\n", c2c,
                   count, argv[1])) {
    perror("Error formatting string");
    return -1;
  }

  int strLen = 0;
  do
    strLen++;
  while (outText[strLen] != '\0');

  ssize_t wtcnt;
  wtcnt = write(wfd, outText, strLen);
  if (wtcnt == -1) {
    perror("Error writing to file");
    return -1;
  }
  close(wfd);
  free(outText);

  return 0;
}
