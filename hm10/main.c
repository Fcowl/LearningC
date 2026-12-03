/* ENCODING: UTF-8 */
#include <stdio.h>
#include "stringfunc.h"

#define READ_ERR 1
#define ARGV_ERR 2
#define UNKNOWN_ARGV 3
#define UNKNOWN_PATH 4


int main(int argc, char *argv[]) {
    // 6 1 10
    //printf("\n\n\n\n");

    //count_letters("wwweer");
    if (argc <= 1) {
        printf("usage: ./main <path> [argv] < input > output\n");
        return ARGV_ERR;
    }


    if (*argv[1] == '2') { // count number of occurrences for each char in ascii
        if (argc!=3) {
            printf("expexted text input with option 2\n");
            return ARGV_ERR;
        }
        count_letters(argv[2]);
    } else if (*argv[1] == '3') { // sum of all numbers in text
        if (argc!=3) {
            printf("expexted text input with option 3\n");
            return ARGV_ERR;
        }
        printf("%d\n",sum_numbers(argv[2]));
    } else if (*argv[1] == '4') { // Подсчитать, сколько базовых слов начинается с последней буквы первого слова.

    }

    return 0;
}

