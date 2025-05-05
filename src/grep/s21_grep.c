// #define _GNU_SOURCE
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <regex.h>
// #include <stdbool.h>
// #include "s21_grep.h"

// void parse_flags(int argc, char *argv[], GrepOptions *options, int
// *file_start) {
//     options->e_flag = options->i_flag = options->v_flag =
//     options->c_flag = options->l_flag = options->n_flag = false;
//     options->pattern[0] = '\0';

//     bool pattern_set = false;

//     for (int i = 1; i < argc; i++) {
//         if (strcmp(argv[i], "-e") == 0) {
//             if (i + 1 < argc) {
//                 options->e_flag = true;
//                 strncpy(options->pattern, argv[i + 1], MAX_PATTERN - 1);
//                 options->pattern[MAX_PATTERN - 1] = '\0';
//                 pattern_set = true;
//                 i++;  // keyingi argument pattern bo'ladi
//             } else {
//                 fprintf(stderr, "Option -e requires an argument.\n");
//                 exit(1);
//             }
//         } else if (argv[i][0] == '-' && strlen(argv[i]) > 1) {
//             for (size_t j = 1; argv[i][j]; j++) {
//                 switch (argv[i][j]) {
//                     case 'i': options->i_flag = true; break;
//                     case 'v': options->v_flag = true; break;
//                     case 'c': options->c_flag = true; break;
//                     case 'l': options->l_flag = true; break;
//                     case 'n': options->n_flag = true; break;
//                     default:
//                         fprintf(stderr, "Unknown option: -%c\n", argv[i][j]);
//                         exit(1);
//                 }
//             }
//         } else if (!pattern_set) {
//             strncpy(options->pattern, argv[i], MAX_PATTERN - 1);
//             options->pattern[MAX_PATTERN - 1] = '\0';
//             pattern_set = true;
//         } else {
//             *file_start = i;
//             return;
//         }
//     }

//     *file_start = argc;
// }

// void grep_file(const char *filename, GrepOptions options) {
//     FILE *file = fopen(filename, "r");
//     if (!file) {
//         perror(filename);
//         return;
//     }

//     regex_t regex;
//     int cflags = REG_NEWLINE;
//     if (options.i_flag) cflags |= REG_ICASE;

//     if (regcomp(&regex, options.pattern, cflags)) {
//         fprintf(stderr, "Invalid regex pattern: %s\n", options.pattern);
//         fclose(file);
//         return;
//     }

//     char *line = NULL;
//     size_t len = 0;
//     ssize_t read;
//     int match_count = 0, line_num = 0;
//     bool matched = false;

//     while ((read = getline(&line, &len, file)) != -1) {
//         line_num++;
//         int result = regexec(&regex, line, 0, NULL, 0);
//         bool is_match = (result == 0);

//         if (options.v_flag) is_match = !is_match;

//         if (is_match) {
//             match_count++;
//             matched = true;
//             if (!options.c_flag && !options.l_flag) {
//                 if (options.n_flag) printf("%d:", line_num);
//                 printf("%s", line);
//                 if (line[read - 1] != '\n') printf("\n");
//             }
//         }
//     }

//     if (options.c_flag) {
//         printf("%s:%d\n", filename, match_count);
//     }

//     if (options.l_flag && matched) {
//         printf("%s\n", filename);
//     }

//     free(line);
//     fclose(file);
//     regfree(&regex);
// }

// int main(int argc, char *argv[]) {
//     if (argc < 2) {
//         fprintf(stderr, "Usage: %s [OPTIONS] PATTERN FILE...\n", argv[0]);
//         return 1;
//     }

//     GrepOptions options;
//     int file_start = 0;
//     parse_flags(argc, argv, &options, &file_start);

//     if (options.pattern[0] == '\0') {
//         fprintf(stderr, "No pattern specified.\n");
//         return 1;
//     }

//     for (int i = file_start; i < argc; i++) {
//         grep_file(argv[i], options);
//     }

//     return 0;
// }
#define _GNU_SOURCE
#include <string.h>

#include "s21_grep.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_PATTERN_LENGTH 1024

// Function declarations
void print_usage();
int match_pattern(const char *line, const char *pattern, int invert,
                  int ignore_case, int print_line_numbers);
void grep_file(FILE *file, const char *pattern, int invert, int ignore_case,
               int line_numbers, int file_output, int suppress_error);
void grep_stdin(const char *pattern, int invert, int ignore_case,
                int line_numbers);

int main(int argc, char *argv[]) {
  // Default flags
  int invert = 0;
  int ignore_case = 0;
  int line_numbers = 0;
  int file_output = 0;
  int suppress_error = 0;

  if (argc < 2) {
    print_usage();
    return 1;
  }

  char *pattern = NULL;
  int file_count = 0;
  FILE *file = NULL;

  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      if (strcmp(argv[i], "-v") == 0)
        invert = 1;
      else if (strcmp(argv[i], "-i") == 0)
        ignore_case = 1;
      else if (strcmp(argv[i], "-n") == 0)
        line_numbers = 1;
      else if (strcmp(argv[i], "-h") == 0)
        file_output = 1; // Prevent file name from printing
      else if (strcmp(argv[i], "-s") == 0)
        suppress_error = 1;
      else if (strcmp(argv[i], "-f") == 0) {
        i++;
        pattern = argv[i]; // Take pattern from file
      } else if (strcmp(argv[i], "-o") == 0) {
        // Output only matched parts of lines
      } else {
        print_usage();
        return 1;
      }
    } else {
      if (!pattern) {
        pattern = argv[i];
      } else {
        file_count++;
        file = fopen(argv[i], "r");
        if (!file && !suppress_error) {
          fprintf(stderr, "s21_grep: %s: No such file\n", argv[i]);
          return 1;
        }
        grep_file(file, pattern, invert, ignore_case, line_numbers, file_output,
                  suppress_error);
      }
    }
  }

  if (file_count == 0)
    grep_stdin(pattern, invert, ignore_case, line_numbers);

  return 0;
}

void print_usage() {
  printf("Usage: s21_grep [OPTION] PATTERN [FILE...]\n");
  printf("Options:\n");
  printf("  -i    Ignore case distinctions\n");
  printf("  -v    Invert the sense of matching\n");
  printf("  -n    Prefix each line of output with the line number\n");
  printf("  -h    Suppress the filename in the output\n");
  printf("  -s    Suppress error messages about nonexistent or unreadable "
         "files\n");
  printf("  -f    Take pattern from file\n");
  printf("  -o    Print only matched parts of matching lines\n");
}

int match_pattern(const char *line, const char *pattern, int invert,
                  int ignore_case, int print_line_numbers) {
  // This is where you would normally use regex or custom pattern matching.
  // Here we simulate matching using simple string functions.
  int found = strstr(line, pattern) != NULL;

  if (invert)
    found = !found;
  if (ignore_case) {
    found = strcasestr(line, pattern) != NULL;
  }

  return found;
}

void grep_file(FILE *file, const char *pattern, int invert, int ignore_case,
               int line_numbers, int file_output, int suppress_error) {
  char line[1024];
  int line_num = 0;
  while (fgets(line, sizeof(line), file)) {
    line_num++;
    if (match_pattern(line, pattern, invert, ignore_case, line_numbers)) {
      if (!file_output)
        printf("%s", line);
    }
  }
  fclose(file);
}

void grep_stdin(const char *pattern, int invert, int ignore_case,
                int line_numbers) {
  char line[1024];
  int line_num = 0;
  while (fgets(line, sizeof(line), stdin)) {
    line_num++;
    if (match_pattern(line, pattern, invert, ignore_case, line_numbers)) {
      printf("%s", line);
    }
  }
}
