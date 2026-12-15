// Вариант 6, решение на СТЕКЕ (ключевое поле int).
// Вершина стека = "начало списка".
// Добавить элемент в начало  -> push.
// Удалить элемент с номером N -> снимаем N-1 элементов во вспомогательный стек,
// снимаем нужный, затем возвращаем сохранённые элементы обратно.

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
};

// 1. Создание пустого стека
Stack createStack() {
    Stack s;
    s.top = nullptr;
    return s;
}

bool isEmpty(const Stack& s) {
    return s.top == nullptr;
}

// Добавление элемента на вершину (= в начало списка)
void push(Stack& s, int key) {
    s.top = new Node{ key, s.top };
}

// Снятие элемента с вершины
bool pop(Stack& s, int& key) {
    if (isEmpty(s))
        return false;
    Node* node = s.top;
    key = node->key;
    s.top = node->next;
    delete node;
    return true;
}

// Удаление элемента с заданным номером (нумерация с 1, от вершины)
bool removeByNumber(Stack& s, int number) {
    if (number < 1)
        return false;

    Stack tmp = createStack();
    int key;
    int i = 1;
    bool found = false;

    while (pop(s, key)) {
        if (i == number) {
            found = true; // этот элемент отбрасываем
            break;
        }
        push(tmp, key);
        i++;
    }
    // возвращаем сохранённые элементы в исходном порядке
    while (pop(tmp, key))
        push(s, key);

    return found;
}

// 4. Печать стека (от вершины к основанию)
void printStack(const Stack& s) {
    if (isEmpty(s)) {
        cout << "Список пустой" << endl;
        return;
    }
    for (Node* cur = s.top; cur; cur = cur->next)
        cout << cur->key << " ";
    cout << endl;
}

// 5. Запись в файл (от вершины к основанию)
bool saveToFile(const Stack& s, const char* fileName) {
    ofstream out(fileName);
    if (!out)
        return false;
    for (Node* cur = s.top; cur; cur = cur->next)
        out << cur->key << "\n";
    return true;
}

// 6. Уничтожение стека
void destroyStack(Stack& s) {
    int key;
    while (pop(s, key)) {}
}

// 7. Восстановление из файла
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

    Stack s = createStack();
    cout << "Пустой стек после создания: ";
    printStack(s);

    // первичное заполнение (последним кладём 10, он окажется на вершине)
    for (int k : { 50, 40, 30, 20, 10 })
        push(s, k);
    cout << "Исходный список: ";
    printStack(s);

    push(s, 5);
    cout << "После добавления 5 в начало: ";
    printStack(s);

    push(s, 1);
    cout << "После добавления 1 в начало: ";
    printStack(s);

    int number = 3;
    if (removeByNumber(s, number))
        cout << "После удаления элемента №" << number << ": ";
    else
        cout << "Элемента №" << number << " нет. Список: ";
    printStack(s);

    number = 100;
    if (!removeByNumber(s, number))
        cout << "Элемента №" << number << " в списке нет" << endl;

    if (saveToFile(s, fileName))
        cout << "Список записан в файл " << fileName << endl;
    else
        cout << "Ошибка записи в файл" << endl;

    destroyStack(s);
    cout << "После уничтожения: ";
    printStack(s);

    if (loadFromFile(s, fileName)) {
        cout << "Список восстановлен из файла: ";
        printStack(s);
    } else {
        cout << "Ошибка чтения файла" << endl;
    }

    destroyStack(s);
    cout << "После финального уничтожения: ";
    printStack(s);

    return 0;
}