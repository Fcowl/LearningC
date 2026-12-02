/* ENCODING: UTF-8 */
#include <stdio.h>

#define READ_ERR 1
#define ARGV_ERR 2
#define UNGNOWN_ARGV 3
#define UNKNOWN_PATH 4


int main(int argc, char *argv[]) {
    // 6 1 10
    if (argc <= 1) {
        printf("usage: ./main <path> [argv] < input > output");
        return 1;
    }


    return 0;
}

