#include "parser.h"

void parse_args(int argc, char **argv, bool_opt *opt) {
  int res;
  static struct option long_options[] = {
      {"number-nonblank", 0, NULL, 'b'},
      {"number", 0, NULL, 'n'},
      {"squeeze-blank", 0, NULL, 's'},
  };
  while ((res = getopt_long(argc, argv, "b:e:n:s:t:v:E:T:?", long_options,
                            NULL)) != -1) {
    switch (res) {
      case 'b':
        opt->b = 1;
        break;
      case 'e':
        opt->e = 1;
        opt->v = 1;
        break;
      case 'v':
        opt->v = 1;
        break;
      case 't':
        opt->t = 1;
        opt->v = 1;
        break;
      case 'n':
        opt->n = 1;
        break;
      case 's':
        opt->s = 1;
        break;
      case 'E':
        opt->e = 1;
        break;
      case 'T':
        opt->t = 1;
        break;
      case '?':
        fprintf(stderr, "./s21_cat -benstvET [file ...]");
        break;
    }
  }
}