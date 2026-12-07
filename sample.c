#include <stdio.h>

void printResult(int value) {
    printf("Result: %d\n", value);
}

int compute(int a, int b) {
    int sum = a + b;
    printResult(sum);
    return sum;
}

void initConfig() {
    printf("Init\n");
}

int main() {
    initConfig();
    compute(3, 5);
    return 0;
}
