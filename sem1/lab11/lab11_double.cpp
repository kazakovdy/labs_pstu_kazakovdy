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

// 8. Сортировка вставками (по возрастанию): узлы не создаются заново,
// а переставляются из исходного списка в отсортированный
void insertionSort(List& list) {
    Node* sorted = nullptr;
    int step = 0;

    while (list.head) {
        Node* node = list.head;             // берём первый из необработанных
        list.head = node->next;
        if (list.head)
            list.head->prev = nullptr;

        Node* prev = nullptr;               // ищем место вставки
        Node* cur = sorted;
        while (cur && cur->key <= node->key) {
            prev = cur;
            cur = cur->next;
        }
        node->prev = prev;                  // связываем в обе стороны
        node->next = cur;
        if (cur)
            cur->prev = node;
        if (prev)
            prev->next = node;
        else
            sorted = node;

        cout << "Шаг " << ++step << ": ";
        for (Node* p = sorted; p; p = p->next)
            cout << p->key << " ";
        cout << endl;
    }
    list.head = sorted;
}

int main() {
    List list = createList();

    int n = 0;
    cout << "Сколько элементов добавить в начало списка? ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        int key = 0;
        cout << "Введите значение элемента " << i + 1 << ": ";
        cin >> key;
        addToBegin(list, key);
    }
    cout << "После добавления: ";
    printList(list);

    int number = 0;
    cout << "Введите номер элемента для удаления (нумерация с 1): ";
    cin >> number;
    if (removeByNumber(list, number))
        cout << "После удаления: ";
    else
        cout << "Нет элемента с таким номером: ";
    printList(list);

    insertionSort(list);
    cout << "После сортировки: ";
    printList(list);

    saveToFile(list, "list.txt");

    destroyList(list);
    cout << "После уничтожения: ";
    printList(list);

    loadFromFile(list, "list.txt");
    cout << "После восстановления: ";
    printList(list);

    destroyList(list);
    return 0;
}
