#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <semaphore.h>
#include <stdint.h>
#include <sys/mman.h>

#define BUF_SIZE 1024
#define P 21

typedef struct {
  sem_t sem;    
  int counter;  
} shared_data_t;

shared_data_t *shared;

uint64_t buffer_size;

void handle_signal(int signal) { printf("Number of processes: %d\n", shared->counter); }

void handle_signal_child(int signal) {}

off_t get_file_size(int fd) {
  off_t size = lseek(fd, 0, SEEK_END);
  if (size < 0) {
    perror("Error finding size");
    exit(1);
  }

  return size;
}

int child_count(int fd, off_t offset, size_t size, char c2c) {
  char buffer[BUF_SIZE];
  ssize_t rd_cnt, b2rd, count = 0;
  int i = 0;

  // Read assigned chunk in chunks and count
  while (size > 0) {
    b2rd = (size > BUF_SIZE) ? BUF_SIZE : size;
    rd_cnt = pread(fd, buffer, b2rd, offset);
    if (rd_cnt == -1) {
      perror("Error reading from file");
      exit(1);
    }
    offset += rd_cnt;
    size -= rd_cnt;
    for (i = 0; i < rd_cnt; ++i)
      if (buffer[i] == c2c)
        count++;
  }

  return count;
}

int main(int argc, char **argv) {
  // Check if we have enough arguments
  if (argc < 4) {
    perror("Invalid arguments");
    exit(1);
  }

  // Open the file to read and get its size
  int rfd = open(argv[1], O_RDONLY);
  if (rfd == -1) {
    perror("Error opening file to read");
    exit(1);
  }
  off_t file_size = get_file_size(rfd);
  off_t chunk_size = file_size / P;

  // Character to be counted
  char c2c = argv[3][0];

  buffer_size = sysconf(_SC_PAGE_SIZE);

  shared = mmap(NULL, buffer_size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

  sem_init(&(shared->sem), 1, 1);

  shared->counter = 0;

  // Prepare and create children
  pid_t p;
  int i = 0;
  for (i = 0; i < P; ++i) {
    p = fork();
    if (p < 0) {
      perror("Error using fork");
      exit(1);
    } else if (p == 0) {
      if (signal(SIGINT, handle_signal_child) == SIG_ERR) {
        perror("signal");
        return 1;
      }

      // Calculate offset and read size for each child
      off_t offset = i * chunk_size;
      size_t size = (i == P - 1) ? file_size - offset : chunk_size;

      int count = child_count(rfd, offset, size, c2c);
      close(rfd);

      // Write result to shared counter
      sem_wait(&(shared->sem));
      shared->counter += count;
      sem_post(&(shared->sem));
      exit(0);
    }
  }

  if (signal(SIGINT, handle_signal) == SIG_ERR) {
    perror("signal");
    return 1;
  }

  // Wait for processes to finish
  while (wait(NULL) > 0)
    ;

  // Close reading file
  close(rfd);

  // Format output text
  char *outText;
  if (0 > asprintf(&outText,
                   "The character '%c' appears %d times in file %s.\n", c2c,
                   shared->counter, argv[1])) {
    perror("Error formatting string");
    return -1;
  }
  unsigned long strLen = strlen(outText);

  // Open file to write result
  int wfd = open(argv[2], O_CREAT | O_WRONLY | O_TRUNC, 0777);
  if (wfd == -1) {
    perror("Error opening file to write");
    return -1;
  }

  // Write the result all at once
  ssize_t wtcnt;
  wtcnt = write(wfd, outText, strLen);
  if (wtcnt == -1) {
    perror("Error writing to file");
    return -1;
  }
  free(outText);

  return 0;
}
