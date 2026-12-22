#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* top = nullptr;  // вершина стека

int size() {
    int n = 0;
    for (Node* p = top; p; p = p->next) n++;
    return n;
}

Node* getNode(int index) {
    Node* p = top;
    for (int i = 0; i < index; i++) p = p->next;
    return p;
}

int find(int value) {
    int i = 0;
    for (Node* p = top; p; p = p->next, i++)
        if (p->data == value) return i;
    return -1;
}

void print() {
    for (Node* p = top; p; p = p->next) cout << p->data << " ";
    cout << endl;
}

// 3. Добавить по индексу
void addAt(int index, int x) {
    if (index < 0 || index > size()) {
        cout << "Неверный индекс" << endl;
        return;
    }
    if (index == 0) {
        top = new Node{x, top};
    } else {
        Node* p = getNode(index - 1);
        p->next = new Node{x, p->next};
    }
}

// 1. Добавить в начало
void addBegin(int x) {
    addAt(0, x);
}

// 2. Добавить в конец
void addEnd(int x) {
    addAt(size(), x);
}

// 4. Добавить перед заданным элементом
void addBefore(int value, int x) {
    int i = find(value);
    if (i == -1) cout << "Элемент не найден" << endl;
    else addAt(i, x);
}

// 5. Добавить после заданного элемента
void addAfter(int value, int x) {
    int i = find(value);
    if (i == -1) cout << "Элемент не найден" << endl;
    else addAt(i + 1, x);
}

void removeAt(int index) {
    Node* d = getNode(index);
    if (index == 0) top = d->next;
    else getNode(index - 1)->next = d->next;
    delete d;
}

// 6. Удалить k элементов начиная с индекса
void deleteK(int index, int k) {
    if (index < 0) return;
    for (int i = 0; i < k && index < size(); i++) removeAt(index);
}

// 7. Добавить k элементов начиная с индекса
void addK(int index, int k) {
    if (index < 0 || index > size()) {
        cout << "Неверный индекс" << endl;
        return;
    }
    cout << "Элементы: ";
    for (int i = 0; i < k; i++) {
        int x;
        cin >> x;
        addAt(index + i, x);
    }
}

// 8. Сортировка вставками
void insertionSort() {
    if (!top) return;
    int step = 1;
    for (Node* i = top->next; i; i = i->next) {
        for (Node* j = top; j != i; j = j->next)
            if (j->data > i->data) swap(j->data, i->data);
        cout << "Шаг " << step++ << ": ";
        print();
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    int c, x, v, i, k;
    while (true) {
        cout << "\n1-в начало 2-в конец 3-по индексу 4-перед 5-после\n";
        cout << "6-удалить k 7-добавить k 8-сортировка 0-выход\n> ";
        if (!(cin >> c) || c == 0) break;

        if (c == 1) { cout << "x: "; cin >> x; addBegin(x); }
        if (c == 2) { cout << "x: "; cin >> x; addEnd(x); }
        if (c == 3) { cout << "индекс x: "; cin >> i >> x; addAt(i, x); }
        if (c == 4) { cout << "перед каким, x: "; cin >> v >> x; addBefore(v, x); }
        if (c == 5) { cout << "после какого, x: "; cin >> v >> x; addAfter(v, x); }
        if (c == 6) { cout << "индекс k: "; cin >> i >> k; deleteK(i, k); }
        if (c == 7) { cout << "индекс k: "; cin >> i >> k; addK(i, k); }
        if (c == 8) insertionSort();

        cout << "Стек (от вершины): ";
        print();
    }
    deleteK(0, size());
    return 0;
}
