#include "parser.h"

int main(int argc, char **argv) {
  bool_opt opt = {0};

  if (argc > 1)
    parse_args(argc, argv, &opt);
  else
    fprintf(stderr, "./s21_grep -eivclnhsfo [file ...]");
  while (argc > optind) {
    exclution(argv, argc, &opt);
    optind++;
  }

  return 0;
}
