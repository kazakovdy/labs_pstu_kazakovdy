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
    printStack(s);

    addToBegin(s, 10);  printStack(s);
    addToBegin(s, 20);  printStack(s);
    addToBegin(s, 30);  printStack(s);            // 30 20 10

    removeByNumber(s, 2);  printStack(s);         // 30 10

    saveToFile(s, "stack.txt");
    destroyStack(s);
    printStack(s);                                // Стек пустой

    loadFromFile(s, "stack.txt");
    printStack(s);                                // 30 10

    destroyStack(s);
    return 0;
}
