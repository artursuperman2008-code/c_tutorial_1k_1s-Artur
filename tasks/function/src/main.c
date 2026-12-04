#include "app.h"

typedef double (*func_t)(double);
typedef double (*root_m_t)(func_t, double, double, double, int*);
typedef double (*quad_m_t)(func_t, double, double, int);

double horner(const double a[], int n, double x) 
{
    double res = a[0];
    int i;
    for (i = 1; i <= n; ++i) res = res * x + a[i];
    return res;
}

double f_eq(double x) { return 2.0 * x - asin(x) - 0.1; }
double df_eq(double x) { return 2.0 - 1.0 / sqrt(1.0 - x * x); }
double phi_eq(double x) { return (asin(x) + 0.1) / 2.0; }

double bisection(func_t f, double a, double b, double eps, int* cn) 
{
    double x = 0;
    for (*cn = 0; fabs(b - a) > eps; ++(*cn)) 
    {
        x = (a + b) / 2.0;
        if (f(a) * f(x) < 0) b = x; else a = x;
    }
    return (a + b) / 2.0;
}

double chord(func_t f, double a, double b, double eps, int* cn) 
{
    double x0 = a, x = b;
    for (*cn = 0; fabs(x - x0) > eps; ++(*cn)) 
    {
        x0 = x;
        x = a - f(a) * (b - a) / (f(b) - f(a));
        if (f(a) * f(x) < 0) b = x; else a = x;
    }
    return x;
}

double secant(func_t f, double a, double b, double eps, int* cn) 
{
    double x = 0, x0;
    *cn = 0;
    do 
    {
        x0 = x;
        x = a - f(a) * (b - a) / (f(b) - f(a));
        if (f(a) * f(x) < 0) b = x; else a = x;
        ++(*cn);
    } while (fabs(x - x0) > eps);
    return x;
}

double simple_iter(func_t phi, double x, double eps, int* cn) 
{
    double x0;
    *cn = 0;
    do { x0 = x; x = phi(x0); ++(*cn); } while (fabs(x - x0) > eps);
    return x;
}

double newton_root(double x, func_t f, func_t g, int* cn, double eps) 
{
    double x0 = 0;
    for (*cn = 0; fabs(x - x0) > eps; ++(*cn)) 
    {
        x0 = x;
        x -= f(x) / g(x);
    }
    return x;
}

double f_int(double z) { return (sqrt(z) - 1.0) * (sqrt(z) - 1.0); }

double rect_l(func_t f, double a, double b, int N) 
{
    double h = (b - a) / N, S = 0; int i;
    for (i = 0; i < N; ++i) S += f(a + i * h);
    return h * S;
}

double rect_r(func_t f, double a, double b, int N) 
{
    double h = (b - a) / N, S = 0; int i;
    for (i = 1; i <= N; ++i) S += f(a + i * h);
    return h * S;
}

double quad_central(func_t f, double a, double b, int N) 
{
    double h = (b - a) / N, S = 0; int i;
    for (i = 0; i < N; ++i) S += f(a + (i + 0.5) * h);
    return h * S;
}

double trapezoid(func_t f, double a, double b, int N) 
{
    double h = (b - a) / N, S = 0.5 * (f(a) + f(b)); int i;
    for (i = 1; i < N; ++i) S += f(a + i * h);
    return h * S;
}

double simpson(func_t f, double a, double b, int N) 
{
    double h = (b - a) / N, S = f(a) + f(b); int i;
    for (i = 1; i < N; ++i) S += (i % 2 == 0 ? 2.0 : 4.0) * f(a + i * h);
    return h * S / 3.0;
}

int main() 
{
    int i, cn;
    double eps = 1e-5;

    double coeffs[] = { 2.0, -6.0, 2.0, -1.0 };
    printf("1. Horner P(3) = %.4f\n\n", horner(coeffs, 3, 3.0));

    printf("2. Rivnyannya 2x - arcsin(x) - 0.1 = 0 na [0, 0.5]:\n");
    root_m_t r_methods[] = { bisection, chord, secant };
    const char* r_names[] = { "Bisektsiyi", "Khord", "Sichnykh" };

    for (i = 0; i < 3; ++i) 
    {
        double x = r_methods[i](f_eq, 0.0, 0.5, eps, &cn);
        printf("%-20s: x = %.8f (iter: %d)\n", r_names[i], x, cn);
    }
    printf("%-20s: x = %.8f (iter: %d)\n", "Prostoyi iteratsiyi", simple_iter(phi_eq, 0.25, eps, &cn), cn);
    printf("%-20s: x = %.8f (iter: %d)\n\n", "Dotychnykh (Nyutona)", newton_root(0.25, f_eq, df_eq, &cn, eps), cn);

    double exact = (23.0 - 16.0 * sqrt(2.0)) / 6.0;
    printf("3. Intehral na [1, 2] (tochne = %.8f):\n", exact);

    quad_m_t q_methods[] = { rect_l, rect_r, quad_central, trapezoid, simpson };
    const char* q_names[] = { "Livi pryamokutnyky", "Pravi pryamokutnyky", "Tsentralni pryamok.", "Trapetsiy", "Parabol (Simpsona)" };

    for (i = 0; i < 5; ++i) 
    {
        int N = 4;
        double S = q_methods[i](f_int, 1.0, 2.0, N), S0 = 0;
        for (; fabs(S - S0) > eps; ) 
        { 
            S0 = S;
            S = q_methods[i](f_int, 1.0, 2.0, N *= 2);
        }
        printf("%-20s: S = %.8f | poh. = %.8f | N = %d\n", q_names[i], S, fabs(exact - S), N);
    }

    return 0;
}

