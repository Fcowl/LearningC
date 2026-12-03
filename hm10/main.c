/* ENCODING: UTF-8 */
#include <stdio.h>
#include "stringfunc.h"

#define MAX_TEXT 1048576  /* 1 МиБ, статический буфер */


static int read_stdin(char *buf, int max);


int main(int argc, char *argv[]) {
    static char text[MAX_TEXT];
    int text_len;

    if (argc <= 1) {
        fprintf(stderr, "Используйте: ./main <маршрут> [параметр] < input > output\n");
        return ARGV_ERR;
    }

    /* Сначала проверяем маршрут, чтобы не читать stdin для чужого варианта. */
    if (!text_equal(argv[1], "1") &&
        !text_equal(argv[1], "2/6") &&
        !text_equal(argv[1], "3/1") &&
        !text_equal(argv[1], "4/10")) {
        fprintf(stderr, "маршрут не входит в вариант\n");
        return ROUTE_ERR;
    }

    if (argc > 2) {                 /* у задач варианта нет параметра */
        fprintf(stderr, "лишний аргумент командной строки\n");
        return ARGV_ERR;
    }

    text_len = read_stdin(text, MAX_TEXT);
    if (text_len < 0) {
        fprintf(stderr, "ошибка чтения входных данных\n");
        return READ_ERR;
    }

    if (text_equal(argv[1], "1")) {
        count_letters(text);
    } else if (text_equal(argv[1], "2/6")) {
        printf("%d\n", sum_numbers(text));
    } else if (text_equal(argv[1], "3/1")) {
        printf("%d\n", count_basic(text));
    } else if (text_equal(argv[1], "4/10")) {
        print_traslit(text);
    }

    return 0;
}

/* Читает весь stdin в buf. Возвращает длину или -1 при ошибке/переполнении. */
static int read_stdin(char *buf, int max) {
    int len = 0;
    int ch;

    while ((ch = getchar()) != EOF) {
        if (len >= max - 1) {
            return -1;          /* текст не помещается в буфер */
        }
        buf[len] = (char)ch;
        len++;
    }

    if (ferror(stdin)) {
        return -1;              /* ошибка чтения потока */
    }

    buf[len] = '\0';
    return len;
}
