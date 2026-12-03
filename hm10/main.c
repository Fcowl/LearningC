/* ENCODING: UTF-8 */
#include <stdio.h>
#include "stringfunc.h"


#define READ_ERR 1
#define ARGV_ERR 2
#define UNKNOWN_ARGV 3
#define UNKNOWN_PATH 4

static int read_stdin(char *buf, int max);

int main(int argc, char *argv[]) {
    // 6 1 10
    //printf("\n\n\n\n");


    if (argc <= 1) {
        printf("usage: ./main <path> [argv] < input > output\n");
        printf("options: 1-5");
        return ARGV_ERR;
    }


    if (*argv[1] == '1') { // (1) count number of occurrences for each char in ascii
        if (argc!=3) {
            printf("expected text input with option 1\n");
            return ARGV_ERR;
        }
        count_letters(argv[2]);

    } else if (*argv[1] == '3') { //(2/6) sum of all numbers in text
        if (argc!=3) {
            printf("expected text input with option 2\n");
            return ARGV_ERR;
        }
        printf("%d\n",sum_numbers(argv[2]));

    } else if (*argv[1] == '4') { // (3/1) Подсчитать, сколько базовых слов начинается с последней буквы первого слова.
        if (argc!=3) {
            printf("expected text input with option 3\n");
            return ARGV_ERR;
        }
        printf("%d\n",count_basic(argv[2]));

    } else if (*argv[1] == '5') { //(4/10) Преобразовать русский текст в транслит.
        if (argc!=3) {
            printf("expected text input with option 4\n");
            return ARGV_ERR;
        }
        print_traslit(argv[2]);
    }


    return 0;
}

