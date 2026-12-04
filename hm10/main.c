/* ENCODING: KOI8-R*/
#include <stdio.h>
#include "stringfunc.h"

#define TEXT_MAX 65536

#define READ_ERR 1
#define ARGV_ERR 2
#define UNKNOWN_ARGV 3
#define UNKNOWN_PATH 4

static int read_stdin(char *buf, int max);

int main(int argc, char *argv[]) {
    // 6 1 10
    //printf("\n\n\n\n");
    if (argc != 2) {
        printf("usage: ./main <option> < input > output\n");
        printf("options: 1, 3, 4, 5\n");
        return ARGV_ERR;
    }

    char text[TEXT_MAX];
    read_stdin(text,TEXT_MAX);

    if (argv[1][0] == '1' && argv[1][1] == '\0') {
        // (1) count number of occurrences for each char in
        count_letters(text);

    } else if (argv[1][0] == '2' && argv[1][1] == '\0') {
        // (2/6) sum of all numbers in text
        printf("%d\n", sum_numbers(text));

    } else if (argv[1][0] == '3' && argv[1][1] == '\0') {
        // (3/1) how many basic words start with last letter of first word
        // basic word - word that contains only text or numbers
        printf("%d\n", count_basic(text));

    } else if (argv[1][0] == '4' && argv[1][1] == '\0') {
        // (4/10) translate russian text to traslit
        print_traslit(text);
    } else {
        printf("unknown option %s\n",argv[1]);
        return UNKNOWN_ARGV;
    }

    return 0;
}

/**
 *
 * @param buf buffer to write text in
 * @param max max size of buffer
 * @return count of successfully red numbers
 */
static int read_stdin(char *buf, int max) {
    int i = 0;
    int ch;

    while (i < max - 1 && (ch = getchar()) != EOF) {
        buf[i] = (char)ch;
        i++;
    }
    buf[i] = '\0';

    return i;
}
