/*
 * Q2: 3D FFT
 *Programmer: Mohib Haider
 * Date : 28 - 11 - 26
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.142
void checkMemory(void *pointer){
    if (pointer == NULL){
        printf("Error: Not Enough Memory.\n");
        exit(1);
    }
}

// 1D FFT for an array of size N (N is a power of 2)
void fft1D(float *real, float *imag, int N){
    int j = 0;
    for (int i = 1; i < N; i++){
        int bit = N / 2;
        while (j & bit){
            j = j ^ bit;
            bit = bit / 2;
        }
        j = j ^ bit;
		// swapping i and j
        if (i < j){
            float temp = real[i];
            real[i] = real[j];
            real[j] = temp;
            temp = imag[i];
            imag[i] = imag[j];
            imag[j] = temp;
        }
    }

    //ombine small FFTs into bigger ones (size 2, 4, 8, ... N) 
    for (int size = 2; size <= N; size = size * 2){
        int half = size / 2;
        double angle = -2.0 * PI / size;
        for (int start = 0; start < N; start = start + size){
            for (int k = 0; k < half; k++) {
                double wReal = cos(angle * k);
                double wImag = sin(angle * k);
                int top = start + k;
                int bottom = start + k + half;
                double tReal = real[bottom] * wReal - imag[bottom] * wImag;
                double tImag = real[bottom] * wImag + imag[bottom] * wReal
                real[bottom] = real[top] - tReal;
                imag[bottom] = imag[top] - tImag;
                real[top] = real[top] + tReal;
                imag[top] = imag[top] + tImag;
            }
        }
    }
}

/* 2D FFT of one N x N sheet: first all rows, then all columns. */
void fft2D(float **real_sheet, float **imag_sheet, int N){
    for (int i = 0; i < N; i++) {
        fft1D(real_sheet[i], imag_sheet[i], N);
    }
    float *colReal = (float *)malloc(N * sizeof(float));
    float *colImag = (float *)malloc(N * sizeof(float));
    checkMemory(colReal);
    checkMemory(colImag);
    for (int col = 0; col < N; col++){
        for (int row = 0; row < N; row++){
            colReal[row] = real_sheet[row][col];
            colImag[row] = imag_sheet[row][col];
        }
        fft1D(colReal, colImag, N);
        for (int row = 0; row < N; row++) {
            real_sheet[row][col] = colReal[row];
            imag_sheet[row][col] = colImag[row];
        }
    }

    free(colReal);
    free(colImag);
}

float ***makeVolume(int n, float **blockPtr){
    float *block = (float *)calloc((size_t)n * n * n, sizeof(float));
    float ***sheets = (float ***)malloc(n * sizeof(float **));
    checkMemory(block);
    checkMemory(sheets);

    for (int z = 0; z < n; z++){
        sheets[z] = (float **)malloc(n * sizeof(float *));
        checkMemory(sheets[z]);
        for (int y = 0; y < n; y++){
            sheets[z][y] = &block[((size_t)z * n + y) * n];
        }
    }

    *blockPtr = block;
    return sheets;
}

void freeVolume(float ***sheets, float *block, int n){
    for (int z = 0; z < n; z++) {
        free(sheets[z]);
    }
    free(sheets);
    free(block);
}

void transposeVolume(float ***oldVol, float ***newVol, int n){
    for (int z = 0; z < n; z++){
        for (int y = 0; y < n; y++){
            for (int x = 0; x < n; x++){
                newVol[z][y][x] = oldVol[x][y][z];
            }
        }
    }
}

int main(int argc, char *argv[]){
    char *fileName = "grid3d.txt";
    if (argc >= 2){
        fileName = argv[1];
    }

    FILE *file = fopen(fileName, "r");
    if (file == NULL){
        printf("Error: cannot open file %s\n", fileName);
        return 1;
    }

    int n;
    fscanf(file, "%d", &n);
    if (n <= 0 || (n & (n - 1)) != 0){
        printf("Error: N must be a power of 2\n");
        fclose(file);
        return 1;
    }

    float *realBlock, *imagBlock;
    float ***real = makeVolume(n, &realBlock);
    float ***imag = makeVolume(n, &imagBlock); 

    for (int z = 0; z < n; z++){
        for (int y = 0; y < n; y++){
            for (int x = 0; x < n; x++){
                if (fscanf(file, "%f", &real[z][y][x]) != 1){
                    printf("Error: the file has too few numbers.\n");
                    fclose(file);
                    return 1;
                }
            }
        }
    }
    fclose(file);

    for (int z = 0; z < n; z++) {
        fft2D(real[z], imag[z], n);
    }

    float *transRealBlock, *transImagBlock;
    float ***transReal = makeVolume(n, &transRealBlock);
    float ***transImag = makeVolume(n, &transImagBlock);
    transposeVolume(real, transReal, n);
    transposeVolume(imag, transImag, n);
    freeVolume(real, realBlock, n);
    freeVolume(imag, imagBlock, n);
    for (int z = 0; z < n; z++) {
        for (int y = 0; y < n; y++) {
            fft1D(transReal[z][y], transImag[z][y], n);
        }
    }

    printf("Magnitude of 3D-FFT spectrum, slice z = 0 (%d x %d):\n", n, n);
    for (int y = 0; y < n; y++){
        for (int x = 0; x < n; x++){
            float re = transReal[0][y][x];
            float im = transImag[0][y][x];
            printf("%9.4f ", sqrt(re * re + im * im));
        }
        printf("\n");
    }

    //Freeing everything 
    freeVolume(transReal, transRealBlock, n);
    freeVolume(transImag, transImagBlock, n);

    return 0;
}
