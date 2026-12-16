// Вариант 6, ДВУНАПРАВЛЕННЫЙ список (ключевое поле int).
//
// Реализованы все операции задания:
//   1. создание списка;
//   2. добавление элемента в начало, в конец и по заданному индексу;
//   3. добавление перед заданным элементом и после него;
//   4. удаление и добавление k элементов, начиная с заданного индекса;
//   5. печать списка (все варианты выводятся в консоль);
//   6. сортировка методом вставки по возрастанию и по убыванию;
//   7. уничтожение списка, запись в файл и восстановление из файла.
//
// Вариант: удалить элемент с заданным номером, добавить элемент в начало списка.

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
    int size;
};

// 1. Создание пустого списка
List createList() {
    List list;
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
    return list;
}

bool isEmpty(const List& list) {
    return list.head == nullptr;
}

// 2а. Добавление элемента в начало списка
void addToBegin(List& list, int key) {
    Node* node = new Node{ key, nullptr, list.head };
    if (list.head)
        list.head->prev = node;
    else
        list.tail = node;
    list.head = node;
    list.size++;
}

// 2б. Добавление элемента в конец списка
void addToEnd(List& list, int key) {
    Node* node = new Node{ key, list.tail, nullptr };
    if (list.tail)
        list.tail->next = node;
    else
        list.head = node;
    list.tail = node;
    list.size++;
}

// Вспомогательная: узел с номером index (нумерация с 1) или nullptr
Node* nodeAt(const List& list, int index) {
    if (index < 1 || index > list.size)
        return nullptr;
    Node* cur = list.head;
    for (int i = 1; i < index; i++)
        cur = cur->next;
    return cur;
}

// 2в. Добавление элемента по заданному индексу (новый элемент встанет на место index)
bool addAtIndex(List& list, int index, int key) {
    if (index < 1 || index > list.size + 1)
        return false;
    if (index == 1) {
        addToBegin(list, key);
        return true;
    }
    if (index == list.size + 1) {
        addToEnd(list, key);
        return true;
    }
    Node* next = nodeAt(list, index);
    Node* prev = next->prev;
    Node* node = new Node{ key, prev, next };
    prev->next = node;
    next->prev = node;
    list.size++;
    return true;
}

// 3а. Добавление элемента перед первым элементом со значением value
bool addBeforeValue(List& list, int value, int key) {
    Node* cur = list.head;
    while (cur && cur->key != value)
        cur = cur->next;
    if (!cur)
        return false;                      // элемента с таким значением нет
    Node* prev = cur->prev;
    Node* node = new Node{ key, prev, cur };
    cur->prev = node;
    if (prev)
        prev->next = node;
    else
        list.head = node;
    list.size++;
    return true;
}

// 3б. Добавление элемента после первого элемента со значением value
bool addAfterValue(List& list, int value, int key) {
    Node* cur = list.head;
    while (cur && cur->key != value)
        cur = cur->next;
    if (!cur)
        return false;
    Node* next = cur->next;
    Node* node = new Node{ key, cur, next };
    cur->next = node;
    if (next)
        next->prev = node;
    else
        list.tail = node;
    list.size++;
    return true;
}

// 4а. Удаление элемента с заданным номером (нумерация с 1)
bool removeByNumber(List& list, int number) {
    Node* del = nodeAt(list, number);
    if (!del)
        return false;

    if (del->prev)
        del->prev->next = del->next;
    else
        list.head = del->next;

    if (del->next)
        del->next->prev = del->prev;
    else
        list.tail = del->prev;

    delete del;
    list.size--;
    return true;
}

// 4б. Удаление count элементов, начиная с номера index.
// Возвращает количество реально удалённых элементов.
int removeFromIndex(List& list, int index, int count) {
    int removed = 0;
    while (removed < count && index >= 1 && index <= list.size) {
        if (!removeByNumber(list, index))
            break;
        removed++;
    }
    return removed;
}

// 4в. Добавление count элементов, начиная с номера index.
// Значения новых элементов: startValue, startValue+1, ...
// Возвращает количество реально добавленных элементов.
int addFromIndex(List& list, int index, int count, int startValue) {
    if (index < 1 || index > list.size + 1 || count < 1)
        return 0;
    int added = 0;
    for (int i = 0; i < count; i++) {
        if (!addAtIndex(list, index + i, startValue + i))
            break;
        added++;
    }
    return added;
}

// 5. Печать списка
void printList(const List& list) {
    if (isEmpty(list)) {
        cout << "Список пустой" << endl;
        return;
    }
    for (Node* cur = list.head; cur; cur = cur->next)
        cout << cur->key << " ";
    cout << "(элементов: " << list.size << ")" << endl;
}

// 6. Сортировка методом вставки (перестановкой указателей, с обновлением prev)
void sortList(List& list, bool ascending) {
    if (!list.head || !list.head->next)
        return;

    Node* sortedHead = nullptr;            // начало упорядоченной части
    Node* sortedTail = nullptr;            // её конец
    Node* cur = list.head;
    while (cur) {
        Node* next = cur->next;

        // ищем первый элемент упорядоченной части, который должен идти после cur
        Node* p = sortedHead;
        while (p && (ascending ? p->key <= cur->key : p->key >= cur->key))
            p = p->next;

        if (!p) {                          // вставляем в конец
            cur->prev = sortedTail;
            cur->next = nullptr;
            if (sortedTail)
                sortedTail->next = cur;
            else
                sortedHead = cur;
            sortedTail = cur;
        } else {                           // вставляем перед p
            cur->next = p;
            cur->prev = p->prev;
            if (p->prev)
                p->prev->next = cur;
            else
                sortedHead = cur;
            p->prev = cur;
        }

        cur = next;
    }

    list.head = sortedHead;
    list.tail = sortedTail;
}

// 7а. Уничтожение списка
void destroyList(List& list) {
    Node* cur = list.head;
    while (cur) {
        Node* next = cur->next;
        delete cur;
        cur = next;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

// 7б. Запись списка в файл
bool saveToFile(const List& list, const char* fileName) {
    ofstream out(fileName);
    if (!out)
        return false;
    for (Node* cur = list.head; cur; cur = cur->next)
        out << cur->key << "\n";
    return true;
}

// 7в. Восстановление списка из файла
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
    const char* fileName = "double_list.txt";

    cout << "===== ДВУНАПРАВЛЕННЫЙ СПИСОК =====" << endl;

    // 1. Создание
    List list = createList();
    cout << "1) Пустой список после создания: ";
    printList(list);

    // 2. Добавление в конец, начало, по индексу
    for (int k : { 10, 20, 30, 40, 50 })
        addToEnd(list, k);
    cout << "2) Заполнили в конец: ";
    printList(list);

    addToBegin(list, 5);
    cout << "3) Добавили 5 в начало: ";
    printList(list);

    addToEnd(list, 60);
    cout << "4) Добавили 60 в конец: ";
    printList(list);

    if (addAtIndex(list, 3, 99))
        cout << "5) Добавили 99 по индексу 3: ";
    else
        cout << "5) Индекс 3 недопустим, список: ";
    printList(list);

    // 3. Добавление перед/после заданного элемента
    if (addBeforeValue(list, 30, 77))
        cout << "6) Добавили 77 перед элементом 30: ";
    else
        cout << "6) Элемента 30 нет, список: ";
    printList(list);

    if (addAfterValue(list, 30, 55))
        cout << "7) Добавили 55 после элемента 30: ";
    else
        cout << "7) Элемента 30 нет, список: ";
    printList(list);

    // 6. Сортировка вставкой
    sortList(list, true);
    cout << "8) Сортировка вставкой по возрастанию: ";
    printList(list);

    sortList(list, false);
    cout << "9) Сортировка вставкой по убыванию: ";
    printList(list);

    // 4. Удаление и добавление k элементов с заданного индекса
    int removed = removeFromIndex(list, 2, 3);
    cout << "10) Удалили " << removed << " элементов с индекса 2: ";
    printList(list);

    int added = addFromIndex(list, 2, 3, 900);
    cout << "11) Добавили " << added << " элементов с индекса 2 (900, 901, 902): ";
    printList(list);

    // Вариант 6: удаление элемента с заданным номером
    int number = 3;
    if (removeByNumber(list, number))
        cout << "12) Удалили элемент №" << number << ": ";
    else
        cout << "12) Элемента №" << number << " нет, список: ";
    printList(list);

    number = 100;
    if (!removeByNumber(list, number))
        cout << "13) Элемента №" << number << " в списке нет" << endl;

    // 7. Файл, уничтожение, восстановление
    if (saveToFile(list, fileName))
        cout << "14) Список записан в файл " << fileName << endl;
    else
        cout << "14) Ошибка записи в файл" << endl;

    destroyList(list);
    cout << "15) После уничтожения: ";
    printList(list);

    if (loadFromFile(list, fileName))
        cout << "16) Список восстановлен из файла: ";
    else
        cout << "16) Ошибка чтения файла: ";
    printList(list);

    destroyList(list);
    cout << "17) После финального уничтожения: ";
    printList(list);

    return 0;
}
