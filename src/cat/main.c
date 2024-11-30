#include "parser.h"

int main(int argc, char **argv) {
  bool_opt opt = {0};

  if (argc > 1)
    parse_args(argc, argv, &opt);
  else
    fprintf(stderr, "./s21_cat -benstvET [file ...]\n");

  for (int i = 0; i < argc; i++) {
    if ((argv[i][0] != '-' || (argv[i][0] != '-' && argv[i][1] == '-')) &&
        i != 0) {
      exclution(argv[i], &opt);
    }
  }

  return 0;
}