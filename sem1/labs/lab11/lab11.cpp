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
    Element* tail;
};

// 1. Создание пустого списка
List CreateList()
{
    return { NULL, NULL };
}

// 2. Добавление в начало
void push_front(List* l, int value)
{
    Element* e = new Element;
    e->data = value;
    e->prev = NULL;
    e->next = l->head;

    if (l->head != NULL)
        l->head->prev = e;      // старая голова указывает назад на новый элемент
    else
        l->tail = e;            // список был пустой: e и голова, и хвост
    l->head = e;
}

// вспомогательная: добавление в конец (для восстановления из файла)
void push_back(List* l, int value)
{
    Element* e = new Element;
    e->data = value;
    e->next = NULL;
    e->prev = l->tail;

    if (l->tail != NULL)
        l->tail->next = e;
    else
        l->head = e;
    l->tail = e;
}

// 3. Удаление элемента с номером pos (нумерация с 1)
bool delete_num(List* l, int pos)
{
    if (pos < 1) return false;

    Element* e = l->head;
    for (int i = 1; i < pos && e != NULL; i++)
        e = e->next;
    if (e == NULL) return false;        // номер больше длины списка

    if (e->prev != NULL)
        e->prev->next = e->next;
    else
        l->head = e->next;              // удаляем голову

    if (e->next != NULL)
        e->next->prev = e->prev;
    else
        l->tail = e->prev;              // удаляем хвост

    delete e;
    return true;
}

// 4. Печать
void PrintSpisok(List* l)
{
    if (l->head == NULL)
    {
        cout << "Список пустой" << endl;
        return;
    }
    for (Element* p = l->head; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;
}

// 5. Запись в файл
bool SaveToFile(List* l, const char* filename)
{
    ofstream f(filename);
    if (!f) return false;
    for (Element* p = l->head; p != NULL; p = p->next)
        f << p->data << endl;
    return true;
}

// 6. Уничтожение списка
void DestroyList(List* l)
{
    Element* p = l->head;
    while (p != NULL)
    {
        Element* next = p->next;        // запомнить до delete
        delete p;
        p = next;
    }
    l->head = NULL;
    l->tail = NULL;
}

// 7. Восстановление из файла
bool LoadFromFile(List* l, const char* filename)
{
    ifstream f(filename);
    if (!f) return false;
    int x;
    while (f >> x)
        push_back(l, x);
    return true;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    const char* fname = "list.txt";

    List l = CreateList();
    PrintSpisok(&l);                    // Список пустой

    push_front(&l, 10);
    PrintSpisok(&l);                    // 10
    push_front(&l, 20);
    PrintSpisok(&l);                    // 20 10
    push_front(&l, 30);
    PrintSpisok(&l);                    // 30 20 10
    push_front(&l, 40);
    PrintSpisok(&l);                    // 40 30 20 10

    delete_num(&l, 2);
    PrintSpisok(&l);                    // 40 20 10

    SaveToFile(&l, fname);
    DestroyList(&l);
    PrintSpisok(&l);                    // Список пустой

    LoadFromFile(&l, fname);
    PrintSpisok(&l);                    // 40 20 10

    DestroyList(&l);
    return 0;
}