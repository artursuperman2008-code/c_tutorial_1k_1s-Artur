#include "app.h"
#define Q(x, n) (pow((x), 4.0) * (2.0 * (n) + 1.0) / (2.0 * (n) + 3.0))

double f23(double x) 
{
    if (fabs(x) < 1e-9) return 0.0;
    double sum = 0.0, a = x * x;
    int n = 0;
    while (fabs(a) > 0.0001) 
    {
        sum += a;
        a *= Q(x, n++);
    }
    return sum;
}

int main() 
{
    FILE* fp = fopen("result.txt", "w");

    if (!fp) 
    {
        perror("Error opening file");
        return -1;
    }

    double a = -0.8, b = 0.8, h = 0.2;
    double x, y, prev_y = 0.0, min_y = 1e9, max_y = -1e9, integral = 0.0;
    int first = 1;

    fprintf(fp, "%-10s", "x");
    for (x = a; x <= b + 1e-9; x += h) 
    {
        fprintf(fp, "%10.2f", fabs(x) < 1e-9 ? 0.0 : x);
    }

    fprintf(fp, "\n%-10s", "y");
    for (x = a; x <= b + 1e-9; x += h) 
    {
        y = f23(fabs(x) < 1e-9 ? 0.0 : x);
        fprintf(fp, "%10.3f", y);

        if (y < min_y) min_y = y;
        if (y > max_y) max_y = y;
        if (!first) integral += 0.5 * (prev_y + y) * h;

        prev_y = y;
        first = 0;
    }

    fprintf(fp, "\n%-10s", "");
    for (x = a; x <= b + 1e-9; x += h) 
    {
        y = f23(fabs(x) < 1e-9 ? 0.0 : x);
        if (fabs(y - max_y) < 1e-9) fprintf(fp, "%10s", "Max");
        else if (fabs(y - min_y) < 1e-9) fprintf(fp, "%10s", "Min");
        else fprintf(fp, "%10s", "");
    }

    fprintf(fp, "\n\nIntegral [%.1f, %.1f]   %.4f\n", a, b, integral);

    fclose(fp);
    printf("Done!\n");
    system("notepad result.txt");
    return 0;
}
