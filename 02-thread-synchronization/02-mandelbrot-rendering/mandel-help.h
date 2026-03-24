#ifndef MANDEL_HELP_H__
#define MANDEL_HELP_H__

#include <stdio.h>
#include <stdlib.h>

#define MANDEL_MAX_ITERATION 100000

struct thread_info {
  pthread_t thrid;
  int thrnum;
  int thrcnt;
  int num_of_lines;
};

void *safe_malloc(size_t size);
int safe_atoi(char *s, int *val);

/*
 * This function computes a line of output
 * as an array of x_char color values.
 */
void compute_mandel_line(int line, int color_val[]);

/*
 * This function outputs an array of x_char color values
 * to a 256-color xterm.
 */
void output_mandel_line(int fd, int color_val[]);

/*
 * Output at the terminal is is x_chars wide by y_chars long
 */
extern int y_chars;
extern int x_chars;

/*
 * The part of the complex plane to be drawn:
 * upper left corner is (xmin, ymax), lower right corner is (xmax, ymin)
 */
extern double xmin, xmax;
extern double ymin, ymax;

/*
 * Every character in the final output is
 * xstep x ystep units wide on the complex plane.
 */
extern double xstep;
extern double ystep;

#endif