#include <stdio.h>
#include <string.h>

#define L1D_KB    48u                  /* L1 Data: 48 КБ, sysfs index0/size */
#define L1D_BYTES (L1D_KB * 1024u)
#define DATA_BYTES (256u * 1024u)

char memory[65536] = {};
char data[DATA_BYTES] = {};
char CPU[50];

void clear();
int get_value();
void print_int(int);
long long num_sum(long long);
void encode(int);

int main(void) {
    //setbuf(stdin, NULL); //  не работает

    printf("incert cpu name: ");
    if (scanf("%49s", CPU) != 1) return -1;
    //printf("cpu len %zu\n",strlen(CPU));
    clear();

    int num = get_value();
    int sum = num_sum(num);
    encode(sum);
}

int get_value() {
    int ch;
    int sign = 1;
    int value = 0;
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

void print_int(int num) {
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
    int sum = 0;
    for (int i = 0; i <= number; i++) {
        sum += i;
        memory[i % 65536] = i % 256;
        data[i % DATA_BYTES] = (sum + i) % 256;
    }
    return sum;
}

void encode(int num) {
    if (num < 0) {
        putchar('-');
        num = -num;
    }

    char digits[20];
    int len = 0;
    do {
        digits[len++] = num % 10;
        num /= 10;
    } while (num > 0);

    int cpu_len = strlen(CPU);
    for (int k = 0; k < len; ++k) {
        int digit = digits[len - 1 - k];
        int shift = CPU[k % cpu_len]; // i, 7, -, 0, K, i, ..
        putchar((digit + shift) % 10 + '0');
    }

    putchar('\n');
}
