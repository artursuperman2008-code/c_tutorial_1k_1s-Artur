#include "app.h"
#define N 10       
#define ROWS 4     
#define COLS 5     

int isPrime(int num) {
    if (num <= 1) return 0;
    if (num == 2) return 1;
    if (num % 2 == 0) return 0;

    for (int i = 3; i <= (int)sqrt(num); i += 2) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int main() 
{
    srand((unsigned int)time(NULL));

    // Завдання 1 

    printf("=== Task 1 ===\n");
    double arr[N];
    double diff_arr[N];
    double sum = 0.0;

    printf("masiv:\n");
    for (int i = 0; i < N; i++) 
    {
        arr[i] = (rand() % 31) - 10;
        sum += arr[i];
        printf("%6.2lf ", arr[i]);
    }

    double avg = sum / N;
    printf("\n\nSerednye znachennya = %.2lf\n", avg);

    printf("\nNovyi masiv:\n");
    for (int i = 0; i < N; i++) 
    {
        diff_arr[i] = arr[i] - avg;
        printf("%6.2lf ", diff_arr[i]);
    }
    printf("\n\n");

    // Завдання 2

    printf("=== Task 2 ===\n");
    int matrix[ROWS][COLS];
    int prime_count = 0;
    long prime_sum = 0;

    printf("dvovimirni masiv (matrix) (%dx%d):\n", ROWS, COLS);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix[i][j] = (rand() % 36) - 5;
            printf("%4d ", matrix[i][j]);
        }
        printf("\n");
    }

    printf("\nPoshuk prostih chisel:\n");

    for (int i = 0; i < ROWS; i++) 
    {
        for (int j = 0; j < COLS; j++) 
        {
            int val = matrix[i][j];

            if (isPrime(val)) 
            {
                printf("Chislo %3d -> indeksi [%d][%d]\n", val, i, j);
                prime_count++;
                prime_sum += val;
            }
        }
    }

    if (prime_count > 0) 
    {
        double prime_avg = (double)prime_sum / prime_count;
        printf("\nKilkist prostih chisel: %d\n", prime_count);
        printf("Serednye znachennya prostih chisel: %.2lf\n", prime_avg);
    }
    else 
    {
        printf("\nU matrytsi nemae prostih chisel.\n");
    }

    return 0;
}
