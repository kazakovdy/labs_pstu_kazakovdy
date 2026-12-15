// Вариант 6, решение на ОДНОСВЯЗНОМ списке (ключевое поле int).
// Удалить элемент с заданным номером, добавить элемент в начало списка.

#include <iostream>
#include <fstream>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

struct Node {
    int key;
    Node* next;
};

struct List {
    Node* head;
    Node* tail;
};

// 1. Создание пустого списка
List createList() {
    List list;
    list.head = nullptr;
    list.tail = nullptr;
    return list;
}

// Вспомогательная: добавление в конец (первичное заполнение, чтение из файла)
void addToEnd(List& list, int key) {
    Node* node = new Node{ key, nullptr };
    if (list.tail)
        list.tail->next = node;
    else
        list.head = node;
    list.tail = node;
}

// 2. Добавление элемента в начало списка
void addToBegin(List& list, int key) {
    Node* node = new Node{ key, list.head };
    list.head = node;
    if (!list.tail)
        list.tail = node;
}

// 3. Удаление элемента с заданным номером (нумерация с 1)
bool removeByNumber(List& list, int number) {
    if (number < 1 || !list.head)
        return false;

    Node* del;
    if (number == 1) {
        del = list.head;
        list.head = del->next;
        if (!list.head)
            list.tail = nullptr;
    } else {
        // ищем элемент №(number-1), он должен иметь следующий
        Node* prev = list.head;
        for (int i = 1; prev && i < number - 1; i++)
            prev = prev->next;
        if (!prev || !prev->next)
            return false;
        del = prev->next;
        prev->next = del->next;
        if (del == list.tail)
            list.tail = prev;
    }
    delete del;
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
    destroyList(list);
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
    const char* fileName = "singly_list.txt";

    List list = createList();
    cout << "Пустой список после создания: ";
    printList(list);

    for (int k : { 10, 20, 30, 40, 50 })
        addToEnd(list, k);
    cout << "Исходный список: ";
    printList(list);

    addToBegin(list, 5);
    cout << "После добавления 5 в начало: ";
    printList(list);

    addToBegin(list, 1);
    cout << "После добавления 1 в начало: ";
    printList(list);

    int number = 3;
    if (removeByNumber(list, number))
        cout << "После удаления элемента №" << number << ": ";
    else
        cout << "Элемента №" << number << " нет. Список: ";
    printList(list);

    number = 100;
    if (!removeByNumber(list, number))
        cout << "Элемента №" << number << " в списке нет" << endl;

    if (saveToFile(list, fileName))
        cout << "Список записан в файл " << fileName << endl;
    else
        cout << "Ошибка записи в файл" << endl;

    destroyList(list);
    cout << "После уничтожения: ";
    printList(list);

    if (loadFromFile(list, fileName)) {
        cout << "Список восстановлен из файла: ";
        printList(list);
    } else {
        cout << "Ошибка чтения файла" << endl;
    }

    destroyList(list);
    cout << "После финального уничтожения: ";
    printList(list);

    return 0;
}