// Вариант 6: решение на ОЧЕРЕДИ (ключевое поле int).
// Очередь работает по принципу FIFO: добавление в конец (enqueue),
// извлечение из начала (dequeue).
// Добавить элемент в начало  -> pushFront (меняем указатель front).
// Удалить элемент с номером N -> в очереди доступен только первый элемент,
// поэтому элементы по очереди извлекаются во вспомогательную очередь,
// а элемент с нужным номером пропускается.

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

struct Queue {
    Node* front;   // начало очереди
    Node* rear;    // конец очереди
    int size;      // количество элементов
};

// 1. Создание пустой очереди
Queue createQueue() {
    Queue q;
    q.front = nullptr;
    q.rear = nullptr;
    q.size = 0;
    return q;
}

bool isEmpty(const Queue& q) {
    return q.front == nullptr;
}

// Добавление элемента в конец очереди (стандартная операция enqueue)
void enqueue(Queue& q, int key) {
    Node* node = new Node{ key, nullptr };
    if (q.rear)
        q.rear->next = node;
    else
        q.front = node;
    q.rear = node;
    q.size++;
}

// 2. Добавление элемента в начало очереди
void pushFront(Queue& q, int key) {
    Node* node = new Node{ key, q.front };
    q.front = node;
    if (!q.rear)
        q.rear = node;     // очередь была пустой
    q.size++;
}

// Извлечение элемента из начала очереди (стандартная операция dequeue)
bool dequeue(Queue& q, int& key) {
    if (isEmpty(q))
        return false;
    Node* node = q.front;
    key = node->key;
    q.front = node->next;
    if (!q.front)
        q.rear = nullptr;
    delete node;
    q.size--;
    return true;
}

// 3. Удаление элемента с заданным номером (нумерация с 1)
bool removeByNumber(Queue& q, int number) {
    if (number < 1)
        return false;

    Queue tmp = createQueue();
    int i = 1;
    int key;
    bool found = false;

    while (dequeue(q, key)) {
        if (i == number)
            found = true;      // этот элемент не возвращаем
        else
            enqueue(tmp, key);
        i++;
    }

    // возвращаем сохранённые элементы в исходном порядке
    while (dequeue(tmp, key))
        enqueue(q, key);

    return found;
}

// 4. Печать очереди (от начала к концу)
void printQueue(const Queue& q) {
    if (isEmpty(q)) {
        cout << "Очередь пустая" << endl;
        return;
    }
    for (Node* cur = q.front; cur; cur = cur->next)
        cout << cur->key << " ";
    cout << endl;
}

// 5. Запись очереди в файл
bool saveToFile(const Queue& q, const char* fileName) {
    ofstream out(fileName);
    if (!out)
        return false;
    for (Node* cur = q.front; cur; cur = cur->next)
        out << cur->key << "\n";
    return true;
}

// 6. Уничтожение очереди
void destroyQueue(Queue& q) {
    int key;
    while (dequeue(q, key)) {}
}

// 7. Восстановление очереди из файла
bool loadFromFile(Queue& q, const char* fileName) {
    ifstream in(fileName);
    if (!in)
        return false;
    destroyQueue(q); // на случай, если очередь не пуста
    int key;
    while (in >> key)
        enqueue(q, key);
    return true;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    const char* fileName = "queue.txt";

    Queue q = createQueue();
    cout << "Пустая очередь после создания: ";
    printQueue(q);

    for (int k : { 10, 20, 30, 40, 50 })
        enqueue(q, k);
    cout << "Исходная очередь: ";
    printQueue(q);

    int number = 3;
    if (removeByNumber(q, number))
        cout << "После удаления элемента №" << number << ": ";
    else
        cout << "Элемента №" << number << " нет. Очередь: ";
    printQueue(q);

    pushFront(q, 5);
    cout << "После добавления 5 в начало: ";
    printQueue(q);

    // повторная проверка граничного случая (несуществующий номер)
    number = 100;
    if (!removeByNumber(q, number))
        cout << "Элемента №" << number << " в очереди нет" << endl;

    if (saveToFile(q, fileName))
        cout << "Очередь записана в файл " << fileName << endl;
    else
        cout << "Ошибка записи в файл" << endl;

    destroyQueue(q);
    cout << "После уничтожения: ";
    printQueue(q);

    if (loadFromFile(q, fileName)) {
        cout << "Очередь восстановлена из файла: ";
        printQueue(q);
    } else {
        cout << "Ошибка чтения файла" << endl;
    }

    destroyQueue(q);
    cout << "После финального уничтожения: ";
    printQueue(q);

    return 0;
}
