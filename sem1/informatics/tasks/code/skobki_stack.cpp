#include <iostream>
#include <clocale>
using namespace std;

// Элемент стека
struct Element {
    char data;
    Element* next;
};

// Объект стека (хранит указатель на вершину)
struct Node {
    Element* head;
};

// Добавить символ на вершину стека
void Push(char data, Node* s) {
    Element* e = new Element;
    e->data = data;
    e->next = s->head;
    s->head = e;
}

// Удалить элемент с вершины стека
void Pop(Node* s) {
    if (s->head != NULL) {
        Element* tmp = s->head;
        s->head = s->head->next;
        delete tmp;
    }
}

// Очистить стек целиком
void ClearStack(Node* s) {
    while (s->head != NULL) {
        Pop(s);
    }
}

int main() {
    setlocale(LC_ALL, "RUS");

    Node* MyNode = new Node;   // создаётся объект стека
    MyNode->head = NULL;       // стек пока пустой

    char data;
    int n;
    bool f = false;            // были ли открывающие скобки

    cout << "Сколько символов хотели бы ввести: ";
    cin >> n;
    cout << "Вводите символы: ";

    for (int i = 1; i <= n; i++) {
        cin >> data;

        // Открывающая скобка -> в стек
        if (data == '(' || data == '{' || data == '[') {
            Push(data, MyNode);
            f = true;
        }

        // Закрывающая скобка: сверяем с вершиной стека
        if (MyNode->head != NULL) {
            if ((data == '}' && MyNode->head->data == '{') ||
                (data == ')' && MyNode->head->data == '(') ||
                (data == ']' && MyNode->head->data == '[')) {
                Pop(MyNode);
            }
        }
    }

    // Стек пуст и скобки были -> верно
    if (MyNode->head == NULL && f == true)
        cout << "\nВсе скобки расположены верно\n";
    else
        cout << "\nОшибка\n";

    ClearStack(MyNode);   // освобождаем элементы стека
    delete MyNode;        // освобождаем сам объект стека
    return 0;
}