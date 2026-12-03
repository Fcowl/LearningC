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
        used_chars[(unsigned char)text[i]] +=1;
    }

    for (int i = 1; i < 256; i++) {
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

int count_basic(char *text) {
    // Базовое слово ? максимальная последовательность символов, состоящая только из букв и цифр
    // Подсчитать, сколько базовых слов начинается с последней буквы первого слова.
    int word_num = 0;
    char last_letter = 0;
    int counter = 0;
    for (int i = 0 ; i < len_text(text)-1 ;i++) {
        if (text[i] == ' ') {
            if (++word_num == 1) last_letter = text[i-1];
            if (last_letter==text[i+1]) counter++;
        }
    }
    return counter;
}

void print_traslit(char *text) {
    const char *table[33][2] = {
        {"а", "a"},  {"б", "b"},  {"в", "v"},  {"г", "g"},
        {"д", "d"},  {"е", "e"},  {"ё", "yo"}, {"ж", "zh"},
        {"з", "z"},  {"и", "i"},  {"й", "y"},  {"к", "k"},
        {"л", "l"},  {"м", "m"},  {"н", "n"},  {"о", "o"},
        {"п", "p"},  {"р", "r"},  {"с", "s"},  {"т", "t"},
        {"у", "u"},  {"ф", "f"},  {"х", "kh"}, {"ц", "ts"},
        {"ч", "ch"}, {"ш", "sh"}, {"щ", "shch"},{"ъ", ""},
        {"ы", "y"},  {"ь", ""},   {"э", "e"},  {"ю", "yu"},
        {"я", "ya"}
    };

    int text_len = len_text(text);

    for (int i = 0; i < text_len; ) {
        const char *lat = 0;   // 0 = не нашли

        for (int t_index = 0; t_index < 33; t_index++) {
            if (text[i] == table[t_index][0][0] &&
                text[i + 1] == table[t_index][0][1]) {
                lat = table[t_index][1];
                break;
                }
        }

        if (lat != 0) {
            printf("%s", lat);
            i += 2;            // русская буква = 2 байта
        } else {
            putchar(text[i]);
            i += 1;            // ascii, пробел, знак = 1 байт
        }
    }
    putchar('\n');
}