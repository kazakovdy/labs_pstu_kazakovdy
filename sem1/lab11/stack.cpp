#include <iostream>
#include <fstream>
using namespace std;

struct Node
{
    int key;
    Node* next;
};

// вывод элементов
void print(Node* first)
{
    Node* p = first;
    while (p != NULL)
    {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

// положить элемент на вершину стека
void push(Node*& s, int x)
{
    Node* n = new Node;
    n->key = x;
    n->next = s;
    s = n;
}

// взять элемент с вершины стека
int pop(Node*& s)
{
    Node* del = s;
    int x = del->key;
    s = s->next;
    delete del;
    return x;
}

// переложить все элементы из одного стека в другой
void moveAll(Node*& from, Node*& to)
{
    while (from != NULL)
    {
        int x = pop(from);
        push(to, x);
    }
}

// добавить элемент в начало (на вершину)
void pushFront(Node*& s, int x)
{
    push(s, x);
}

// добавить элемент в конец (на дно)
void pushBack(Node*& s, int x)
{
    Node* t = NULL;
    moveAll(s, t);
    push(s, x);
    moveAll(t, s);
}

// добавить элемент по индексу
void insertAt(Node*& s, int pos, int x)
{
    Node* t = NULL;
    for (int i = 1; i < pos; i++)
    {
        if (s == NULL)
        {
            moveAll(t, s);
            return;
        }
        int v = pop(s);
        push(t, v);
    }
    push(s, x);
    moveAll(t, s);
}

// добавить перед заданным элементом
void insertBefore(Node*& s, int val, int x)
{
    Node* t = NULL;
    while (s != NULL)
    {
        if (s->key == val)
        {
            push(s, x);
            break;
        }
        int v = pop(s);
        push(t, v);
    }
    moveAll(t, s);
}

// добавить после заданного элемента
void insertAfter(Node*& s, int val, int x)
{
    Node* t = NULL;
    while (s != NULL)
    {
        int v = pop(s);
        push(t, v);
        if (v == val)
        {
            push(s, x);
            break;
        }
    }
    moveAll(t, s);
}

// удалить элемент с заданным номером
void deleteAt(Node*& s, int pos)
{
    Node* t = NULL;
    for (int i = 1; i < pos; i++)
    {
        if (s == NULL)
        {
            break;
        }
        int v = pop(s);
        push(t, v);
    }
    if (s != NULL)
    {
        pop(s);
    }
    moveAll(t, s);
}

// удалить k элементов начиная с индекса
void deleteK(Node*& s, int pos, int k)
{
    for (int i = 0; i < k; i++)
    {
        deleteAt(s, pos);
    }
}

// добавить k элементов начиная с индекса
void insertK(Node*& s, int pos, int k)
{
    for (int i = 0; i < k; i++)
    {
        int x;
        cin >> x;
        insertAt(s, pos + i, x);
    }
}

// сортировка вставками
void insertionSort(Node*& s)
{
    int n = 0;
    for (Node* p = s; p != NULL; p = p->next)
    {
        n++;
    }
    for (int i = 1; i < n; i++)
    {
        int j = i;
        bool swapped = true;
        while (j > 0 && swapped)
        {
            Node* t = NULL;
            // убираем элементы, лежащие выше пары
            for (int m = 0; m < j - 1; m++)
            {
                push(t, pop(s));
            }
            int a = pop(s); // элемент j - 1
            int b = pop(s); // элемент j
            if (b < a)
            {
                push(s, a);
                push(s, b);
                j--;
            }
            else
            {
                push(s, b);
                push(s, a);
                swapped = false;
            }
            moveAll(t, s);
        }
        cout << "Шаг " << i << ": ";
        print(s);
    }
}

// запись в файл
void saveToFile(Node* s, const char* fileName)
{
    ofstream out(fileName);
    Node* p = s;
    while (p != NULL)
    {
        out << p->key << endl;
        p = p->next;
    }
    out.close();
}

// уничтожение с освобождением памяти
void destroy(Node*& s)
{
    while (s != NULL)
    {
        pop(s);
    }
}

// восстановление из файла
void loadFromFile(Node*& s, const char* fileName)
{
    ifstream in(fileName);
    if (in.is_open() == false)
    {
        cout << "Файл не найден" << endl;
        return;
    }
    destroy(s);
    Node* t = NULL;
    int x;
    while (in >> x)
    {
        push(t, x);
    }
    moveAll(t, s);
    in.close();
    cout << "Чтение файла выполнено" << endl;
}

int main()
{
    Node* s = NULL;

    int n;
    int x;
    int pos;
    int k;
    int val;
    int cmd;

    cout << "Количество элементов: ";
    cin >> n;
    cout << "Элементы: ";
    for (int i = 0; i < n; i++)
    {
        cin >> x;
        pushBack(s, x);
    }
    print(s);

    while (true)
    {
        cout << endl;
        cout << "1 - добавить в начало" << endl;
        cout << "2 - добавить в конец" << endl;
        cout << "3 - добавить по индексу" << endl;
        cout << "4 - добавить перед элементом" << endl;
        cout << "5 - добавить после элемента" << endl;
        cout << "6 - удалить k элементов с индекса" << endl;
        cout << "7 - добавить k элементов с индекса" << endl;
        cout << "8 - сортировка вставками" << endl;
        cout << "9 - удалить элемент по номеру" << endl;
        cout << "10 - записать в файл" << endl;
        cout << "11 - уничтожить" << endl;
        cout << "12 - восстановить из файла" << endl;
        cout << "0 - выход" << endl;
        cin >> cmd;

        if (cmd == 0)
        {
            break;
        }

        if (cmd == 1)
        {
            cout << "x: ";
            cin >> x;
            pushFront(s, x);
        }
        else if (cmd == 2)
        {
            cout << "x: ";
            cin >> x;
            pushBack(s, x);
        }
        else if (cmd == 3)
        {
            cout << "индекс и x: ";
            cin >> pos >> x;
            insertAt(s, pos, x);
        }
        else if (cmd == 4)
        {
            cout << "перед каким и x: ";
            cin >> val >> x;
            insertBefore(s, val, x);
        }
        else if (cmd == 5)
        {
            cout << "после какого и x: ";
            cin >> val >> x;
            insertAfter(s, val, x);
        }
        else if (cmd == 6)
        {
            cout << "индекс и k: ";
            cin >> pos >> k;
            deleteK(s, pos, k);
        }
        else if (cmd == 7)
        {
            cout << "индекс, k и элементы: ";
            cin >> pos >> k;
            insertK(s, pos, k);
        }
        else if (cmd == 8)
        {
            insertionSort(s);
        }
        else if (cmd == 9)
        {
            cout << "номер: ";
            cin >> pos;
            deleteAt(s, pos);
        }
        else if (cmd == 10)
        {
            saveToFile(s, "stack.txt");
            cout << "Записано в файл" << endl;
        }
        else if (cmd == 11)
        {
            destroy(s);
            cout << "Уничтожено" << endl;
        }
        else if (cmd == 12)
        {
            loadFromFile(s, "stack.txt");
        }

        print(s);
    }
    destroy(s);
    return 0;
}
