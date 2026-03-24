/*
 * mandel.c
 *
 * A program to draw the Mandelbrot Set on a 256-color xterm.
 *
 */

#include <assert.h>
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "mandel-help.h"
#include "mandel-lib.h"

#define perror_pthread(ret, msg)                                               \
  do {                                                                         \
    errno = ret;                                                               \
    perror(msg);                                                               \
  } while (0)

#if defined(MANDEL_SEM) ^ defined(MANDEL_COND) == 0
#error You must #define exactly one of MANDEL_SEM or MANDEL_COND.
#endif

int y_chars = 50;
int x_chars = 90;
double xmin = -1.8, xmax = 1.0;
double ymin = -1.0, ymax = 1.0;
double xstep;
double ystep;

#ifdef MANDEL_SEM
sem_t sem;
#else
pthread_mutex_t mut = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
#endif
int counter = 0;

void *thread_start_fn(void *arg) {
  struct thread_info *thr = arg;
  int color_val[thr->num_of_lines][x_chars], i, l;

  /* Compute all the lines corresponding to this thread */
  for (l = thr->thrnum, i = 0; l < y_chars; l += thr->thrcnt, ++i)
    compute_mandel_line(l, color_val[i]);

  /* Print the lines with the correct order */
  for (l = thr->thrnum, i = 0; l < y_chars; l += thr->thrcnt, ++i) {
    while (1) {
#ifdef MANDEL_SEM
      /* Wait to gain access */
      sem_wait(&sem);
      /* If its your turn print and go to the next line */
      if (counter == l) {
        output_mandel_line(1, color_val[i]);
        ++counter;
        sem_post(&sem);
        break;
      }
      /* else wait */
      sem_post(&sem);
#else
      pthread_mutex_lock(&mut);
      if (counter == l) {
        output_mandel_line(1, color_val[i]);
        ++counter;
        pthread_cond_broadcast(&cond);
        pthread_mutex_unlock(&mut);
        break;
      }
      pthread_cond_wait(&cond, &mut);
      pthread_mutex_unlock(&mut);
#endif
    }
  }
  return NULL;
}

int main(int argc, char *argv[]) {
  int thrcnt, ret, i;
  struct thread_info *thr;

  if (argc != 2) {
    fprintf(stderr, "Invalid number of argumnts");
    exit(1);
  }

  if (safe_atoi(argv[1], &thrcnt) < 0 || thrcnt <= 0) {
    fprintf(stderr, "`%s' is not valid for `thread_count'\n", argv[1]);
    exit(1);
  }

  xstep = (xmax - xmin) / x_chars;
  ystep = (ymax - ymin) / y_chars;

  thr = safe_malloc(thrcnt * sizeof(*thr));

#ifdef MANDEL_SEM
  /* Initialize the semaphore with value 1 */
  sem_init(&sem, 0, 1);
#else
  /* Initialize condition and mutex with default attributes */
  pthread_cond_init(&cond, NULL);
  pthread_mutex_init(&mut, NULL);
#endif

  for (i = 0; i < thrcnt; i++) {
    /* Initialize per-thread structure */
    thr[i].thrnum = i;
    thr[i].thrcnt = thrcnt;
    thr[i].num_of_lines = y_chars / thrcnt;
    if (i < y_chars % thrcnt)
      ++thr[i].num_of_lines;

    /* Spawn new thread */
    ret = pthread_create(&thr[i].thrid, NULL, thread_start_fn, &thr[i]);
    if (ret) {
      perror_pthread(ret, "pthread_create");
      exit(1);
    }
  }

  /* Wait for all threads to terminate */
  for (i = 0; i < thrcnt; i++) {
    ret = pthread_join(thr[i].thrid, NULL);
    if (ret) {
      perror_pthread(ret, "pthread_join");
      exit(1);
    }
  }

  reset_xterm_color(1);
  return 0;
}
