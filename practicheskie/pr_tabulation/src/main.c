#include "app.h"

int main() 
{
    //Табуляція функції y = f(x)
    printf("=== 1. Tabulation y = f(x) ===\n");
    printf("    x    |     y    \n");
    printf("---------+----------\n");

    double a = -3.0, b = 3.0, h = 0.2;

    double min_y = DBL_MAX;

    double max_y = -DBL_MAX;

    int has_valid_y = 0;

    for (double x = a; x <= b + 1e-9; x += h) 
    {
        if (fabs(x) < 1e-9) x = 0.0;

        double y = 0.0;
        int valid = 1;

        if (x <= -1.0 + 1e-9) {
            if (1.0 - x >= 0.0) {
                y = sqrt(1.0 - x);
            }
            else {
                valid = 0;
            }
        }
        else if (x > -1.0 + 1e-9 && x < 1.0 - 1e-9) {
            double arg = x + 2.0;
            if (arg >= -1.0 && arg <= 1.0) {
                y = asin(arg);
            }
            else {
                valid = 0;
            }
        }
        else { 
            y = x + 1.0;
        }

        printf("%8.4lf | ", x);
        if (valid) 
        {
            printf("%9.4lf\n", y);
            if (y < min_y) min_y = y;
            if (y > max_y) max_y = y;
            has_valid_y = 1;
        }
        else 
        {
            printf("ne isnue\n");
        }
    }

    if (has_valid_y) {
        printf("\nMin y = %.4lf\n", min_y);
        printf("Max y = %.4lf\n", max_y);
    }

    //Табуляція функції z = f(x, y)
    printf("\n=== 2. Tabulation z = f(x, y) ===\n");
    printf("    x    |    y    |      z      \n");
    printf("---------+---------+-------------\n");

    double ax = -5.0, bx = 5.0, hx = 0.2;
    double cy = -4.0, dy = 4.0, hy = 0.12;

    double min_z = DBL_MAX;
    double max_z = -DBL_MAX;
    int has_valid_z = 0;

    for (double x = ax; x <= bx + 1e-9; x += hx) {
        if (fabs(x) < 1e-9) x = 0.0;

        for (double y = cy; y <= dy + 1e-9; y += hy) {
            if (fabs(y) < 1e-9) y = 0.0;

            if (fabs(x + y) > 1e-9) {
                double z = exp(y) / (x + y);
                printf("%8.4lf | %7.4lf | %11.4lf\n", x, y, z);

                if (z < min_z) min_z = z;
                if (z > max_z) max_z = z;
                has_valid_z = 1;
            }
            else {
                printf("%8.4lf | %7.4lf | dilennya na 0\n", x, y);
            }
        }
    }

    if (has_valid_z) {
        printf("\nMin z = %.4lf\n", min_z);
        printf("Max z = %.4lf\n", max_z);
    }

    return 0;
}
