#include <stdio.h>

int add(int a, int b) {
    return a + b;
}

int sub(int a, int b) {
    return a - b;
}

int main() {
    int (*fp)(int, int) = NULL;

    fp = &add;
    printf("add: %d\n", fp(3, 5));

    fp = sub;
    printf("sub: %d\n", fp(10, 4));

    return 0;
}
