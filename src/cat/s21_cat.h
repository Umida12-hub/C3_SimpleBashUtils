#ifndef S21_CAT_H
#define S21_CAT_H

#include <stdbool.h>
#include <stdio.h>

// Cat options struct
typedef struct {
  bool number_nonblank; // -b flag
  bool number_all;      // -n flag
  bool squeeze_blank;   // -s flag
} CatOptions;

// Function declarations
void parse_flags(int argc, char *argv[], CatOptions *opts, int *file_index);
void process_file(const char *filename, CatOptions opts);
void print_line(const char *line, CatOptions opts, int *line_num,
                bool *prev_blank);

#endif // S21_CAT_H
