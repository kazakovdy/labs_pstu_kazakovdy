// Вариант 6. ДВУНАПРАВЛЕННЫЙ список (ключевое поле int).
// Добавить элемент в начало, удалить элемент с заданным номером.
#include <iostream>
#include <fstream>
using namespace std;

struct Node {
    int key;
    Node* prev;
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
    Node* node = new Node{ key, nullptr, list.head };
    if (list.head)
        list.head->prev = node;
    list.head = node;
}

// 3. Удаление элемента с номером number (нумерация с 1)
bool removeByNumber(List& list, int number) {
    if (number < 1)
        return false;

    Node* del = list.head;
    for (int i = 1; i < number && del; i++)
        del = del->next;
    if (del == nullptr)
        return false;                   // номер больше длины списка

    if (del->prev)
        del->prev->next = del->next;
    else
        list.head = del->next;
    if (del->next)
        del->next->prev = del->prev;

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

// 5. Запись в файл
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
        Node* node = new Node{ key, last, nullptr };
        if (last)
            last->next = node;
        else
            list.head = node;
        last = node;
    }
}

int main() {
    List list = createList();

    cout << "=== Двунаправленный список ===" << endl;
    cout << "Исходный (пустой) список: ";
    printList(list);

    int n;
    cout << "Сколько элементов добавить в начало списка? ";
    if (!(cin >> n) || n < 0) {
        cout << "Ошибка: количество должно быть неотрицательным числом" << endl;
        destroyList(list);
        return 1;
    }
    for (int i = 0; i < n; i++) {
        int key;
        cout << "Введите значение элемента " << i + 1 << ": ";
        if (!(cin >> key)) {
            cout << "Ошибка ввода значения" << endl;
            destroyList(list);
            return 1;
        }
        addToBegin(list, key);
    }
    cout << "Список после добавления (от головы к хвосту): ";
    printList(list);

    int number;
    cout << "Введите номер элемента для удаления (нумерация с 1): ";
    if (!(cin >> number)) {
        cout << "Ошибка ввода номера" << endl;
        destroyList(list);
        return 1;
    }
    if (removeByNumber(list, number))
        cout << "Элемент удалён. Список: ";
    else
        cout << "Элемента с таким номером нет. Список: ";
    printList(list);

    saveToFile(list, "list.txt");
    cout << "Список сохранён в файл list.txt" << endl;

    destroyList(list);
    cout << "Список уничтожен. Проверка: ";
    printList(list);

    loadFromFile(list, "list.txt");
    cout << "Список восстановлен из файла list.txt: ";
    printList(list);

    destroyList(list);
    return 0;
}
