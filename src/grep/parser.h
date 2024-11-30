#ifndef PARSER_H
#define PARSER_H

#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define BUFFER 10000

typedef struct options {
  int e;
  int i;
  int v;
  int c;
  int l;
  int n;
  int h;
  int s;
  int f;
  int o;
  char pattern[BUFFER];
  char str[BUFFER];
  int count_flag_e;
  int flag_cnt;
} bool_opt;

void parse_args(int argc, char **argv, bool_opt *opt);
void exclution(char *argv[], int argc, bool_opt *opt);
int count_files(int argc, bool_opt *opt);
void not_flag_e(bool_opt *opt, char **argv);
void print_line(char *argv[], int cnt_files, bool_opt *opt, int flag, int *cnt,
                int *flag_l, int *count_n);
void o_flag(bool_opt *opt, regex_t RE, regmatch_t S, int match, int cnt_files,
            char *argv[]);
void flag_e_v_i_f(char *argv[], int cnt_files, bool_opt *opt, int flag);
void flag_h(char *argv[], int cnt_files, bool_opt *opt, int flag, int *count_n);
void parser_flag_f(char **argv, bool_opt *opt);

#endif  // PARSER_H