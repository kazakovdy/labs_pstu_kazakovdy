// Вопрос: Что выведет код?
// Меняется ли copy при изменении r и s?

using namespace std;
int a = 5, b = 8;
int& r = a;
int& s = a;
int copy = a;
r = b;
s += 2;
b = copy;
cout << a << " " << b << " "
     << r << " " << s << " " << copy;