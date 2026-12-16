#include <iostream>
#include <cmath>
using namespace std;

const double epsilon = 1e-3;  // требуемая точность

// Функция, корень которой ищем
double f(double x)
{
    return pow(x,3) - 0.2*pow(x,2) + 0.5*x + 1.5;
}

int main()
{
    double a, b, c;
    int step = 0;

    a = -1;  // левая граница отрезка
    b = 0;   // правая граница отрезка

    // Делим отрезок пополам, пока он не станет меньше epsilon
    while (b - a > epsilon){
        c = (a + b) / 2;  // середина отрезка
        step++;
        cout << "Шаг " << step << ": [" << a << "; " << b << "], x = " << c << endl;

        // Если знак меняется на [c; b], корень там
        if(f(b) * f(c) < 0)
            a = c;
        else
            b = c;  // иначе корень на [a; c]
    }

    // Выводим середину итогового отрезка как приближённый корень
    cout << "Корень: x = " << (a + b) / 2 << endl;
    return 0;
}