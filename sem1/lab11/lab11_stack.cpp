// Вариант 6. СТЕК (ключевое поле int).
// Добавить элемент в начало (на вершину), удалить элемент с заданным номером
// (номер 1 — вершина). Доступна только вершина, поэтому для удаления по номеру
// используется вспомогательный стек.
#include <iostream>
#include <fstream>
using namespace std;

struct Node {
    int key;
    Node* next;
};

struct Stack {
    Node* top;
};

// 1. Создание (пустой стек)
Stack createStack() {
    return { nullptr };
}

// Базовые операции стека
void push(Stack& s, int key) {
    s.top = new Node{ key, s.top };
}

bool pop(Stack& s, int& key) {
    if (s.top == nullptr)
        return false;
    Node* node = s.top;
    key = node->key;
    s.top = node->next;
    delete node;
    return true;
}

// 2. Добавление в начало = на вершину
void addToBegin(Stack& s, int key) {
    push(s, key);
}

// 3. Удаление элемента с номером number (1 — вершина)
bool removeByNumber(Stack& s, int number) {
    if (number < 1)
        return false;

    Stack tmp = createStack();
    int key;
    bool found = true;
    for (int i = 1; i < number && found; i++) {   // снимаем верхние number-1 элементов
        found = pop(s, key);
        if (found)
            push(tmp, key);
    }
    if (found)
        found = pop(s, key);                      // удаляемый элемент

    while (pop(tmp, key))                         // возвращаем снятые элементы
        push(s, key);
    return found;
}

// 4. Печать (от вершины к основанию)
void printStack(const Stack& s) {
    if (s.top == nullptr) {
        cout << "Стек пустой" << endl;
        return;
    }
    for (Node* p = s.top; p; p = p->next)
        cout << p->key << " ";
    cout << endl;
}

// 5. Запись в файл (от вершины к основанию)
void saveToFile(const Stack& s, const char* fileName) {
    ofstream out(fileName);
    for (Node* p = s.top; p; p = p->next)
        out << p->key << endl;
}

// 6. Уничтожение
void destroyStack(Stack& s) {
    int key;
    while (pop(s, key)) {
    }
}

// 7. Восстановление из файла: через вспомогательный стек порядок разворачивается
// обратно, и первый элемент файла снова оказывается на вершине
void loadFromFile(Stack& s, const char* fileName) {
    ifstream in(fileName);
    Stack tmp = createStack();
    int key;
    while (in >> key)
        push(tmp, key);
    while (pop(tmp, key))
        push(s, key);
}

int main() {
    Stack s = createStack();

    cout << "=== Стек ===" << endl;
    cout << "Исходный (пустой) стек: ";
    printStack(s);

    int n;
    cout << "Сколько элементов положить на вершину стека? ";
    if (!(cin >> n) || n < 0) {
        cout << "Ошибка: количество должно быть неотрицательным числом" << endl;
        destroyStack(s);
        return 1;
    }
    for (int i = 0; i < n; i++) {
        int key;
        cout << "Введите значение элемента " << i + 1 << ": ";
        if (!(cin >> key)) {
            cout << "Ошибка ввода значения" << endl;
            destroyStack(s);
            return 1;
        }
        addToBegin(s, key);
    }
    cout << "Стек после добавления (от вершины к основанию): ";
    printStack(s);

    int number;
    cout << "Введите номер элемента для удаления (1 — вершина): ";
    if (!(cin >> number)) {
        cout << "Ошибка ввода номера" << endl;
        destroyStack(s);
        return 1;
    }
    if (removeByNumber(s, number))
        cout << "Элемент удалён. Стек: ";
    else
        cout << "Элемента с таким номером нет. Стек: ";
    printStack(s);

    saveToFile(s, "stack.txt");
    cout << "Стек сохранён в файл stack.txt" << endl;

    destroyStack(s);
    cout << "Стек уничтожен. Проверка: ";
    printStack(s);

    loadFromFile(s, "stack.txt");
    cout << "Стек восстановлен из файла stack.txt: ";
    printStack(s);

    destroyStack(s);
    return 0;
}
