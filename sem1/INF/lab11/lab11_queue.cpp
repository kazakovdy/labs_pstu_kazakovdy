// Вариант 6. ОЧЕРЕДЬ (ключевое поле int).
// Добавить элемент в начало (нестандартная операция для очереди),
// удалить элемент с заданным номером (номер 1 — начало очереди).
// Для удаления по номеру очередь прокручивается один раз целиком.
#include <iostream>
#include <fstream>
using namespace std;

struct Node {
    int key;
    Node* next;
};

struct Queue {
    Node* front;
    Node* rear;
    int size;
};

// 1. Создание (пустая очередь)
Queue createQueue() {
    return { nullptr, nullptr, 0 };
}

// Базовые операции очереди
void enqueue(Queue& q, int key) {               // в конец
    Node* node = new Node{ key, nullptr };
    if (q.rear)
        q.rear->next = node;
    else
        q.front = node;
    q.rear = node;
    q.size++;
}

bool dequeue(Queue& q, int& key) {              // из начала
    if (q.front == nullptr)
        return false;
    Node* node = q.front;
    key = node->key;
    q.front = node->next;
    if (q.front == nullptr)
        q.rear = nullptr;
    delete node;
    q.size--;
    return true;
}

// 2. Добавление в начало
void addToBegin(Queue& q, int key) {
    q.front = new Node{ key, q.front };
    if (q.rear == nullptr)
        q.rear = q.front;
    q.size++;
}

// 3. Удаление элемента с номером number (1 — начало очереди):
// каждый элемент извлекается и ставится обратно в конец, кроме удаляемого
bool removeByNumber(Queue& q, int number) {
    if (number < 1 || number > q.size)
        return false;

    int n = q.size, key;
    for (int i = 1; i <= n; i++) {
        dequeue(q, key);
        if (i != number)
            enqueue(q, key);
    }
    return true;
}

// 4. Печать
void printQueue(const Queue& q) {
    if (q.front == nullptr) {
        cout << "Очередь пустая" << endl;
        return;
    }
    for (Node* p = q.front; p; p = p->next)
        cout << p->key << " ";
    cout << endl;
}

// 5. Запись в файл
void saveToFile(const Queue& q, const char* fileName) {
    ofstream out(fileName);
    for (Node* p = q.front; p; p = p->next)
        out << p->key << endl;
}

// 6. Уничтожение
void destroyQueue(Queue& q) {
    int key;
    while (dequeue(q, key)) {
    }
}

// 7. Восстановление из файла
void loadFromFile(Queue& q, const char* fileName) {
    ifstream in(fileName);
    int key;
    while (in >> key)
        enqueue(q, key);
}

int main() {
    Queue q = createQueue();
    printQueue(q);

    addToBegin(q, 10);  printQueue(q);
    addToBegin(q, 20);  printQueue(q);
    addToBegin(q, 30);  printQueue(q);            // 30 20 10

    removeByNumber(q, 2);  printQueue(q);         // 30 10

    saveToFile(q, "queue.txt");
    destroyQueue(q);
    printQueue(q);                                // Очередь пустая

    loadFromFile(q, "queue.txt");
    printQueue(q);                                // 30 10

    destroyQueue(q);
    return 0;
}
