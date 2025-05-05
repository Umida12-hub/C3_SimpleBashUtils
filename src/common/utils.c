#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

// Faylni o'qish funksiyasi
int read_file(const char *filename) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    handle_error("Error: Cannot open file");
    return -1; // Xatolik
  }
  fclose(file);
  return 0; // Yaxshi ishladi
}

// Xatolikni boshqarish funksiyasi
void handle_error(const char *error_message) {
  fprintf(stderr, "%s\n", error_message);
  exit(1); // Dasturdan chiqish
}
