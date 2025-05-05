// #ifndef S21_GREP_H
// #define S21_GREP_H

// #include <stdbool.h>

// #define MAX_PATTERN 1024

// typedef struct {
//     bool e_flag;
//     bool i_flag;
//     bool v_flag;
//     bool c_flag;
//     bool l_flag;
//     bool n_flag;
//     char pattern[MAX_PATTERN];
// } GrepOptions;

// void parse_flags(int argc, char *argv[], GrepOptions *options, int
// *file_start); void grep_file(const char *filename, GrepOptions options);

// #endif  // S21_GREP_H

#ifndef S21_GREP_H
#define S21_GREP_H
#include <stdio.h> // <--- bu yerda bo‘lishi majburiy
#include <stdlib.h>
#include <string.h>

void print_usage();
int match_pattern(const char *line, const char *pattern, int invert,
                  int ignore_case, int print_line_numbers);
void grep_file(FILE *file, const char *pattern, int invert, int ignore_case,
               int line_numbers, int file_output, int suppress_error);
void grep_stdin(const char *pattern, int invert, int ignore_case,
                int line_numbers);

#endif
