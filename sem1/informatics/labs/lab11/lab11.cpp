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

// Лабораторная работа: линейные списки. Вариант 6.
// Записи содержат ключевое поле типа int. Двунаправленный список.
// Удалить элемент с заданным номером, добавить элемент в начало списка.

#include <iostream>
#include <fstream>
#include <clocale>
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
List* createList()
{
    List* l = new List;
    l->head = NULL;
    l->tail = NULL;
    return l;
}

// Добавление элемента в конец (используется при формировании и восстановлении списка)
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

// 2. Добавление элемента в начало списка
void push_front(List* l, int value)
{
    Element* e = new Element;
    e->data = value;
    e->prev = NULL;
    e->next = l->head;
    if (l->head != NULL)
        l->head->prev = e;
    else
        l->tail = e;
    l->head = e;
}

// 3. Удаление элемента с заданным номером (нумерация с 1)
bool delete_num(List* l, int pos)
{
    if (pos < 1)
        return false;
    Element* e = l->head;
    for (int i = 1; i < pos && e != NULL; i++)
        e = e->next;
    if (e == NULL)
        return false;                 // элемента с таким номером нет

    if (e->prev != NULL)
        e->prev->next = e->next;
    else
        l->head = e->next;
    if (e->next != NULL)
        e->next->prev = e->prev;
    else
        l->tail = e->prev;
    delete e;
    return true;
}

// 4. Печать списка
void printList(List* l)
{
    if (l->head == NULL)
    {
        cout << "Список пустой" << endl;
        return;
    }
    for (Element* e = l->head; e != NULL; e = e->next)
        cout << e->data << " ";
    cout << endl;
}

// 5. Запись списка в файл
bool saveList(List* l, const char* name)
{
    ofstream f(name);
    if (!f)
    {
        cout << "Ошибка открытия файла " << name << endl;
        return false;
    }
    for (Element* e = l->head; e != NULL; e = e->next)
        f << e->data << "\n";
    if (!f)
    {
        cout << "Ошибка записи в файл " << name << endl;
        return false;
    }
    return true;
}

// 6. Уничтожение списка
void destroyList(List* l)
{
    Element* e = l->head;
    while (e != NULL)
    {
        Element* next = e->next;
        delete e;
        e = next;
    }
    l->head = NULL;
    l->tail = NULL;
}

// 7. Восстановление списка из файла
bool loadList(List* l, const char* name)
{
    ifstream f(name);
    if (!f)
    {
        cout << "Ошибка открытия файла " << name << endl;
        return false;
    }
    int value;
    while (f >> value)
        push_back(l, value);
    return true;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    List* list = createList();
    for (int i = 1; i <= 5; i++)
        push_back(list, i * 10);
    cout << "Исходный список:" << endl;
    printList(list);

    cout << "Удаление элемента с номером 3:" << endl;
    if (!delete_num(list, 3))
        cout << "Элемента с таким номером нет" << endl;
    printList(list);

    cout << "Добавление элемента 5 в начало:" << endl;
    push_front(list, 5);
    printList(list);

    saveList(list, "list.txt");
    destroyList(list);
    cout << "Список после уничтожения:" << endl;
    printList(list);

    loadList(list, "list.txt");
    cout << "Список, восстановленный из файла:" << endl;
    printList(list);

    destroyList(list);
    delete list;
    return 0;
}