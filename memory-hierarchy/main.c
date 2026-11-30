#include <stdio.h>
#include <string.h>

#define L1D_KB    48
#define L1D_BYTES (L1D_KB * 1024)
#define DATA_BYTES (256 * 1024)

char memory[65536] = {};
char data[DATA_BYTES] = {};
char CPU[50]; // cpu name is stored here

void print_str(const char *);
void clear(void);
long long get_value(void);
void print_int(long long);
long long num_sum(long long);
void encode(long long);

int main(void) {
    setbuf(stdin, NULL);

    print_str("insert cpu name: ");
    if (scanf("%49s", CPU) != 1) return -1;
    clear();

    print_str("insert number to encode: ");
    long long sum = num_sum(get_value());
    print_int(sum); // sum
    putchar('\n');
    //print_str("encoded sum:");
    encode(sum); // encoded sum
    return 0;
}

void print_str(const char *s) {
    while (*s != '\0') {
        putchar(*s);
        s++;
    }
}

long long get_value() {
    int ch;
    int sign = 1;
    long long value = 0;
    ch = getchar();

    if (ch == '-') {
        sign = -1;
        ch = getchar();
    }

    while (ch != EOF && ch != '\n') {
        if (ch >= '0' && ch <= '9') {
            value = value * 10 + ch - '0';
        }
        ch = getchar();
    }
    return sign * value;
}

void clear() {
    int c;
    while ((c=getchar()) != '\n' && c != EOF);
}

void print_int(long long num) {
    if (num > 100000) num = 100000;

    if (num < 0) {
        putchar('-');
        if (num / 10 != 0) {
            print_int(-(num / 10));
        }
        putchar(-(num % 10) + '0');
        return;
    }

    if (num / 10 != 0) {
        print_int(num / 10);
    }
    putchar((num % 10) + '0');
}

long long num_sum(long long number) {
    long long sum = 0;
    for (int i = 0; i <= number; i++) {
        sum += i;                               // нагрузка на CPU
        memory[i % 65536] = i % 256;            // запись в RAM (64 КБ)
        data[i % DATA_BYTES] = (sum + i) % 256; // запись в RAM (256 КБ > L1)
    }
    return sum;
}

void encode(long long num) {
    if (num < 0) {
        putchar('-');
        num = -num;
    }

    char digits[20];
    int len = 0;
    if (num == 0) {
        digits[len++] = 0;
    }
    while (num > 0) {
        digits[len++] = num % 10;
        num /= 10;
    }

    int cpu_len = strlen(CPU);

    for (int k = 0; k < len; ++k) {
        int digit = digits[len - 1 - k];
        int shift = (unsigned char)CPU[k % cpu_len];
        putchar((digit + shift) % 10 + '0');
    }

    putchar('\n');
}
shortasd
fsa
floatasdf
alignas(falses)
