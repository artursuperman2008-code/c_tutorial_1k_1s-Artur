#include "app.h"

//a(n)=x^(4n+2)
//a(0)=x^(4*0+2)/(2*0+1)=x^2
//a(n+1)=x^(4(n+1)+2)/(2(n+1)+1)=x^(4n+6)/(2n+3)
//q(n)=a(n+1)/a(n)=x^(4n+6)/(2n+3)*((2n+1)/x^(4n+2))=x^(4n+6)/x^(4n+2)*(2n+1)/(2n+3)
//q(n)=x^4*(2n+1)/(2n+3)
//a(1)=x^6/3

#define Q(x, n) (pow((x), 4.0) * (2.0 * (n) + 1.0) / (2.0 * (n) + 3.0))

int main() 
{
    double a = -0.8, b = 0.8; 
    int k = 9;                
    double h = (b - a) / (k - 1);
    int N = 5;                
    double eps = 0.0001;      

    printf("   x    |   S (N=5)   | S (E=0.0001)|  Tochne f(x) | Pohybka\n");
    printf("--------+-------------+-------------+--------------+--------------\n");

    for (int i = 0; i < k; i++) 
    {
        double x = a + i * h;
        if (fabs(x) < 1e-9) x = 0.0; 

        double S_N = 0.0;
        double term = x * x;
        for (int n = 0; n < N; n++) 
        {
            S_N += term;
            term *= Q(x, n);
        }

        double S_eps = 0.0;
        term = x * x;
        int n = 0;
        if (fabs(x) > 1e-9) 
        {
            while (fabs(term) > eps) 
            {
                S_eps += term;
                term *= Q(x, n);
                n++;
            }
        }

        double exact = 0.5 * log(fabs((x * x + 1.0) / (x * x - 1.0)));

        printf("%7.2f | %11.6f | %11.6f | %12.6f | %12.6f\n",
            x, S_N, S_eps, exact, fabs(exact - S_eps));
    }

    return 0;
}


