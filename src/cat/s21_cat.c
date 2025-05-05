#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  bool number_nonblank;  // -b flag
  bool number_all;       // -n flag
  bool squeeze_blank;    // -s flag
  bool show_end_of_line; // -e flag
  bool show_tabs;        // -t flag
} CatOptions;

void parse_flags(int argc, char *argv[], CatOptions *opts, int *file_index) {
  opts->number_nonblank = false;
  opts->number_all = false;
  opts->squeeze_blank = false;
  opts->show_end_of_line = false;
  opts->show_tabs = false;

  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      for (int j = 1; argv[i][j] != '\0'; j++) {
        switch (argv[i][j]) {
        case 'b':
          opts->number_nonblank = true;
          break;
        case 'n':
          opts->number_all = true;
          break;
        case 's':
          opts->squeeze_blank = true;
          break;
        case 'e':
          opts->show_end_of_line = true;
          opts->show_tabs = true;
          break;
        case 't':
          opts->show_tabs = true;
          break;
        default:
          fprintf(stderr, "Invalid option: %c\n", argv[i][j]);
          exit(1);
        }
      }
    } else {
      *file_index = i;
      return;
    }
  }
}

void print_line(const char *line, CatOptions opts, int *line_num,
                bool *prev_blank) {
  if (opts.squeeze_blank && *prev_blank && line[0] == '\n') {
    return; // Skip blank lines if squeeze_blank is enabled
  }

  if (opts.show_tabs) {
    // Display tabs as ^I
    for (int i = 0; line[i] != '\0'; i++) {
      if (line[i] == '\t') {
        printf("^I");
      } else {
        putchar(line[i]);
      }
    }
  } else {
    printf("%s", line);
  }

  if (opts.show_end_of_line) {
    int len = strlen(line);
    if (line[len - 1] == '\n') {
      printf("$");
    }
  }

  if (opts.number_all) {
    printf("%6d\t%s", (*line_num)++, line);
  } else if (opts.number_nonblank && line[0] != '\n') {
    printf("%6d\t%s", (*line_num)++, line);
  }

  *prev_blank = (line[0] == '\n');
}

void process_file(const char *filename, CatOptions opts) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    perror("Error opening file");
    exit(1);
  }

  char line[1024];
  int line_num = 1;
  bool prev_blank = false;

  while (fgets(line, sizeof(line), file)) {
    print_line(line, opts, &line_num, &prev_blank);
  }

  fclose(file);
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s [options] file\n", argv[0]);
    return 1;
  }

  CatOptions opts;
  int file_index = -1;
  parse_flags(argc, argv, &opts, &file_index);

  if (file_index == -1) {
    fprintf(stderr, "No file specified\n");
    return 1;
  }

  process_file(argv[file_index], opts);
  return 0;
}
