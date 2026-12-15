// Вариант 6: двунаправленный список с ключевым полем int.
// Удаление элемента с заданным номером, добавление элемента в начало списка.

#include <iostream>
#include <fstream>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

struct Node {
    int key;
    Node* prev;
    Node* next;
};

struct List {
    Node* head;
    Node* tail;
};

// 1. Создание (пустого) списка
List createList() {
    List list;
    list.head = nullptr;
    list.tail = nullptr;
    return list;
}

// Вспомогательная функция: добавление в конец (для первичного заполнения)
void addToEnd(List& list, int key) {
    Node* node = new Node{ key, list.tail, nullptr };
    if (list.tail)
        list.tail->next = node;
    else
        list.head = node;
    list.tail = node;
}

// 2. Добавление элемента в начало списка
void addToBegin(List& list, int key) {
    Node* node = new Node{ key, nullptr, list.head };
    if (list.head)
        list.head->prev = node;
    else
        list.tail = node;
    list.head = node;
}

// 3. Удаление элемента с заданным номером (нумерация с 1)
bool removeByNumber(List& list, int number) {
    if (number < 1)
        return false;

    Node* cur = list.head;
    for (int i = 1; cur && i < number; i++)
        cur = cur->next;

    if (!cur)
        return false; // элемента с таким номером нет

    if (cur->prev)
        cur->prev->next = cur->next;
    else
        list.head = cur->next;

    if (cur->next)
        cur->next->prev = cur->prev;
    else
        list.tail = cur->prev;

    delete cur;
    return true;
}

// 4. Печать списка
void printList(const List& list) {
    if (!list.head) {
        cout << "Список пустой" << endl;
        return;
    }
    for (Node* cur = list.head; cur; cur = cur->next)
        cout << cur->key << " ";
    cout << endl;
}

// 5. Запись списка в файл
bool saveToFile(const List& list, const char* fileName) {
    ofstream out(fileName);
    if (!out)
        return false;
    for (Node* cur = list.head; cur; cur = cur->next)
        out << cur->key << "\n";
    return true;
}

// 6. Уничтожение списка
void destroyList(List& list) {
    Node* cur = list.head;
    while (cur) {
        Node* next = cur->next;
        delete cur;
        cur = next;
    }
    list.head = nullptr;
    list.tail = nullptr;
}

// 7. Восстановление списка из файла
bool loadFromFile(List& list, const char* fileName) {
    ifstream in(fileName);
    if (!in)
        return false;
    destroyList(list); // на случай, если список не пуст
    int key;
    while (in >> key)
        addToEnd(list, key);
    return true;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    const char* fileName = "list.txt";

    // Создание списка и первичное заполнение
    List list = createList();
    cout << "Пустой список после создания: ";
    printList(list);

    for (int k : { 10, 20, 30, 40, 50 })
        addToEnd(list, k);
    cout << "Исходный список: ";
    printList(list);

    // Добавление в начало
    addToBegin(list, 5);
    cout << "После добавления 5 в начало: ";
    printList(list);

    addToBegin(list, 1);
    cout << "После добавления 1 в начало: ";
    printList(list);

    // Удаление по номеру
    int number = 3;
    if (removeByNumber(list, number))
        cout << "После удаления элемента №" << number << ": ";
    else
        cout << "Элемента №" << number << " нет. Список: ";
    printList(list);

    number = 100;
    if (!removeByNumber(list, number))
        cout << "Элемента №" << number << " в списке нет" << endl;

    // Запись в файл, уничтожение, печать
    if (saveToFile(list, fileName))
        cout << "Список записан в файл " << fileName << endl;
    else
        cout << "Ошибка записи в файл" << endl;

    destroyList(list);
    cout << "После уничтожения: ";
    printList(list);

    // Восстановление из файла
    if (loadFromFile(list, fileName)) {
        cout << "Список восстановлен из файла: ";
        printList(list);
    } else {
        cout << "Ошибка чтения файла" << endl;
    }

    // Финальное уничтожение
    destroyList(list);
    cout << "После финального уничтожения: ";
    printList(list);

    return 0;
}