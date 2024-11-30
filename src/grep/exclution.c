#include "parser.h"

void exclution(char *argv[], int argc, bool_opt *opt) {
  FILE *file = fopen(argv[optind], "r");
  regex_t reg;
  regmatch_t S;
  int flag, files_count, count = 0, flag_l = 0, count_n = 0;
  files_count = count_files(argc, opt);
  if (file != NULL) {
    if (opt->i) {
      regcomp(&reg, opt->pattern, REG_EXTENDED | REG_ICASE);
    } else {
      regcomp(&reg, opt->pattern, REG_EXTENDED);
    }
    while (fgets(opt->str, BUFFER, file) != NULL) {
      flag = regexec(&reg, opt->str, 1, &S, 0);
      print_line(argv, files_count, opt, flag, &count, &flag_l, &count_n);
      o_flag(opt, reg, S, flag, files_count, argv);
    }
    if (opt->c) {
      if (files_count > 1) {
        printf("%s:%d\n", argv[optind], count);
      } else {
        printf("%d\n", count);
      }
    }
    regfree(&reg);
    if (opt->l && flag_l) printf("%s\n", argv[optind]);
  } else {
    if (!opt->s) printf("grep: %s: No such file or directory\n", argv[optind]);
  }
  fclose(file);
}

int count_files(int argc, bool_opt *opt) {
  int cnt;
  if (opt->e) {
    cnt = argc - 1 - (opt->count_flag_e) * 2;
  } else {
    cnt = argc - opt->flag_cnt - 2;
  }
  return cnt;
}

void print_line(char *argv[], int cnt_files, bool_opt *opt, int flag, int *cnt,
                int *flag_l, int *count_n) {
  (*count_n)++;
  if (!flag && !opt->e && !opt->i && !opt->v && !opt->c && !opt->l && !opt->n &&
      !opt->h && !opt->f && !opt->o) {
    if (cnt_files > 1) {
      printf("%s:%s", argv[optind], opt->str);
    } else {
      printf("%s", opt->str);
    }
  }
  flag_e_v_i_f(argv, cnt_files, opt, flag);
  if (!flag && opt->h) printf("%s", opt->str);
  flag_h(argv, cnt_files, opt, flag, count_n);
  if (!flag) (*cnt)++;
  if (!flag) (*flag_l) = 1;
}

void o_flag(bool_opt *opt, regex_t RE, regmatch_t S, int match, int cnt_files,
            char *argv[]) {
  if (!match && opt->o && !opt->l && !opt->c) {
    char *pointer = opt->str;
    while ((regexec(&RE, pointer, 1, &S, 0) == 0)) {
      if (cnt_files > 1) {
        printf("%s:%.*s\n", argv[optind], (int)(S.rm_eo - S.rm_so),
               pointer + S.rm_so);
      } else
        printf("%.*s\n", (int)(S.rm_eo - S.rm_so), pointer + S.rm_so);
      pointer += S.rm_eo;
    }
  }
}

void flag_e_v_i_f(char *argv[], int cnt_files, bool_opt *opt, int flag) {
  if ((!flag && (opt->e || opt->i || opt->f)) || (opt->v && flag)) {
    if (cnt_files > 1) {
      printf("%s:%s", argv[optind], opt->str);
    } else {
      printf("%s", opt->str);
    }
  }
}

void flag_h(char *argv[], int cnt_files, bool_opt *opt, int flag,
            int *count_n) {
  if (!flag && opt->n) {
    if (cnt_files > 1) {
      printf("%s:%d:%s", argv[optind], (*count_n), opt->str);
    } else {
      printf("%d:%s", (*count_n), opt->str);
    }
  }
}