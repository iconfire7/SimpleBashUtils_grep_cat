#ifndef PARSER_H
#define PARSER_H

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct options {
  int b;
  int e;
  int n;
  int s;
  int t;
  int v;
} bool_opt;

void parse_args(int argc, char **argv, bool_opt *opt);
void exclution(char *argv, bool_opt *opt);
void line_numbering(int *num);
void print_dollar();

#endif  // PARSER_H