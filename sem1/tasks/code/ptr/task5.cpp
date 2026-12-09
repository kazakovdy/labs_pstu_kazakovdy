// Вопрос: Определить вывод.
// Куда указывает p в конце? Что обозначает r?

using namespace std;
int a = 2, b = 5, c = 8;
int* p = &a;
int& r = a;
int copy = *p;
*p = b;
p = &c;
r = *p;
*p = b + copy;
p = &b;
*p = r - copy;
r++;
cout << a << " " << b << " " << c << " " << copy;