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
    for (int i = 1; i < number && pop(s, key); i++)   // снимаем верхние элементы
        push(tmp, key);

    bool found = pop(s, key);                         // удаляемый элемент
    while (pop(tmp, key))                             // возвращаем снятые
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

// 8. Сортировка вставками (по возрастанию от вершины), только операции стека.
// В отсортированном стеке на вершине минимальный элемент.
void insertionSort(Stack& s) {
    Stack sorted = createStack();
    Stack tmp = createStack();
    int x, y, step = 0;

    while (pop(s, x)) {
        // снимаем элементы меньше x во вспомогательный стек
        while (sorted.top && sorted.top->key < x) {
            pop(sorted, y);
            push(tmp, y);
        }
        push(sorted, x);                    // вставляем x на своё место
        while (pop(tmp, y))                 // возвращаем снятые
            push(sorted, y);

        cout << "Шаг " << ++step << ": ";
        for (Node* p = sorted.top; p; p = p->next)
            cout << p->key << " ";
        cout << endl;
    }
    s = sorted;
}

int main() {
    Stack s = createStack();

    int n = 0;
    cout << "Сколько элементов положить на вершину стека? ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        int key = 0;
        cout << "Введите значение элемента " << i + 1 << ": ";
        cin >> key;
        addToBegin(s, key);
    }
    cout << "После добавления: ";
    printStack(s);

    int number = 0;
    cout << "Введите номер элемента для удаления (1 — вершина): ";
    cin >> number;
    if (removeByNumber(s, number))
        cout << "После удаления: ";
    else
        cout << "Нет элемента с таким номером: ";
    printStack(s);

    insertionSort(s);
    cout << "После сортировки: ";
    printStack(s);

    saveToFile(s, "stack.txt");

    destroyStack(s);
    cout << "После уничтожения: ";
    printStack(s);

    loadFromFile(s, "stack.txt");
    cout << "После восстановления: ";
    printStack(s);

    destroyStack(s);
    return 0;
}
