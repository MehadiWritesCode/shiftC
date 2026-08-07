#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("Enter a number : \n");
    int x;
    scanf("%d", &x);
    printf("Enter another number : \n");
    int y;
    scanf("%d", &y);
if (((x % 2) == 0)) {
        printf("Even\n");
    }
    for (int i = 1; (i < x); i = (i + 1)) {
if (((i % 2) == 0)) {
            continue;
        } else {
            printf("Odd number\n");
        }
    }
    return 0;
}
