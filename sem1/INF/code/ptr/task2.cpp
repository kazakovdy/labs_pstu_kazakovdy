// Вопрос: Что выведет программа?
// Объяснить различие между copy и *ptr.

int a = 12;
int* ptr = &a;
int copy = *ptr;

(*ptr)++;
std::cout << a << " " << copy;