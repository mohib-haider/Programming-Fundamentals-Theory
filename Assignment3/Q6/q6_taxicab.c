/*
 * Q6: First N taxicab numbers
 * Programmer: Mohib Haider
 * Date : 28 - 11 - 26
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct{
    unsigned long long sum;
    unsigned long long a;
    unsigned long long b;
} Pair;

int comparePairs(const void *first, const void *second){
    const Pair *p1 = (const Pair *)first;
    const Pair *p2 = (const Pair *)second;
    if (p1->sum < p2->sum) return -1;
    if (p1->sum > p2->sum) return 1;
    if (p1->a < p2->a) return -1;
    if (p1->a > p2->a) return 1;
    return 0;
}

/*
 * Going through the sorted list and looking for sums that appear >=2 times
 * Stops after N of them. If printIt = 1,  it prints them.
 * Returns how many taxicab numbers were found.
 */
int findTaxicabs(Pair *pairs, long long total, unsigned long long maxSum,
                 int n, int printIt){
    int found = 0;
    long long i = 0;
    while (i < total && pairs[i].sum <= maxSum && found < n) {
        long long j = i;
        while (j < total && pairs[j].sum == pairs[i].sum){
            j++;
        }

        if (j - i >= 2){
            found++;
            if (printIt == 1){
                printf("%d. %llu", found, pairs[i].sum);
                for (long long k = i; k < j; k++){
                    printf(" = %llu^3 + %llu^3", pairs[k].a, pairs[k].b);
                }
                printf("\n");
            }
        }
        i = j;
    }
    return found;
}

int main(int argc, char *argv[]){
    if (argc != 2){
        printf("Usage: %s N\n", argv[0]);
        return 1;
    }
    int n = atoi(argv[1]);
    if (n < 1){
        printf("Error: N must be whole number >= 1.\n");
        return 1;
    }

    unsigned long long limit = 10;

    while (1){
        long long total = limit * (limit + 1) / 2;
        Pair *pairs = (Pair *)malloc(total * sizeof(Pair));
        if (pairs == NULL){
            printf("Error: not enough memory.\n");
            return 1;
        }

        long long index = 0;
        for (unsigned long long a = 1; a <= limit; a++){
            for (unsigned long long b = a; b <= limit; b++){
                pairs[index].a = a;
                pairs[index].b = b;
                pairs[index].sum = a * a * a + b * b * b;
                index++;
            }
        }

        qsort(pairs, total, sizeof(Pair), comparePairs);
        unsigned long long maxSum = limit * limit * limit;
        int found = findTaxicabs(pairs, total, maxSum, n, 0);//Counting Numbers
        if (found >= n){
            findTaxicabs(pairs, total, maxSum, n, 1);
            free(pairs);
            break;
        }
        free(pairs);
        limit = limit * 2;
    }

    return 0;
}
