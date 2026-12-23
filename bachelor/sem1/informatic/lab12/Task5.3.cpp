#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

double phi(double x)
{
    return 1.2502 - 0.25 * x * x * x;
}

double iterations(double x, double eps)
{
    double x0;
    int n = 0;

    cout << "x0 = " << x << endl << endl;
    do
    {
        x0 = x;
        n++;
        x = phi(x0);

        cout << "Шаг " << n << ": x" << n << " = phi(x" << n - 1
             << ") = " << x << endl;
        cout << "|x" << n << " - x" << n - 1 << "| = "
             << fabs(x - x0) << endl << endl;
    }
    while(fabs(x - x0) > eps);

    return x;
}

int main()
{
    double a = 0.0;
    double b = 2.0;
    double x0 = (a + b) / 2.0;
    double eps = 0.0001;

    cout << fixed << setprecision(10);
    cout << "eps = " << eps << endl;

    double x = iterations(x0, eps);
    cout << "Корень: " << fixed << setprecision(4) << x << endl;

    return 0;
}
