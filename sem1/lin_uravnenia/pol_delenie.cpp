#include <iostream>
#include <cmath>
using namespace std;

const double epsilon = 1e-3;

double f(double x)
{
    return pow(x,3) - 0.2*pow(x,2) + 0.5*x + 1.5;
}

int main()
{
    double a = -1, b = 0;
    int step = 0;

    while (b - a > epsilon) {
        double c = (a + b) / 2;
        step++;

        cout << "\nШаг " << step << endl;
        cout << "a = " << a << ", b = " << b << ", c = " << c << endl;
        cout << "f(c) = " << f(c) << (f(c) > 0 ? " > 0" : " < 0") << endl;
        cout << "(b - a) / 2 = " << (b - a) / 2 << endl;

        if (f(c) * f(b) < 0)
            a = c;
        else
            b = c;
    }

    cout << "\nКорень: x = " << (a + b) / 2 << endl;
    return 0;
}
