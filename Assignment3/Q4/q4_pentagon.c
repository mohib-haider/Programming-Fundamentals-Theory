/*
 * Q4: Pentagon pattern
 * Programmer: Mohib Haider
 * Date : 28 - 11 - 26
 */
#include <stdio.h>

int main(void){
    int n;

    // Asking for N until the user gives an odd number >=3 */
    printf("Enter N (odd, >= 3): ");
    scanf("%d", &n);
    while (n < 3 || n % 2 == 0) {
        printf("N must be odd number and >= 3.\n");
        printf("Enter the value of N (odd, >= 3): ");
        scanf("%d", &n);
    }

    int k = n - 1;
    int width = 4 * k + 1;        // number of columns
    int rows = 2 * k + 1;         // number of rows
    int middle = 2 * k;           // middle column 

    for (int row = 0; row < rows; row++) {

        for (int col = 0; col < width; col++) {
            int printStar = 0;     /* 1 means "print a star here" */

            if (row <= k) {
                /* upper half: stars on the left and right sides,
                   2 columns further out every row */
                if (col == middle - 2 * row || col == middle + 2 * row) {
                    printStar = 1;
                }
            } else {
                /* lower half: stars move 1 column inwards every row */
                int step = row - k;
                if (col == step || col == width - 1 - step) {
                    printStar = 1;
                }
                /* last row: the whole flat bottom side */
                if (row == rows - 1 && col >= k && col <= 3 * k
                    && (col - k) % 2 == 0) {
                    printStar = 1;
                }
            }

            if (printStar == 1){
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}
