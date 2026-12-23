#include <iostream>
#include <math.h>
#include <iomanip>

using namespace std;

double f(double x)
{
    return 0.25 * x * x * x + x - 1.2502;
}

double df(double x)
{
    return 0.75 * x * x + 1;
}

double ddf(double x)
{
    return 1.5 * x;
}

double newton(double a, double b, double eps)
{
    double x = a;
    if(f(b) * ddf(b) > 0)
    {
        x = b;
    }

    double x0;
    int n = 0;
    cout << "x0 = " << x << endl << endl;
    do
    {
        x0 = x;
        n++;
        double fx = f(x0);
        double dfx = df(x0);
        x = x0 - fx / dfx;

        cout << "Шаг " << n << ": f(x" << n - 1 << ") = " << fx
             << ", f'(x" << n - 1 << ") = " << dfx << endl;
        cout << "x" << n << " = " << x0 << " - (" << fx << ") / " << dfx
             << " = " << x << endl;
        cout << "|x" << n << " - x" << n - 1 << "| = " << fabs(x - x0) << endl << endl;
    }
    while(fabs(x - x0) >= eps);

    return x;
}

int main()
{
    double a = 0;
    double b = 2;
    double eps = 0.0001;

    cout << "eps = " << eps << endl;
    cout << fixed << setprecision(10);

    double x = newton(a, b, eps);
    cout << "Корень: " << fixed << setprecision(4) << x << endl;

    return 0;
}