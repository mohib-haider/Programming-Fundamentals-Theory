/*
 * Q5: Star pattern
 * Programmer: Mohib Haider
 * Date : 28 - 11 - 26
 */
#include <stdio.h>

int main(void){
    int n;
    /* ask for N until the user gives an odd number >= 3 */
    printf("Enter N (odd, >= 3): ");
    scanf("%d", &n);
    while (n < 3 || n % 2 == 0) {
        printf("N must be odd number >= 3.\n");
        printf("Enter N (odd, >= 3): ");
        scanf("%d", &n);
    }

    int k = n - 1;
    int width = 4 * k + 1;
    int rows = 3 * k + 1;
    int middle = 2 * k;

    for (int row = 0; row < rows; row++) {

        for (int col = 0; col < width; col++) {
            int printStar = 0;

            if (row < k) {
                // top point and its two sides
                if (col == middle - row || col == middle + row) {
                    printStar = 1;
                }
            } else if (row == k) {
                // the bar: N stars on each end
                if (col <= k || col >= 3 * k) {
                    printStar = 1;
                }
            } else if (row <= 2 * k) {
                // lines coming inwards from the ends of the bar
                int step = row - k;
                if (col == step || col == width - 1 - step) {
                    printStar = 1;
                }
            } else {
                // lines splitting into outer and inner branches 
                int step = row - 2 * k;
                if (col == k - step || col == 3 * k + step) {
                    printStar = 1;                 /* outer branches */
                }
                if (step < k && (col == k + step || col == 3 * k - step)) {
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
