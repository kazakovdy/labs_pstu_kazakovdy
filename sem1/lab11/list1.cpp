#include <iostream>
#include <fstream>
using namespace std;

struct Node
{
    int key;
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
    n->next = head;
    head = n;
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
    Node* n = new Node;
    n->key = x;
    n->next = NULL;
    p->next = n;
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
    Node* n = new Node;
    n->key = x;
    n->next = p->next;
    p->next = n;
}

// добавить перед заданным элементом
void insertBefore(Node*& head, int val, int x)
{
    if (head == NULL)
    {
        return;
    }
    if (head->key == val)
    {
        pushFront(head, x);
        return;
    }
    Node* p = head;
    while (p->next != NULL)
    {
        if (p->next->key == val)
        {
            Node* n = new Node;
            n->key = x;
            n->next = p->next;
            p->next = n;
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
            Node* n = new Node;
            n->key = x;
            n->next = p->next;
            p->next = n;
            return;
        }
        p = p->next;
    }
}

// удалить элемент с заданным номером
void deleteAt(Node*& head, int pos)
{
    if (head == NULL)
    {
        return;
    }
    if (pos == 1)
    {
        Node* del = head;
        head = head->next;
        delete del;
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
    if (p->next == NULL)
    {
        return;
    }
    Node* del = p->next;
    p->next = del->next;
    delete del;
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
    Node* sorted = NULL;
    int step = 1;
    while (head != NULL)
    {
        // берем первый элемент из списка
        Node* cur = head;
        head = head->next;

        if (sorted == NULL)
        {
            cur->next = NULL;
            sorted = cur;
        }
        else if (cur->key < sorted->key)
        {
            cur->next = sorted;
            sorted = cur;
        }
        else
        {
            // ищем место для элемента
            Node* p = sorted;
            while (p->next != NULL)
            {
                if (p->next->key > cur->key)
                {
                    break;
                }
                p = p->next;
            }
            cur->next = p->next;
            p->next = cur;
        }

        cout << "Шаг " << step << ": ";
        print(sorted);
        cout << "  осталось: ";
        print(head);
        step++;
    }
    head = sorted;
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
            saveToFile(s, "list1.txt");
            cout << "Записано в файл" << endl;
        }
        else if (cmd == 11)
        {
            destroy(s);
            cout << "Уничтожено" << endl;
        }
        else if (cmd == 12)
        {
            loadFromFile(s, "list1.txt");
        }

        print(s);
    }
    destroy(s);
    return 0;
}
