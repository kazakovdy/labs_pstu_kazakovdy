#include <iostream>
#include <cmath>
using namespace std;

const double epsilon = 1e-3;

double f(double x)
{
    return pow(x,3) - 0.2*pow(x,2) + 0.5*x + 1.5;
}

double df(double x)
{
    return 3*pow(x,2) - 0.4*x + 0.5;
}

int main()
{
    double a = -1, b = 0;
    double x0, x1 = -1;
    double dx = 1;
    int step = 0;

    while (dx > epsilon) {
        double c = (a + b) / 2;
        step++;

        cout << "\nШаг " << step << endl;
        cout << "a = " << a << ", b = " << b << ", c = " << c << endl;
        cout << "f(c) = " << f(c) << (f(c) > 0 ? " > 0" : " < 0") << endl;
        cout << "(b - a) / 2 = " << (b - a) / 2 << endl;

        x0 = x1;
        x1 = x0 - f(x0) / df(x0); /// формулы
        dx = fabs(x1 - x0);
        cout << "x = " << x1 << ", |x1 - x0| = " << dx << endl;

        if (f(x1) < 0)
            a = x1;
        else
            b = x1;
    }

    cout << "\nКорень: x = " << x1 << endl;
    return 0;
}
