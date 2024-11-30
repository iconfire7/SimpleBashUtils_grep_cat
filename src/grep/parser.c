#include "parser.h"

void parse_args(int argc, char **argv, bool_opt *opt) {
  int res;
  while ((res = getopt(argc, argv, "e:i:v:c:l:n:h:s:f:o:?")) != -1) {
    switch (res) {
      case 'e':
        opt->e = 1, opt->count_flag_e++;
        opt->flag_cnt++;
        strcat(opt->pattern, optarg);
        strcat(opt->pattern, "|");
        break;
      case 'i':
        opt->i = 1, opt->flag_cnt++;
        break;
      case 'v':
        opt->v = 1, opt->flag_cnt++;
        break;
      case 'c':
        opt->c = 1, opt->flag_cnt++;
        break;
      case 'l':
        opt->l = 1, opt->flag_cnt++;
        break;
      case 'n':
        opt->n = 1, opt->flag_cnt++;
        break;
      case 'h':
        opt->h = 1, opt->flag_cnt++;
        break;
      case 's':
        opt->s = 1, opt->flag_cnt++;
        break;
      case 'f':
        opt->f = 1, opt->flag_cnt++;
        break;
      case 'o':
        opt->o = 1, opt->flag_cnt++;
        break;
      case '?':
        fprintf(stderr, "./s21_grep -eivclnhsfo [file ...]");
        break;
    }
  }
  if (opt->count_flag_e == 0 && !opt->f) not_flag_e(opt, argv);
  if (opt->count_flag_e == 0 && opt->f) parser_flag_f(argv, opt);
  if (opt->pattern[strlen(opt->pattern) - 1] == '|')
    opt->pattern[strlen(opt->pattern) - 1] = '\0';
}

void not_flag_e(bool_opt *opt, char **argv) {
  if (opt->flag_cnt == 0) {
    strcat(opt->pattern, argv[optind]);
  } else {
    strcat(opt->pattern, argv[2]);
  }
  if (opt->flag_cnt == 0) optind++;
}

void parser_flag_f(char **argv, bool_opt *opt) {
  FILE *file = fopen(argv[2], "r");
  if (file != NULL) {
    char line[BUFFER];
    while (fgets(line, BUFFER, file)) {
      if (line[strlen(line) - 1] == '\n') line[strlen(line) - 1] = '\0';
      strcat(opt->pattern, line);
      strcat(opt->pattern, "|");
    }
  } else
    fprintf(stderr, "s21_grep: %s: No such file or directory\n", argv[2]);
  fclose(file);
}