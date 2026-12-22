#include <iostream>
using namespace std;

// Комплексное число: re + im * i
struct Complex {
    double re;
    double im;
};

// а) вычитание вещественных чисел
double subtract(double a, double b) {
    return a - b;
}

// б) вычитание комплексных чисел
Complex subtract(const Complex& a, const Complex& b) {
    Complex result;
    result.re = a.re - b.re;
    result.im = a.im - b.im;
    return result;
}

// Вывод комплексного числа в виде a + bi / a - bi
void print(const Complex& z) {
    cout << z.re << (z.im < 0 ? " - " : " + ")
         << (z.im < 0 ? -z.im : z.im) << "i";
}

int main() {
    // а) вещественные числа
    double x, y;
    cout << "=== Вычитание вещественных чисел ===" << endl;
    cout << "Введите два вещественных числа через пробел (например: 5.5 2.3): ";
    cin >> x >> y;
    cout << x << " - " << y << " = " << subtract(x, y) << "\n\n";

    // б) комплексные числа
    Complex z1, z2;
    cout << "=== Вычитание комплексных чисел ===" << endl;
    cout << "Комплексное число задаётся двумя числами: действительная и мнимая часть." << endl;
    cout << "Введите первое комплексное число (например: 3 4 для 3+4i): ";
    cin >> z1.re >> z1.im;
    cout << "Введите второе комплексное число (например: 1 2 для 1+2i): ";
    cin >> z2.re >> z2.im;

    Complex diff = subtract(z1, z2);

    cout << "(";  print(z1);   cout << ") - (";
    print(z2);    cout << ") = ";
    print(diff);  cout << "\n";

    return 0;
}