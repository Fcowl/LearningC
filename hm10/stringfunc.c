#include "stringfunc.h"

#include <stdio.h>


static int len_text(char *text) {
    for (int i = 0 ;; i++) {
        if (text[i] == '\0') return i;
    }
}

void count_letters(char *text) {
    unsigned char used_chars[256] = {0};
    int text_len = len_text(text);
    for (int i = 0; i <= text_len; i++) {
        used_chars[(int)text[i]] +=1;
    }

    for (int i = 1; i <= 256; i++) {
        if (used_chars[i] != 0) {
            printf("%c:%d\n",i,used_chars[i]);
        }
    }
}

static int is_num(char ch) {
    if (ch >= '0' && ch <= '9') return 1;
    return 0;
}

static int to_int(char ch) {
    return ch-'0';
}

int sum_numbers(char *text) {
    int text_len = len_text(text);
    int sum = 0;
    for (int i = 0; i <=text_len; i++ ) {
        if (is_num(text[i])) {
            sum+=to_int(text[i]);
        }
    }
    return sum;
}

void is_basic(char *text) { // Базовое слово — максимальная последовательность символов, состоящая только из букв и цифр
    int word_num = 0;
    char *prev_word = text;
    for (int i = 0 ; i < len_text(text);i++) {
        if (text[i] == ' ') {
            *prev_word = text[i];
            // todo this
        }
    }
}