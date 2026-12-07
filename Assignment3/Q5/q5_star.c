/*
 * Q5: Star pattern
 * Programmer: MohiB Haider
 * Date : 28-11-26
 */
#include <stdio.h>

int main(void)
{
    int n,row,col;

    /* ask for N until the user gives an odd number that is at least 3 */
    printf("Enter the value of N (odd, >= 3): ");
    scanf("%d", &n);
    while (n < 3 || n % 2 == 0) {
        printf("N must be an odd number >= 3.\n");
        printf("Enter the value of N (odd, >= 3): ");
        scanf("%d", &n);
    }

    int k = n - 1;
    int width = 4 * k + 1;
    int rows = 3 * k + 1;
    int middle = 2 * k;

    for (row = 0; row < rows; row++) {

        for (col = 0; col < width; col++) {
            int printStar = 0;

            if (row < k) {
                /* top point and its two sides */
                if (col == middle - row || col == middle + row) {
                    printStar = 1;
                }
            } else if (row == k) {
                /* the bar: N stars on each end */
                if (col <= k || col >= 3 * k) {
                    printStar = 1;
                }
            } else if (row <= 2 * k) {
                /* lines coming inwards from the ends of the bar */
                int step = row - k;
                if (col == step || col == width - 1 - step) {
                    printStar = 1;
                }
            } else {
                /* bottom part: outer lines and inner lines */
                int step = row - 2 * k;
                if (col == k - step || col == 3 * k + step) {
                    printStar = 1;                 /* outer branches */
                }
                if (step < k && (col == middle - (2 * step - 1) ||
                                 col == middle + (2 * step - 1))) {
                    printStar = 1;                 /* inner branches */
                }
            }

            if (printStar == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}
