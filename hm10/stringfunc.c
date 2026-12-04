#include "stringfunc.h"
#include <stdio.h>


/**
     * @brief counts length of text,
     * @param text text to count
     * @return length
*/
int len_text(const char *text) {
    for (int i = 0 ;; i++) {
        if (text[i] == '\0') return i;
    }
}

/**
 * @brief counts and prints letters for task 1
 * @param text text to count
 * @return void
 */
void count_letters(const char *text) {
    unsigned counts[256] = {0};
    int text_len = len_text(text);

    for (int i = 0; i < text_len; i++) {
        counts[(unsigned char)text[i]]++;
    }

    for (int i = 0; i < 256; i++) {
        if (counts[i] == 0) continue;

        if (i == ' ') {
            printf("space: %d\n", counts[i]);
        } else if (i == '\n') {
            printf("\\n: %d\n", counts[i]);
        } else if (i >= 32 && i != 127) {
            printf("%c: %d\n", i, counts[i]);
        }
    }
}

/**
 * @brief checks if char is number
 * @param ch char to check
 * @return true if number - false if not
 */
int is_num(char ch) {
    if (ch >= '0' && ch <= '9') return 1;
    return 0;
}

/**
 * @brief converts char num to int num
 * @param ch char to convert
 * @return converted char
 */
int to_int(char ch) {
    return ch-'0';
}

/**
 * @brief counts sum of numbers in text
 * @param text text in which to find
 * @return int sum of numbers in text
 */
int sum_numbers(const char *text) {
    int text_len = len_text(text);
    int sum = 0;
    for (int i = 0; i < text_len; i++ ) {
        if (is_num(text[i])) {
            sum+=to_int(text[i]);
        }
    }
    return sum;
}

/**
 * @brief function for task 3
 * @param text text in which to count
 * @return amount of words that qualify the condition
 */
int count_basic(const char *text) {
    int word_num = 0;
    char const_last_letter = 0;
    int counter = 0;
    for (int i = 0 ; i < len_text(text)-1 ;i++) {
        if (text[i] == ' ' || text[i] == '\n') {
            word_num++;
            if (word_num == 1) {
                const_last_letter = text[i-1];
                //printf("%c",const_last_letter);
            }
            if (const_last_letter == text[i+1]) {
                counter++;
            }
        }
    }
    return counter;
}

/**
 * @brief translates text to traslit and prints it
 * @param text text to translate
 */
void print_traslit(const char *text) {
    const char *table[66][2] = {
        {"Á", "a"},  {"Â", "b"},  {"×", "v"},  {"Ç", "g"},
        {"Ä", "d"},  {"Å", "e"},  {"£", "yo"}, {"Ö", "zh"},
        {"Ú", "z"},  {"É", "i"},  {"Ê", "y"},  {"Ë", "k"},
        {"Ì", "l"},  {"Í", "m"},  {"Î", "n"},  {"Ï", "o"},
        {"Ð", "p"},  {"Ò", "r"},  {"Ó", "s"},  {"Ô", "t"},
        {"Õ", "u"},  {"Æ", "f"},  {"È", "kh"}, {"Ã", "ts"},
        {"Þ", "ch"}, {"Û", "sh"}, {"Ý", "shch"},{"ß", ""},
        {"Ù", "y"},  {"Ø", ""},   {"Ü", "e"},  {"À", "yu"},
        {"Ñ", "ya"},

        {"á", "A"},  {"â", "B"},  {"÷", "V"},  {"ç", "G"},
        {"ä", "D"},  {"å", "E"},  {"³", "Yo"}, {"ö", "Zh"},
        {"ú", "Z"},  {"é", "I"},  {"ê", "Y"},  {"ë", "K"},
        {"ì", "L"},  {"í", "M"},  {"î", "N"},  {"ï", "O"},
        {"ð", "P"},  {"ò", "R"},  {"ó", "S"},  {"ô", "T"},
        {"õ", "U"},  {"æ", "F"},  {"è", "Kh"}, {"ã", "Ts"},
        {"þ", "Ch"}, {"û", "Sh"}, {"ý", "Shch"},{"ÿ", ""},
        {"ù", "Y"},  {"ø", ""},   {"ü", "E"},  {"à", "Yu"},
        {"ñ", "Ya"}
    };

    for (int i = 0; text[i] != '\0'; i++) {
        const char *lat = 0;   // 0 = not found

        for (int t_index = 0; t_index < 66; t_index++) {
            if (text[i] == table[t_index][0][0]) {
                lat = table[t_index][1];
                break;
            }
        }

        if (lat != 0) {
            printf("%s", lat);
        } else {
            putchar((unsigned char)text[i]);
        }
    }
    putchar('\n');
}