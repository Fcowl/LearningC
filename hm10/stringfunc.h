#ifndef STRINGFUNC_H
#define STRINGFUNC_H

/* Коды завершения программы. */
#define READ_ERR 1
#define ARGV_ERR 2
#define PARAM_ERR 3
#define ROUTE_ERR 4

void count_letters(const char *text);
int sum_numbers(const char *text);
int count_basic(const char *text);
void print_traslit(const char *text);

int text_equal(const char *a, const char *b);

#endif
