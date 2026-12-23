#include <iostream>
#include <fstream>
using namespace std;

struct Node
{
    int key;
    Node* next;
};

struct Queue
{
    Node* head;
    Node* tail;
};

// вывод очереди
void print(Queue q)
{
    Node* p = q.head;
    while (p != NULL)
    {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

// добавить элемент в очередь
void push(Queue& q, int x)
{
    Node* n = new Node;
    n->key = x;
    n->next = NULL;
    if (q.head == NULL)
    {
        q.head = n;
        q.tail = n;
    }
    else
    {
        q.tail->next = n;
        q.tail = n;
    }
}

// взять элемент из очереди
int pop(Queue& q)
{
    Node* del = q.head;
    int x = del->key;
    q.head = del->next;
    delete del;
    return x;
}

// добавить элемент в начало
void pushFront(Queue& q, int x)
{
    Queue t;
    t.head = NULL;
    t.tail = NULL;
    push(t, x);
    while (q.head != NULL)
    {
        int v = pop(q);
        push(t, v);
    }
    q = t;
}

// добавить элемент в конец
void pushBack(Queue& q, int x)
{
    push(q, x);
}

// добавить элемент по индексу
void insertAt(Queue& q, int pos, int x)
{
    Queue t;
    t.head = NULL;
    t.tail = NULL;
    int i = 1;
    while (q.head != NULL)
    {
        if (i == pos)
        {
            push(t, x);
        }
        int v = pop(q);
        push(t, v);
        i++;
    }
    if (i == pos)
    {
        push(t, x);
    }
    q = t;
}

// добавить перед заданным элементом
void insertBefore(Queue& q, int val, int x)
{
    Queue t;
    t.head = NULL;
    t.tail = NULL;
    int found = 0;
    while (q.head != NULL)
    {
        int v = pop(q);
        if (v == val)
        {
            if (found == 0)
            {
                push(t, x);
                found = 1;
            }
        }
        push(t, v);
    }
    q = t;
}

// добавить после заданного элемента
void insertAfter(Queue& q, int val, int x)
{
    Queue t;
    t.head = NULL;
    t.tail = NULL;
    int found = 0;
    while (q.head != NULL)
    {
        int v = pop(q);
        push(t, v);
        if (v == val)
        {
            if (found == 0)
            {
                push(t, x);
                found = 1;
            }
        }
    }
    q = t;
}

// удалить элемент с заданным номером
void deleteAt(Queue& q, int pos)
{
    Queue t;
    t.head = NULL;
    t.tail = NULL;
    int i = 1;
    while (q.head != NULL)
    {
        int v = pop(q);
        if (i != pos)
        {
            push(t, v);
        }
        i++;
    }
    q = t;
}

// удалить k элементов начиная с индекса
void deleteK(Queue& q, int pos, int k)
{
    for (int i = 0; i < k; i++)
    {
        deleteAt(q, pos);
    }
}

// добавить k элементов начиная с индекса
void insertK(Queue& q, int pos, int k)
{
    for (int i = 0; i < k; i++)
    {
        int x;
        cin >> x;
        insertAt(q, pos + i, x);
    }
}

// сортировка вставками
void insertionSort(Queue& q)
{
    int n = 0;
    for (Node* p = q.head; p != NULL; p = p->next)
    {
        n++;
    }
    for (int i = 1; i < n; i++)
    {
        int j = i;
        bool swapped = true;
        while (j > 0 && swapped)
        {
            // прокручиваем элементы перед парой в конец
            for (int m = 0; m < j - 1; m++)
            {
                push(q, pop(q));
            }
            int a = pop(q); // элемент j - 1
            int b = pop(q); // элемент j
            if (b < a)
            {
                push(q, b);
                push(q, a);
            }
            else
            {
                push(q, a);
                push(q, b);
                swapped = false;
            }
            // прокручиваем остальные, чтобы порядок восстановился
            int rest = n - j - 1;
            for (int m = 0; m < rest; m++)
            {
                push(q, pop(q));
            }
            if (swapped)
            {
                j--;
            }
        }
        cout << "Шаг " << i << ": ";
        print(q);
    }
}

// запись в файл
void saveToFile(Queue q, const char* fileName)
{
    ofstream out(fileName);
    Node* p = q.head;
    while (p != NULL)
    {
        out << p->key << endl;
        p = p->next;
    }
    out.close();
}

// уничтожение с освобождением памяти
void destroy(Queue& q)
{
    while (q.head != NULL)
    {
        pop(q);
    }
}

// восстановление из файла
void loadFromFile(Queue& q, const char* fileName)
{
    ifstream in(fileName);
    if (in.is_open() == false)
    {
        cout << "Файл не найден" << endl;
        return;
    }
    destroy(q);
    int x;
    while (in >> x)
    {
        push(q, x);
    }
    in.close();
    cout << "Чтение файла выполнено" << endl;
}

int main()
{
    Queue s;
    s.head = NULL;
    s.tail = NULL;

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
            saveToFile(s, "queue.txt");
            cout << "Записано в файл" << endl;
        }
        else if (cmd == 11)
        {
            destroy(s);
            cout << "Уничтожено" << endl;
        }
        else if (cmd == 12)
        {
            loadFromFile(s, "queue.txt");
        }

        print(s);
    }
    destroy(s);
    return 0;
}
