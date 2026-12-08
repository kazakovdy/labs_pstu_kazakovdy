// Вопрос: Определить вывод программы.
// На что в конце указывают p и q? Что обозначает r?

using namespace std;
int a = 4, b = 9;
int* p = &a;
int* q = p;
int& r = *p;
p = &b;
*q += *p;
*p = r - 3;
q = p;
*q += r;
cout << a << " " << b << " " << r;