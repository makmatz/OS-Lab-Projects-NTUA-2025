/*
 * mandel.c
 *
 * A program to draw the Mandelbrot Set on a 256-color xterm.
 *
 */

#include "mandel-help.h"
#include "mandel-lib.h"
#include <assert.h>
#include <semaphore.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#if defined(MANDEL_SEM) ^ defined(MANDEL_NOSEM) == 0
#error You must #define exactly one of MANDEL_SEM or MANDEL_COND.
#endif

#ifdef MANDEL_SEM
typedef struct {
  sem_t sem;
  int counter;
} shared_data_t;
#else
typedef struct {
  int data[50][90];
} shared_data_t;
#endif

typedef struct {
  int child_num;
  int child_cnt;
  int num_of_lines;
} child_info;

uint64_t buffer_size;
shared_data_t *shared;

int y_chars = 50;
int x_chars = 90;
double xmin = -1.8, xmax = 1.0;
double ymin = -1.0, ymax = 1.0;
double xstep;
double ystep;

void child(child_info data) {
  int l;

#ifdef MANDEL_NOSEM
  for (l = data.child_num; l < y_chars; l += data.child_cnt)
    compute_mandel_line(l, (shared->data)[l]);
#else
  int color_val[data.num_of_lines][x_chars], i;

  /* Compute all the lines corresponding to this thread */
  for (l = data.child_num, i = 0; l < y_chars; l += data.child_cnt, ++i)
    compute_mandel_line(l, color_val[i]);

  /* Print the lines with the correct order */
  for (l = data.child_num, i = 0; l < y_chars; l += data.child_cnt, ++i) {
    while (1) {
      /* Wait to gain access */
      sem_wait(&(shared->sem));

      /* If its your turn print and go to the next line */
      if (shared->counter == l) {
        output_mandel_line(1, color_val[i]);
        ++shared->counter;
        sem_post(&(shared->sem));
        break;
      }
      /* else wait */
      sem_post(&(shared->sem));
    }
  }
#endif
  return;
}

int main(int argc, char *argv[]) {
  int child_cnt, i;
  child_info *ch;
  pid_t p;

  if (argc != 2) {
    fprintf(stderr, "Invalid number of argumnts");
    exit(1);
  }

  buffer_size = sysconf(_SC_PAGE_SIZE);
  shared = create_shared_memory_area(sizeof(shared_data_t));
#ifdef MANDEL_SEM
  sem_init(&(shared->sem), 1, 1);
#endif

  if (safe_atoi(argv[1], &child_cnt) < 0 || child_cnt <= 0) {
    fprintf(stderr, "`%s' is not valid for `thread_count'\n", argv[1]);
    exit(1);
  }

  xstep = (xmax - xmin) / x_chars;
  ystep = (ymax - ymin) / y_chars;

  ch = safe_malloc(child_cnt * sizeof(*ch));

  for (i = 0; i < child_cnt; i++) {
    /* Initialize per-child structure */
    ch[i].child_num = i;
    ch[i].child_cnt = child_cnt;
    ch[i].num_of_lines = y_chars / child_cnt;
    if (i < y_chars % child_cnt)
      ++ch[i].num_of_lines;

    /* Spawn new child process */
    p = fork();
    if (p < 0)
      perror("fork");
    if (p == 0) {
      child(ch[i]);
      return 0;
    }
  }

  for (i = 0; i < child_cnt; ++i)
    wait(NULL);

#ifdef MANDEL_NOSEM
  for (i = 0; i < y_chars; ++i)
    output_mandel_line(1, (shared->data)[i]);
#endif

  destroy_shared_memory_area(shared, sizeof(shared_data_t));
  reset_xterm_color(1);
  return 0;
}