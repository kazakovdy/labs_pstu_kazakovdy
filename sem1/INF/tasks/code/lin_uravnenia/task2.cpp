#include <iostream>
#include <cmath>
using namespace std;

const double epsilon = 1e-3;  // требуемая точность

// Функция, корень которой ищем
double f(double x)
{
    return 0.25*pow(x,3) + x - 1.2502;
}

// Производная функции: f'(x) = 0.75x^2 + 1
double df(double x)
{
    return 0.75*pow(x,2) + 1;
}

int main()
{
    double x0, x1;
    x0 = 2;  // начальное приближение

    x1 = x0 - f(x0) / df(x0);  // первый шаг метода

    // Повторяем, пока соседние приближения не станут близки
    while (fabs(x1 - x0) > epsilon){
        x0 = x1;
        x1 = x0 - f(x0) / df(x0);  // касательная в точке x0 пересекает ось X в x1
    }

    // Выводим найденное приближение корня
    cout << x1 << endl;
    return 0;
}