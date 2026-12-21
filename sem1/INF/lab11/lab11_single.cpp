// Вариант 6. ОДНОСВЯЗНЫЙ список (ключевое поле int).
// Добавить элемент в начало, удалить элемент с заданным номером.
#include <iostream>
#include <fstream>
using namespace std;

struct Node {
    int key;
    Node* next;
};

struct List {
    Node* head;
};

// 1. Создание (пустой список)
List createList() {
    return { nullptr };
}

// 2. Добавление в начало
void addToBegin(List& list, int key) {
    list.head = new Node{ key, list.head };
}

// 3. Удаление элемента с номером number (нумерация с 1)
bool removeByNumber(List& list, int number) {
    if (number < 1 || list.head == nullptr)
        return false;

    Node* del = list.head;
    if (number == 1) {
        list.head = del->next;
    } else {
        Node* prev = list.head;
        for (int i = 2; i < number && prev->next; i++)
            prev = prev->next;
        del = prev->next;
        if (del == nullptr)
            return false;               // номер больше длины списка
        prev->next = del->next;
    }
    delete del;
    return true;
}

// 4. Печать
void printList(const List& list) {
    if (list.head == nullptr) {
        cout << "Список пустой" << endl;
        return;
    }
    for (Node* p = list.head; p; p = p->next)
        cout << p->key << " ";
    cout << endl;
}

// 5. Запись в файл (в порядке от головы к хвосту)
void saveToFile(const List& list, const char* fileName) {
    ofstream out(fileName);
    for (Node* p = list.head; p; p = p->next)
        out << p->key << endl;
}

// 6. Уничтожение
void destroyList(List& list) {
    while (list.head) {
        Node* next = list.head->next;
        delete list.head;
        list.head = next;
    }
}

// 7. Восстановление из файла (порядок сохраняется)
void loadFromFile(List& list, const char* fileName) {
    ifstream in(fileName);
    Node* last = nullptr;
    int key;
    while (in >> key) {
        Node* node = new Node{ key, nullptr };
        if (last)
            last->next = node;
        else
            list.head = node;
        last = node;
    }
}

int main() {
    List list = createList();
    printList(list);

    addToBegin(list, 10);  printList(list);
    addToBegin(list, 20);  printList(list);
    addToBegin(list, 30);  printList(list);       // 30 20 10

    removeByNumber(list, 2);  printList(list);    // 30 10

    saveToFile(list, "list.txt");
    destroyList(list);
    printList(list);                              // Список пустой

    loadFromFile(list, "list.txt");
    printList(list);                              // 30 10

    destroyList(list);
    return 0;
}
