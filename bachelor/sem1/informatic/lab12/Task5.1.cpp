#include <iostream>
#include <iomanip>

using namespace std;

double f(double x)
{
    return 0.25 * x * x * x + x - 1.2502;
}

double bisection(double a, double b, double eps)
{
    int n = 0;
    double x = (a + b) / 2;
    bool found = false;
    while(b - a >= eps && !found)
    {
        n++;
        double fx = f(x);
        cout << "Шаг " << n << ": x" << n - 1 << " = ("
             << a << " + " << b << ") / 2 = " << x << endl;
        cout << "f(x" << n - 1 << ") = " << fx << endl;

        if(fx == 0)
        {
            found = true;
        }
        else
        {
            if(f(a) * fx < 0)
            {
                b = x;
            }
            else
            {
                a = x;
            }
            x = (a + b) / 2;
            cout << "[" << a << "; " << b << "]  b - a = "
                 << b - a << endl << endl;
        }
    }

    cout << "x" << n << " = " << x << endl;
    return x;
}

int main()
{
    double a = 0;
    double b = 2;
    double eps = 0.0001;

    cout << "eps = " << eps << endl;
    cout << fixed << setprecision(10);

    double x = bisection(a, b, eps);
    cout << "Корень: " << fixed << setprecision(4) << x << endl;

    return 0;
}