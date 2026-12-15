// ----- разработать следующие функции ------
// 1.	Создание списка.
// 2.	Добавление элемента в список (в соответствии со своим вариантом).
// 3.	Удаление элемента из списка (в соответствии со своим вариантом).
// 4.	Печать списка.
// 5.	Запись списка в файл.
// 6.	Уничтожение списка.
// 7.	Восстановление списка из файла.

// ----- Порядок выполнения работы -----

// 1.	Написать функцию для создания списка. Функция может создавать пустой список, а затем добавлять в него элементы.
// 2.	Написать функцию для печати списка. Функция должна предусматривать вывод сообщения, если список пустой.
// 3.	Написать функции для удаления и добавления элементов списка в соответствии со своим вариантом.
// 4.	Выполнить изменения в списке и печать списка после каждого изменения.
// 5.	Написать функцию для записи списка в файл.
// 6.	Написать функцию для уничтожения списка.
// 7.	Записать список в файл, уничтожить его и выполнить печать (при печати должно быть выдано сообщение "Список пустой").
// 8.	Написать функцию для восстановления списка из файла.
// 9.	Восстановить список и распечатать его.
// 10.	Уничтожить список.

// ----- Вариант  6 -----
// Записи в линейном списке содержат ключевое поле типа int. Сформировать двунаправленный список.
// Удалить из него элемент с заданным номером, добавить элемент в начало списка.
#include <iostream>
#include <fstream>
using namespace std;

struct Element
{
    int data;
    Element* next;
    Element* prev;
};

struct List
{
    Element* head;
};

List CreateList()
{
    return { NULL };
}

void push_front(List* l, int value)
{
    Element* e = new Element;
    e->data = value;
    e->prev = NULL;
    e->next = l->head;
    if (l->head != NULL)
        l->head->prev = e;
    l->head = e;
}

void delete_num(List* l, int pos)
{
    Element* e = l->head;
    for (int i = 1; i < pos; i++)
        e = e->next;

    if (e->prev != NULL)
        e->prev->next = e->next;
    else
        l->head = e->next;

    if (e->next != NULL)
        e->next->prev = e->prev;

    delete e;
}

void PrintSpisok(List* l)
{
    if (l->head == NULL)
        cout << "Список пустой" << endl;

    for (Element* p = l->head; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;
}

// пишем с конца в начало, потому что при загрузке
// push_front переворачивает порядок и всё встанет на свои места
void SaveToFile(List* l, const char* filename)
{
    ofstream f(filename);
    Element* last = NULL;
    for (Element* p = l->head; p != NULL; p = p->next)
        last = p;
    for (Element* p = last; p != NULL; p = p->prev)
        f << p->data << endl;
}

void DestroyList(List* l)
{
    while (l->head != NULL)
    {
        Element* next = l->head->next;
        delete l->head;
        l->head = next;
    }
}

void LoadFromFile(List* l, const char* filename)
{
    ifstream f(filename);
    int x;
    while (f >> x)
        push_front(l, x);
}

int main()
{
    setlocale(LC_ALL, "Russian");

    List l = CreateList();
    PrintSpisok(&l);

    push_front(&l, 10);
    PrintSpisok(&l);
    push_front(&l, 20);
    PrintSpisok(&l);
    push_front(&l, 30);
    PrintSpisok(&l);

    delete_num(&l, 2);          // удаляем 2-й элемент
    PrintSpisok(&l);            // 30 10

    SaveToFile(&l, "list.txt");
    DestroyList(&l);
    PrintSpisok(&l);            // Список пустой

    LoadFromFile(&l, "list.txt");
    PrintSpisok(&l);            // 30 10

    DestroyList(&l);
    return 0;
}