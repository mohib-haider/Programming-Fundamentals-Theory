/*
 * Q1: Conway's Game of Life
 * Programmer: Mohib Haider
 * Date : 28 - 11 - 26
 */
#include <stdio.h>
#include <stdlib.h>
int **makeGrid(int n){
	int row;
    int **grid = (int **)malloc(n * sizeof(int *));    /* array of row pointers */
    if (grid == NULL){
        return NULL;
    }
    for (row = 0; row < n; row++){
        grid[row] = (int *)calloc(n, sizeof(int));      /* one row of n ints */
        if (grid[row] == NULL){
            return NULL;
        }
    }
    return grid;
}

//Freeing every row and array of rows
void freeGrid(int **grid, int n){
	int row;
    for (row = 0; row < n; row++){
        free(grid[row]);
    }
    free(grid);
}

// Counting how many neighbour cells are alive 
int countAliveNeighbors(int **grid, int n, int row, int col)
{
    int count = 0,i,j;

    for (i = -1; i <= 1; i++){
        for (j = -1; j <= 1; j++){
            if (i == 0 && j == 0){
                continue; 
            }
            int r = row + i;
            int c = col + j;
            if (r >= 0 && r < n && c >= 0 && c < n){
                count = count + grid[r][c];
            }
        }
    }
    return count;
}

// Print the grid: #=alive, .= dead */
void printGrid(int **grid, int n, int generation){
	int row,col;
    printf("Generation %d:\n", generation);
    for (row = 0; row < n; row++) {
        for (col = 0; col < n; col++) {
            if (grid[row][col] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int main(int argc, char *argv[]){
	int row,col,gen;
    //Check that the user gave the file name 
    if (argc != 2){
        printf("Error: please give the input file name.\n");
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL){
        printf("Error: cannot open file %s\n", argv[1]);
        return 1;
    }

    int n, generations;
    fscanf(file, "%d", &n);
    fscanf(file, "%d", &generations);
    if (n <= 0 || generations < 0) {
        printf("Error: N or G in the file is not valid.\n");
        fclose(file);
        return 1;
    }

    // Making the 2 grids
    int **curr_grid = makeGrid(n);
    int **next_grid = makeGrid(n);
    if (curr_grid == NULL || next_grid == NULL) {
        printf("Error: not enough memory.\n");
        fclose(file);
        return 1;
    }

    //reads the starting grid from file
    for (row = 0; row < n; row++){
        for (col = 0; col < n; col++){
            if (fscanf(file, "%d", &curr_grid[row][col]) != 1){
                printf("Error: the file has too few numbers.\n");
                fclose(file);
                return 1;
            }
        }
    }
    fclose(file);

    printGrid(curr_grid, n, 0);
    for (gen = 1; gen <= generations; gen++){

        // working out the next generation
        for (row = 0; row < n; row++){
            for (col = 0; col < n; col++){
                int alive = countAliveNeighbors(curr_grid, n, row, col);

                if (curr_grid[row][col] == 1){
                    if (alive == 2 || alive == 3){
                        next_grid[row][col] = 1;
                    } else {
                        next_grid[row][col] = 0;
                    }
                } else{
                    /* a dead cell comes alive with exactly 3 neighbours */
                    if (alive == 3){
                        next_grid[row][col] = 1;
                    } else {
                        next_grid[row][col] = 0;
                    }
                }
            }
        }

        // new grid becomes the current one
        int **temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;

        printGrid(curr_grid, n, gen);
    }

    //freeing all memory
    freeGrid(curr_grid, n);
    freeGrid(next_grid, n);

    return 0;
}
