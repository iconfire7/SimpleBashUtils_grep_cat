#include "parser.h"

void exclution(char *argv, bool_opt *opt) {
  FILE *f = fopen(argv, "r");
  if (opt->b && opt->n) opt->n = 0;
  if (f != NULL) {
    int cur, num = 1, count = 0, empty_line = 0, prev = '\n';
    while ((cur = fgetc(f)) != EOF) {
      if (opt->s) {
        if (prev == '\n' && cur == '\n') {
          if (empty_line) continue;
          empty_line = 1;
        } else
          empty_line = 0;
      }
      if (opt->b) {
        if (count == 0 && cur != '\n') line_numbering(&num);
        count = 1;
        if (cur == '\n') count = 0;
      }
      if (opt->n) {
        if (count == 0) line_numbering(&num);
        count = 1;
        if (cur == '\n') count = 0;
      }
      if (opt->e && cur == '\n') print_dollar();
      if (opt->t && cur == '\t') {
        printf("^");
        cur = '\t' + 64;
      }
      if (opt->v) {
        if (cur > 127 && cur < 160) printf("M-^");
        if ((cur < 32 && cur != '\n' && cur != '\t') || cur == 127) printf("^");
        if ((cur < 32 || (cur > 126 && cur < 160)) && cur != '\n' &&
            cur != '\t')
          cur = cur > 126 ? cur - 128 + 64 : cur + 64;
      }
      printf("%c", cur);
      prev = cur;
    }
    fclose(f);
  } else {
    fprintf(stderr, "cat: %s: No such file\n", argv);
  }
}

void line_numbering(int *num) {
  printf("%6d\t", *num);
  *num += 1;
}

void print_dollar() { printf("$"); }