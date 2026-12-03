#include "stringfunc.h"

#include <stdio.h>

#define MAX_SYMBOLS 1024


/* Длина строки в байтах. */
static int len_text(const char *text) {
    int i = 0;
    while (text[i] != '\0') i++;
    return i;
}

/* Сравнение двух строк. */
int text_equal(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

/* Поиск символа в строке. */
static int find_char(const char *text, char ch) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == ch) return i;
    }
    return -1;
}

static int is_num(char ch) {
    return ch >= '0' && ch <= '9';
}

static int to_int(char ch) {
    return ch - '0';
}

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

/* Длина буквы в байтах UTF-8: 1 — латиница, 2 — кириллица, 0 — не буква. */
static int letter_len(const char *text) {
    unsigned char b1 = (unsigned char)text[0];
    unsigned char b2 = (unsigned char)text[1];

    if (b1 < 0x80) {
        if (find_char("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz",
                      (char)b1) >= 0) {
            return 1;
        }
        return 0;
    }

    if (b1 == 0xD0) {
        if ((b2 >= 0x90 && b2 <= 0xAF) ||   /* А..Я */
            (b2 >= 0xB0 && b2 <= 0xBF) ||   /* а..п */
            b2 == 0x81) {                   /* Ё */
            return 2;
        }
    }
    if (b1 == 0xD1) {
        if ((b2 >= 0x80 && b2 <= 0x8F) ||   /* р..я */
            b2 == 0x91) {                   /* ё */
            return 2;
        }
    }
    return 0;
}

/* Длина символа базового слова в байтах: буква или цифра, иначе 0. */
static int word_char_len(const char *text) {
    int l = letter_len(text);
    if (l > 0) return l;
    if (is_num(text[0])) return 1;
    return 0;
}

static int is_word_char(const char *text) {
    return word_char_len(text) > 0;
}

static int is_upper(const char *text) {
    unsigned char b1 = (unsigned char)text[0];
    unsigned char b2 = (unsigned char)text[1];

    if (b1 >= 'A' && b1 <= 'Z') return 1;
    if (b1 == 0xD0 && ((b2 >= 0x90 && b2 <= 0xAF) || b2 == 0x81)) return 1;
    return 0;
}

/* Копирование n байт и завершающий ноль. */
static void copy_bytes(char *dst, const char *src, int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
    dst[n] = '\0';
}

/* Пропуск разделителей: пробельных и любых не-букв/не-цифр. */
static int skip_separators(const char *text, int pos, int length) {
    while (pos < length) {
        if (is_space(text[pos])) {
            pos++;
        } else if (!is_word_char(text + pos)) {
            pos++;
        } else {
            break;
        }
    }
    return pos;
}

/* Декодирование одного UTF-8 символа; *len — длина в байтах. */
static int utf8_decode(const char *text, int *len) {
    unsigned char b1 = (unsigned char)text[0];

    if (b1 < 0x80) {
        *len = 1;
        return b1;
    }
    if ((b1 & 0xE0) == 0xC0 && text[1] != '\0') {
        *len = 2;
        return ((b1 & 0x1F) << 6) | ((unsigned char)text[1] & 0x3F);
    }
    if ((b1 & 0xF0) == 0xE0 && text[1] != '\0' && text[2] != '\0') {
        *len = 3;
        return ((b1 & 0x0F) << 12) |
               (((unsigned char)text[1] & 0x3F) << 6) |
               ((unsigned char)text[2] & 0x3F);
    }
    if ((b1 & 0xF8) == 0xF0 && text[1] != '\0' && text[2] != '\0' && text[3] != '\0') {
        *len = 4;
        return ((b1 & 0x07) << 18) |
               (((unsigned char)text[1] & 0x3F) << 12) |
               (((unsigned char)text[2] & 0x3F) << 6) |
               ((unsigned char)text[3] & 0x3F);
    }
    *len = 1;
    return b1;
}

/* Задача 1: подсчитать, сколько раз каждый символ встречается в тексте.
   Порядок вывода: по возрастанию кода символа.
   Символ понимается как UTF-8-символ: кириллица считается одним символом,
   а не двумя байтами. */
void count_letters(const char *text) {
    struct char_stat {
        int code;
        int count;
        char bytes[5];
    };
    struct char_stat stats[MAX_SYMBOLS];
    int n = 0;
    int length = len_text(text);

    for (int i = 0; i < length; ) {
        int sym_len = 0;
        int code = utf8_decode(text + i, &sym_len);
        int found = -1;

        for (int j = 0; j < n; j++) {
            if (stats[j].code == code) {
                found = j;
                break;
            }
        }

        if (found >= 0) {
            stats[found].count++;
        } else if (n < MAX_SYMBOLS) {
            stats[n].code = code;
            stats[n].count = 1;
            copy_bytes(stats[n].bytes, text + i, sym_len);
            n++;
        }

        i += sym_len;
    }

    /* Сортировка по возрастанию кода символа (выбором). */
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (stats[j].code < stats[min].code) min = j;
        }
        if (min != i) {
            struct char_stat tmp = stats[i];
            stats[i] = stats[min];
            stats[min] = tmp;
        }
    }

    for (int i = 0; i < n; i++) {
        if (stats[i].code == '\n') {
            printf("\\n\t%d\n", stats[i].count);
        } else if (stats[i].code == '\t') {
            printf("\\t\t%d\n", stats[i].count);
        } else if (stats[i].code == '\r') {
            printf("\\r\t%d\n", stats[i].count);
        } else {
            printf("%s\t%d\n", stats[i].bytes, stats[i].count);
        }
    }
}

/* Задача 2/6: найти сумму всех цифр в тексте. */
int sum_numbers(const char *text) {
    int length = len_text(text);
    int sum = 0;

    for (int i = 0; i < length; i++) {
        if (is_num(text[i])) {
            sum += to_int(text[i]);
        }
    }
    return sum;
}

/* Задача 3/1: подсчитать, сколько базовых слов начинается с последней буквы
   первого слова. Базовое слово — последовательность букв и цифр.
   Учитываются все слова, включая первое. Регистр учитывается. */
int count_basic(const char *text) {
    int length = len_text(text);
    int pos = 0;

    pos = skip_separators(text, pos, length);
    if (pos >= length) return 0;

    int first_start = pos;
    while (pos < length) {
        int wl = word_char_len(text + pos);
        if (wl == 0) break;
        pos += wl;
    }
    int first_end = pos;

    /* Ищем последнюю букву в первом слове. */
    int last_pos = -1;
    int last_len = 0;
    for (int i = first_start; i < first_end; ) {
        int l = letter_len(text + i);
        if (l > 0) {
            last_pos = i;
            last_len = l;
            i += l;
        } else {
            i += 1;
        }
    }

    if (last_pos < 0) return 0;

    int counter = 0;
    pos = 0;
    while (pos < length) {
        pos = skip_separators(text, pos, length);
        if (pos >= length) break;

        int word_start = pos;
        while (pos < length) {
            int wl = word_char_len(text + pos);
            if (wl == 0) break;
            pos += wl;
        }

        int first_len = letter_len(text + word_start);
        if (first_len > 0 && first_len == last_len) {
            int same = 1;
            for (int i = 0; i < last_len; i++) {
                if (text[word_start + i] != text[last_pos + i]) {
                    same = 0;
                    break;
                }
            }
            if (same) counter++;
        }
    }

    return counter;
}

/* Индекс буквы в таблице транслита (0..32) или -1, если буква не русская. */
static int translit_index(unsigned char b1, unsigned char b2) {
    if (b1 == 0xD0) {
        if (b2 == 0x81) return 6;                              /* Ё */
        if (b2 >= 0x90 && b2 <= 0x95) return b2 - 0x90;        /* А..Е */
        if (b2 >= 0x96 && b2 <= 0x9F) return b2 - 0x90 + 1;    /* Ж..П */
        if (b2 >= 0xA0 && b2 <= 0xAF) return 17 + (b2 - 0xA0); /* Р..Я */
        if (b2 >= 0xB0 && b2 <= 0xB5) return b2 - 0xB0;        /* а..е */
        if (b2 >= 0xB6 && b2 <= 0xBF) return b2 - 0xB0 + 1;    /* ж..п */
    }
    if (b1 == 0xD1) {
        if (b2 == 0x91) return 6;                              /* ё */
        if (b2 >= 0x80 && b2 <= 0x8F) return 17 + (b2 - 0x80); /* р..я */
    }
    return -1;
}

/* Задача 4/10: преобразовать русский текст в транслит.
   Таблица соответствий задана массивом table.
   Регистр сохраняется: Ж -> Zh, Щ -> Shch.
   ъ и ь дают пустую строку. */
void print_traslit(const char *text) {
    static const char *table[33][2] = {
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

    int length = len_text(text);

    for (int i = 0; i < length; ) {
        int index = translit_index((unsigned char)text[i],
                                   (unsigned char)text[i + 1]);

        if (index >= 0) {
            const char *lat = table[index][1];

            if (is_upper(text + i) && lat[0] != '\0') {
                putchar(lat[0] - 'a' + 'A');
                printf("%s", lat + 1);
            } else {
                printf("%s", lat);
            }
            i += 2;
        } else {
            putchar(text[i]);
            i++;
        }
    }
}
