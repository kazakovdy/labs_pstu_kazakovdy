#include <iostream>
#include <fstream>
using namespace std;

struct Node
{
    int key;
    Node* prev;
    Node* next;
};

// вывод списка
void print(Node* head)
{
    Node* p = head;
    while (p != NULL)
    {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

// добавить элемент в начало
void pushFront(Node*& head, int x)
{
    Node* n = new Node;
    n->key = x;
    n->prev = NULL;
    n->next = head;
    if (head != NULL)
    {
        head->prev = n;
    }
    head = n;
}

// вставить элемент после узла p
void linkAfter(Node* p, int x)
{
    Node* n = new Node;
    n->key = x;
    n->prev = p;
    n->next = p->next;
    if (p->next != NULL)
    {
        p->next->prev = n;
    }
    p->next = n;
}

// добавить элемент в конец
void pushBack(Node*& head, int x)
{
    if (head == NULL)
    {
        pushFront(head, x);
        return;
    }
    Node* p = head;
    while (p->next != NULL)
    {
        p = p->next;
    }
    linkAfter(p, x);
}

// добавить элемент по индексу
void insertAt(Node*& head, int pos, int x)
{
    if (pos == 1)
    {
        pushFront(head, x);
        return;
    }
    Node* p = head;
    for (int i = 1; i < pos - 1; i++)
    {
        if (p == NULL)
        {
            return;
        }
        p = p->next;
    }
    if (p == NULL)
    {
        return;
    }
    linkAfter(p, x);
}

// добавить перед заданным элементом
void insertBefore(Node*& head, int val, int x)
{
    Node* p = head;
    while (p != NULL)
    {
        if (p->key == val)
        {
            if (p == head)
            {
                pushFront(head, x);
            }
            else
            {
                linkAfter(p->prev, x);
            }
            return;
        }
        p = p->next;
    }
}

// добавить после заданного элемента
void insertAfter(Node*& head, int val, int x)
{
    Node* p = head;
    while (p != NULL)
    {
        if (p->key == val)
        {
            linkAfter(p, x);
            return;
        }
        p = p->next;
    }
}

// удалить элемент с заданным номером
void deleteAt(Node*& head, int pos)
{
    Node* p = head;
    for (int i = 1; i < pos; i++)
    {
        if (p == NULL)
        {
            return;
        }
        p = p->next;
    }
    if (p == NULL)
    {
        return;
    }
    if (p->prev != NULL)
    {
        p->prev->next = p->next;
    }
    else
    {
        head = p->next;
    }
    if (p->next != NULL)
    {
        p->next->prev = p->prev;
    }
    delete p;
}

// удалить k элементов начиная с индекса
void deleteK(Node*& head, int pos, int k)
{
    for (int i = 0; i < k; i++)
    {
        deleteAt(head, pos);
    }
}

// добавить k элементов начиная с индекса
void insertK(Node*& head, int pos, int k)
{
    for (int i = 0; i < k; i++)
    {
        int x;
        cin >> x;
        insertAt(head, pos + i, x);
    }
}

// сортировка вставками
void insertionSort(Node*& head)
{
    int n = 0;
    for (Node* p = head; p != NULL; p = p->next)
    {
        n++;
    }
    Node* cur = head; // узел с номером i
    for (int i = 1; i < n; i++)
    {
        cur = cur->next;
        Node* p = cur;
        int j = i;
        bool swapped = true;
        while (j > 0 && swapped)
        {
            if (p->key < p->prev->key)
            {
                int temp = p->key;
                p->key = p->prev->key;
                p->prev->key = temp;
                p = p->prev;
                j--;
            }
            else
            {
                swapped = false;
            }
        }
        cout << "Шаг " << i << ": ";
        print(head);
    }
}

// запись в файл
void saveToFile(Node* head, const char* fileName)
{
    ofstream out(fileName);
    Node* p = head;
    while (p != NULL)
    {
        out << p->key << endl;
        p = p->next;
    }
    out.close();
}

// уничтожение с освобождением памяти
void destroy(Node*& head)
{
    while (head != NULL)
    {
        deleteAt(head, 1);
    }
}

// восстановление из файла
void loadFromFile(Node*& head, const char* fileName)
{
    ifstream in(fileName);
    if (in.is_open() == false)
    {
        cout << "Файл не найден" << endl;
        return;
    }
    destroy(head);
    int x;
    while (in >> x)
    {
        pushBack(head, x);
    }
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
            saveToFile(s, "list2.txt");
            cout << "Записано в файл" << endl;
        }
        else if (cmd == 11)
        {
            destroy(s);
            cout << "Уничтожено" << endl;
        }
        else if (cmd == 12)
        {
            loadFromFile(s, "list2.txt");
        }

        print(s);
    }
    destroy(s);
    return 0;
}
