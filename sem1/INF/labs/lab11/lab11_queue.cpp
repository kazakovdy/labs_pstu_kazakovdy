// Вариант 6, решение на ОЧЕРЕДИ (ключевое поле int).
//
// Очередь работает по принципу FIFO: добавление в конец (enqueue),
// извлечение из начала (dequeue). В очереди доступен только первый элемент,
// поэтому все операции с номером и с «заданным элементом» выполняются через
// вспомогательную очередь: элементы извлекаются, выполняется действие,
// затем элементы возвращаются в исходном порядке.
//
// Реализованы все операции задания:
//   1. создание очереди;
//   2. добавление элемента в начало, в конец и по заданному номеру;
//   3. добавление перед заданным элементом и после него;
//   4. удаление и добавление k элементов, начиная с заданного номера;
//   5. печать очереди (все варианты выводятся в консоль);
//   6. сортировка методом вставки по возрастанию и по убыванию;
//   7. уничтожение очереди, запись в файл и восстановление из файла.
//
// Вариант: удалить элемент с заданным номером, добавить элемент в начало.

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

// 2а. Добавление элемента в конец очереди (стандартная операция enqueue)
void addToEnd(Queue& q, int key) {
    Node* node = new Node{ key, nullptr };
    if (q.rear)
        q.rear->next = node;
    else
        q.front = node;
    q.rear = node;
    q.size++;
}

// 2б. Добавление элемента в начало очереди (pushFront)
void addToBegin(Queue& q, int key) {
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

// 2в. Добавление элемента по заданному номеру (новый элемент встанет на место index)
bool addAtIndex(Queue& q, int index, int key) {
    if (index < 1 || index > q.size + 1)
        return false;

    Queue tmp = createQueue();
    int k;
    // переливаем элементы 1..index-1
    for (int i = 1; i < index && dequeue(q, k); i++)
        addToEnd(tmp, k);
    addToEnd(tmp, key);              // новый элемент оказывается на месте index
    // дописываем оставшиеся элементы очереди
    while (dequeue(q, k))
        addToEnd(tmp, k);
    // возвращаем всё обратно
    while (dequeue(tmp, k))
        addToEnd(q, k);
    return true;
}

// Вспомогательная: номер первого элемента со значением value (0 — не найден).
// Очередь переливается целиком, поэтому порядок элементов не меняется.
int indexOfValue(Queue& q, int value) {
    Queue tmp = createQueue();
    int key = 0;
    int pos = 0;
    int foundPos = 0;
    while (dequeue(q, key)) {
        addToEnd(tmp, key);
        pos++;
        if (foundPos == 0 && key == value)
            foundPos = pos;
    }
    while (dequeue(tmp, key))
        addToEnd(q, key);
    return foundPos;
}

// 3а. Добавление элемента перед первым элементом со значением value
bool addBeforeValue(Queue& q, int value, int key) {
    int pos = indexOfValue(q, value);
    if (pos == 0)
        return false;
    return addAtIndex(q, pos, key);
}

// 3б. Добавление элемента после первого элемента со значением value
bool addAfterValue(Queue& q, int value, int key) {
    int pos = indexOfValue(q, value);
    if (pos == 0)
        return false;
    return addAtIndex(q, pos + 1, key);
}

// 4а. Удаление элемента с заданным номером (нумерация с 1)
bool removeByNumber(Queue& q, int number) {
    if (number < 1 || number > q.size)
        return false;

    Queue tmp = createQueue();
    int i = 1;
    int key;
    bool found = false;

    while (dequeue(q, key)) {
        if (i == number)
            found = true;      // этот элемент не возвращаем
        else
            addToEnd(tmp, key);
        i++;
    }

    // возвращаем сохранённые элементы в исходном порядке
    while (dequeue(tmp, key))
        addToEnd(q, key);

    return found;
}

// 4б. Удаление count элементов, начиная с номера index.
// Возвращает количество реально удалённых элементов.
int removeFromIndex(Queue& q, int index, int count) {
    if (index < 1 || index > q.size || count < 1)
        return 0;
    int n = count < q.size - index + 1 ? count : q.size - index + 1;
    int removed = 0;
    while (removed < n && removeByNumber(q, index))
        removed++;
    return removed;
}

// 4в. Добавление count элементов, начиная с номера index.
// Значения новых элементов: startValue, startValue+1, ...
// Возвращает количество реально добавленных элементов.
int addFromIndex(Queue& q, int index, int count, int startValue) {
    if (index < 1 || index > q.size + 1 || count < 1)
        return 0;
    int added = 0;
    for (int i = 0; i < count; i++) {
        if (!addAtIndex(q, index + i, startValue + i))
            break;
        added++;
    }
    return added;
}

// 5. Печать очереди (от начала к концу)
void printQueue(const Queue& q) {
    if (isEmpty(q)) {
        cout << "Очередь пустая" << endl;
        return;
    }
    for (Node* cur = q.front; cur; cur = cur->next)
        cout << cur->key << " ";
    cout << "(элементов: " << q.size << ")" << endl;
}

// 6. Сортировка методом вставки: каждый элемент из очереди вставляется
// в упорядоченную вспомогательную очередь на своё место.
void sortQueue(Queue& q, bool ascending) {
    Queue sorted = createQueue();
    int key, cur;
    while (dequeue(q, key)) {
        int n = sorted.size;
        bool placed = false;
        for (int i = 0; i < n; i++) {
            dequeue(sorted, cur);
            if (!placed && (ascending ? key < cur : key > cur)) {
                addToEnd(sorted, key);
                placed = true;
            }
            addToEnd(sorted, cur);
        }
        if (!placed)
            addToEnd(sorted, key);
    }
    while (dequeue(sorted, key))
        addToEnd(q, key);
}

// 7а. Уничтожение очереди
void destroyQueue(Queue& q) {
    int key;
    while (dequeue(q, key)) {
    }
}

// 7б. Запись очереди в файл
bool saveToFile(const Queue& q, const char* fileName) {
    ofstream out(fileName);
    if (!out)
        return false;
    for (Node* cur = q.front; cur; cur = cur->next)
        out << cur->key << "\n";
    return true;
}

// 7в. Восстановление очереди из файла
bool loadFromFile(Queue& q, const char* fileName) {
    ifstream in(fileName);
    if (!in)
        return false;
    destroyQueue(q); // на случай, если очередь не пуста
    int key;
    while (in >> key)
        addToEnd(q, key);
    return true;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    const char* fileName = "queue.txt";

    cout << "===== ОЧЕРЕДЬ =====" << endl;

    // 1. Создание
    Queue q = createQueue();
    cout << "1) Пустая очередь после создания: ";
    printQueue(q);

    // 2. Добавление в конец, начало, по номеру
    for (int k : { 10, 20, 30, 40, 50 })
        addToEnd(q, k);
    cout << "2) Заполнили в конец: ";
    printQueue(q);

    addToBegin(q, 5);
    cout << "3) Добавили 5 в начало: ";
    printQueue(q);

    addToEnd(q, 60);
    cout << "4) Добавили 60 в конец: ";
    printQueue(q);

    if (addAtIndex(q, 3, 99))
        cout << "5) Добавили 99 по номеру 3: ";
    else
        cout << "5) Номер 3 недопустим, очередь: ";
    printQueue(q);

    // 3. Добавление перед/после заданного элемента
    if (addBeforeValue(q, 30, 77))
        cout << "6) Добавили 77 перед элементом 30: ";
    else
        cout << "6) Элемента 30 нет, очередь: ";
    printQueue(q);

    if (addAfterValue(q, 30, 55))
        cout << "7) Добавили 55 после элемента 30: ";
    else
        cout << "7) Элемента 30 нет, очередь: ";
    printQueue(q);

    // 6. Сортировка вставкой
    sortQueue(q, true);
    cout << "8) Сортировка вставкой по возрастанию: ";
    printQueue(q);

    sortQueue(q, false);
    cout << "9) Сортировка вставкой по убыванию: ";
    printQueue(q);

    // 4. Удаление и добавление k элементов с заданного номера
    int removed = removeFromIndex(q, 2, 3);
    cout << "10) Удалили " << removed << " элементов с номера 2: ";
    printQueue(q);

    int added = addFromIndex(q, 2, 3, 900);
    cout << "11) Добавили " << added << " элементов с номера 2 (900, 901, 902): ";
    printQueue(q);

    // Вариант 6: удаление элемента с заданным номером
    int number = 3;
    if (removeByNumber(q, number))
        cout << "12) Удалили элемент №" << number << ": ";
    else
        cout << "12) Элемента №" << number << " нет, очередь: ";
    printQueue(q);

    number = 100;
    if (!removeByNumber(q, number))
        cout << "13) Элемента №" << number << " в очереди нет" << endl;

    // 7. Файл, уничтожение, восстановление
    if (saveToFile(q, fileName))
        cout << "14) Очередь записана в файл " << fileName << endl;
    else
        cout << "14) Ошибка записи в файл" << endl;

    destroyQueue(q);
    cout << "15) После уничтожения: ";
    printQueue(q);

    if (loadFromFile(q, fileName))
        cout << "16) Очередь восстановлена из файла: ";
    else
        cout << "16) Ошибка чтения файла: ";
    printQueue(q);

    destroyQueue(q);
    cout << "17) После финального уничтожения: ";
    printQueue(q);

    return 0;
}
