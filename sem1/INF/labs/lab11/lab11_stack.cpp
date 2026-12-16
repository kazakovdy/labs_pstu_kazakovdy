// Вариант 6, решение на СТЕКЕ (ключевое поле int).
//
// В стеке доступен только его верхний элемент, поэтому все операции с
// индексом и с «заданным элементом» выполняются через вспомогательный стек:
// нужные элементы снимаются, выполняется действие, затем элементы
// возвращаются на место.
//
// Реализованы все операции задания:
//   1. создание стека;
//   2. добавление элемента в начало (= на вершину), в конец (= на дно)
//      и по заданному номеру;
//   3. добавление перед заданным элементом и после него;
//   4. удаление и добавление k элементов, начиная с заданного номера;
//   5. печать стека (все варианты выводятся в консоль);
//   6. сортировка методом вставки по возрастанию и по убыванию;
//   7. уничтожение стека, запись в файл и восстановление из файла.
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

struct Stack {
    Node* top;
    int size;
};

// 1. Создание пустого стека
Stack createStack() {
    Stack s;
    s.top = nullptr;
    s.size = 0;
    return s;
}

bool isEmpty(const Stack& s) {
    return s.top == nullptr;
}

// Добавление элемента на вершину (= в начало списка)
void push(Stack& s, int key) {
    s.top = new Node{ key, s.top };
    s.size++;
}

// Снятие элемента с вершины
bool pop(Stack& s, int& key) {
    if (isEmpty(s))
        return false;
    Node* node = s.top;
    key = node->key;
    s.top = node->next;
    delete node;
    s.size--;
    return true;
}

// Вспомогательная: снять count элементов с вершины s и сложить в tmp
void takeTop(Stack& s, Stack& tmp, int count) {
    int key;
    for (int i = 0; i < count && pop(s, key); i++)
        push(tmp, key);
}

// Вспомогательная: вернуть элементы из tmp обратно в s (порядок восстановится)
void returnTop(Stack& s, Stack& tmp) {
    int key;
    while (pop(tmp, key))
        push(s, key);
}

// 2а. Добавление элемента в начало (на вершину)
void addToBegin(Stack& s, int key) {
    push(s, key);
}

// 2б. Добавление элемента в конец (на дно стека)
void addToEnd(Stack& s, int key) {
    Stack tmp = createStack();
    int k;
    while (pop(s, k))                 // снимаем весь стек
        push(tmp, k);
    push(s, key);                     // новый элемент окажется на дне
    while (pop(tmp, k))               // возвращаем остальные
        push(s, k);
}

// 2в. Добавление элемента по заданному номеру (1 — вершина)
bool addAtIndex(Stack& s, int index, int key) {
    if (index < 1 || index > s.size + 1)
        return false;
    Stack tmp = createStack();
    takeTop(s, tmp, index - 1);
    push(s, key);
    returnTop(s, tmp);
    return true;
}

// Вспомогательная: номер первого элемента со значением value (0 — не найден)
int indexOfValue(Stack& s, int value) {
    Stack tmp = createStack();
    int key = 0;
    int pos = 0;
    bool found = false;
    while (pop(s, key)) {
        push(tmp, key);
        pos++;
        if (key == value) {
            found = true;
            break;
        }
    }
    returnTop(s, tmp);
    return found ? pos : 0;
}

// 3а. Добавление элемента перед первым элементом со значением value
bool addBeforeValue(Stack& s, int value, int key) {
    int pos = indexOfValue(s, value);
    if (pos == 0)
        return false;
    return addAtIndex(s, pos, key);
}

// 3б. Добавление элемента после первого элемента со значением value
bool addAfterValue(Stack& s, int value, int key) {
    int pos = indexOfValue(s, value);
    if (pos == 0)
        return false;
    return addAtIndex(s, pos + 1, key);
}

// 4а. Удаление элемента с заданным номером (1 — вершина)
bool removeByNumber(Stack& s, int number) {
    if (number < 1 || number > s.size)
        return false;
    Stack tmp = createStack();
    takeTop(s, tmp, number - 1);
    int key;
    pop(s, key);                      // удаляемый элемент
    returnTop(s, tmp);
    return true;
}

// 4б. Удаление count элементов, начиная с номера index
int removeFromIndex(Stack& s, int index, int count) {
    if (index < 1 || index > s.size || count < 1)
        return 0;
    int n = count < s.size - index + 1 ? count : s.size - index + 1;
    Stack tmp = createStack();
    takeTop(s, tmp, index - 1);
    int key;
    int removed = 0;
    while (removed < n && pop(s, key))
        removed++;
    returnTop(s, tmp);
    return removed;
}

// 4в. Добавление count элементов, начиная с номера index
// Значения новых элементов: startValue, startValue+1, ...
int addFromIndex(Stack& s, int index, int count, int startValue) {
    if (index < 1 || index > s.size + 1 || count < 1)
        return 0;
    Stack tmp = createStack();
    takeTop(s, tmp, index - 1);
    // кладём в обратном порядке, чтобы первым на месте index оказался startValue
    for (int i = count - 1; i >= 0; i--)
        push(s, startValue + i);
    returnTop(s, tmp);
    return count;
}

// 5. Печать стека (от вершины к основанию)
void printStack(const Stack& s) {
    if (isEmpty(s)) {
        cout << "Стек пустой" << endl;
        return;
    }
    for (Node* cur = s.top; cur; cur = cur->next)
        cout << cur->key << " ";
    cout << "(элементов: " << s.size << ")" << endl;
}

// 6. Сортировка методом вставки: элементы по одному переносятся в tmp так,
// чтобы tmp оставался упорядоченным, затем возвращаются в стек.
void sortStack(Stack& s, bool ascending) {
    Stack tmp = createStack();
    int key;
    while (pop(s, key)) {
        int t;
        while (!isEmpty(tmp) && (ascending ? tmp.top->key > key : tmp.top->key < key)) {
            pop(tmp, t);
            push(s, t);
        }
        push(tmp, key);
    }
    while (pop(tmp, key))
        push(s, key);
}

// 7а. Уничтожение стека
void destroyStack(Stack& s) {
    int key;
    while (pop(s, key)) {
    }
}

// 7б. Запись стека в файл (от вершины к основанию)
bool saveToFile(const Stack& s, const char* fileName) {
    ofstream out(fileName);
    if (!out)
        return false;
    for (Node* cur = s.top; cur; cur = cur->next)
        out << cur->key << "\n";
    return true;
}

// 7в. Восстановление стека из файла
bool loadFromFile(Stack& s, const char* fileName) {
    ifstream in(fileName);
    if (!in)
        return false;
    destroyStack(s);

    // читаем во вспомогательный стек (порядок получается обратным),
    // затем переносим в основной -> первый элемент файла окажется на вершине
    Stack tmp = createStack();
    int key;
    while (in >> key)
        push(tmp, key);
    while (pop(tmp, key))
        push(s, key);
    return true;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    const char* fileName = "stack.txt";

    cout << "===== СТЕК =====" << endl;

    // 1. Создание
    Stack s = createStack();
    cout << "1) Пустой стек после создания: ";
    printStack(s);

    // 2. Добавление в конец (на дно), начало (на вершину), по номеру
    for (int k : { 50, 40, 30, 20, 10 })
        addToEnd(s, k);
    cout << "2) Заполнили (10 — на вершине): ";
    printStack(s);

    addToBegin(s, 5);
    cout << "3) Добавили 5 в начало (на вершину): ";
    printStack(s);

    addToEnd(s, 60);
    cout << "4) Добавили 60 в конец (на дно): ";
    printStack(s);

    if (addAtIndex(s, 3, 99))
        cout << "5) Добавили 99 по номеру 3: ";
    else
        cout << "5) Номер 3 недопустим, стек: ";
    printStack(s);

    // 3. Добавление перед/после заданного элемента
    if (addBeforeValue(s, 30, 77))
        cout << "6) Добавили 77 перед элементом 30: ";
    else
        cout << "6) Элемента 30 нет, стек: ";
    printStack(s);

    if (addAfterValue(s, 30, 55))
        cout << "7) Добавили 55 после элемента 30: ";
    else
        cout << "7) Элемента 30 нет, стек: ";
    printStack(s);

    // 6. Сортировка вставкой
    sortStack(s, true);
    cout << "8) Сортировка вставкой по возрастанию: ";
    printStack(s);

    sortStack(s, false);
    cout << "9) Сортировка вставкой по убыванию: ";
    printStack(s);

    // 4. Удаление и добавление k элементов с заданного номера
    int removed = removeFromIndex(s, 2, 3);
    cout << "10) Удалили " << removed << " элементов с номера 2: ";
    printStack(s);

    int added = addFromIndex(s, 2, 3, 900);
    cout << "11) Добавили " << added << " элементов с номера 2 (900, 901, 902): ";
    printStack(s);

    // Вариант 6: удаление элемента с заданным номером
    int number = 3;
    if (removeByNumber(s, number))
        cout << "12) Удалили элемент №" << number << ": ";
    else
        cout << "12) Элемента №" << number << " нет, стек: ";
    printStack(s);

    number = 100;
    if (!removeByNumber(s, number))
        cout << "13) Элемента №" << number << " в стеке нет" << endl;

    // 7. Файл, уничтожение, восстановление
    if (saveToFile(s, fileName))
        cout << "14) Стек записан в файл " << fileName << endl;
    else
        cout << "14) Ошибка записи в файл" << endl;

    destroyStack(s);
    cout << "15) После уничтожения: ";
    printStack(s);

    if (loadFromFile(s, fileName))
        cout << "16) Стек восстановлен из файла: ";
    else
        cout << "16) Ошибка чтения файла: ";
    printStack(s);

    destroyStack(s);
    cout << "17) После финального уничтожения: ";
    printStack(s);

    return 0;
}
