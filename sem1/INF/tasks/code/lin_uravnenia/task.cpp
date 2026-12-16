#include <iostream>
#include <cmath>
using namespace std;

const double epsilon = 1e-3;  // требуемая точность

// Функция, корень которой ищем
double f(double x)
{
    return 0.25*pow(x,3) + x - 1.2502;
}

int main()
{
    double a, b, c;
    a = 0;  // левая граница отрезка
    b = 2;  // правая граница отрезка

    // Делим отрезок пополам, пока он не станет меньше epsilon
    while (b - a > epsilon){
        c = (a + b) / 2;  // середина отрезка

        // Если знак меняется на [c; b], корень там
        if(f(b) * f(c) < 0)
            a = c;
        else
            b = c;  // иначе корень на [a; c]
    }

    // Выводим середину итогового отрезка как приближённый корень
    cout << (a + b) / 2 << endl;
    return 0;
}