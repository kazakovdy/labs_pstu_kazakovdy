#include <iostream>
#include <cmath>
using namespace std;

const double epsilon = 1e-3;  // требуемая точность

// Функция, корень которой ищем
double f(double x)
{
    return pow(x,3) - 0.2*pow(x,2) + 0.5*x + 1.5;
}

// Итерационная функция: f(x) = 0  =>  x = x - f(x)/4 = phi(x)
double phi(double x)
{
    return x - f(x) / 4;
}

int main()
{
    double x0, x1;
    int step = 0;

    x0 = -1;  // начальное приближение
    cout << "Шаг " << step << ": x = " << x0 << endl;

    x1 = phi(x0);  // первая итерация
    step++;
    cout << "Шаг " << step << ": x = " << x1 << endl;

    // Повторяем, пока соседние приближения не станут близки
    while (fabs(x1 - x0) > epsilon){
        x0 = x1;
        x1 = phi(x0);  // следующее приближение
        step++;
        cout << "Шаг " << step << ": x = " << x1 << endl;
    }

    // Выводим найденное приближение корня
    cout << "Корень: x = " << x1 << endl;
    return 0;
}