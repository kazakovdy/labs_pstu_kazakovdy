// Лабораторная работа №11. Поиск данных с помощью хэш-таблиц.
// Вариант 6. Поля записи: ФИО, номер паспорта, адрес.
// Ключ - адрес. Хэш-функция: H(k) = [M * (k * A mod 1)], A = 0,618...
// Коллизии разрешаются методом открытой адресации (линейное опробование).

#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const string DATA_FILE = "records.txt";
const int GENERATED_COUNT = 120;

// Запись файла.
struct Record
{
    string fio;       // ФИО
    string passport;  // номер паспорта
    string address;   // адрес (ключ)
    bool deleted;     // true - запись помечена удалённой
};

// Узел вспомогательного односвязного списка.
struct Node
{
    Record data;
    Node* next;
};

// Статистика размещения записей в хэш-таблице.
struct HashStats
{
    int size;              // размер таблицы M
    int attempted;         // сколько активных записей пытались разместить
    int placed;            // сколько записей размещено
    int notPlaced;         // сколько записей не поместилось
    int collisions;        // общее число коллизий
    int keysWithCollision; // число ключей, у которых были коллизии
    int maxProbes;         // максимум просмотренных ячеек для одного ключа
};

Record* records = nullptr;   // динамический массив записей
int recordCount = 0;         // число записей в массиве (включая помеченные)
bool modified = false;       // true - есть несохранённые изменения

Record lastDeleted;          // копия последней удалённой записи
int lastDeletedPos = 0;      // её номер среди активных записей
bool hasLastDeleted = false; // true - последнее удаление можно отменить

// ---------- Работа с массивом записей ----------

// Количество активных (не помеченных удалёнными) записей.
int countActive()
{
    int count = 0;
    for (int i = 0; i < recordCount; i++)
    {
        if (!records[i].deleted)
            count++;
    }
    return count;
}

// Количество помеченных удалёнными записей.
int countDeleted()
{
    return recordCount - countActive();
}

// Номер активной записи (1, 2, ...) переводится в индекс массива.
// Если записи с таким номером нет, возвращается -1.
int activeNumberToIndex(int number)
{
    if (number < 1)
        return -1;

    int current = 0;
    for (int i = 0; i < recordCount; i++)
    {
        if (!records[i].deleted)
        {
            current++;
            if (current == number)
                return i;
        }
    }
    return -1;
}

// Индекс массива переводится в номер активной записи.
// Для помеченной записи или неверного индекса возвращается -1.
int indexToActiveNumber(int index)
{
    if (index < 0 || index >= recordCount || records[index].deleted)
        return -1;

    int number = 0;
    for (int i = 0; i <= index; i++)
    {
        if (!records[i].deleted)
            number++;
    }
    return number;
}

// Поиск индекса активной записи по адресу простым перебором.
// Используется для проверки дубликатов и корректировки по ключу.
int findActiveIndexByKey(const string& key)
{
    for (int i = 0; i < recordCount; i++)
    {
        if (!records[i].deleted && records[i].address == key)
            return i;
    }
    return -1;
}

// ---------- Генерация записей с помощью ДСЧ ----------

void generateRecords(int count)
{
    if (count < 1)
        count = 1;

    const string surnames[10] = {
        "Иванов", "Петров", "Сидоров", "Кузнецов", "Смирнов",
        "Попов", "Васильев", "Павлов", "Семёнов", "Голубев"
    };
    const string names[10] = {
        "Иван", "Пётр", "Александр", "Сергей", "Андрей",
        "Алексей", "Дмитрий", "Максим", "Николай", "Владимир"
    };
    const string patronymics[10] = {
        "Иванович", "Петрович", "Александрович", "Сергеевич", "Андреевич",
        "Алексеевич", "Дмитриевич", "Максимович", "Николаевич", "Владимирович"
    };
    const string streets[10] = {
        "Ленина", "Мира", "Пушкина", "Гагарина", "Советская",
        "Кирова", "Строителей", "Юбилейная", "Победы", "Центральная"
    };

    delete[] records;
    records = new Record[count];
    recordCount = count;
    hasLastDeleted = false;
    modified = true;

    srand(2026);

    for (int i = 0; i < count; i++)
    {
        // Уникальный номер паспорта: серия 4001..4999 и номер 100000..999999.
        string passport;
        bool unique;
        do
        {
            passport = to_string(rand() % 999 + 4001) + " " +
                       to_string(rand() % 900000 + 100000);
            unique = true;
            for (int j = 0; j < i; j++)
            {
                if (records[j].passport == passport)
                {
                    unique = false;
                    break;
                }
            }
        } while (!unique);

        // Уникальный адрес.
        string address;
        do
        {
            address = "г. Пермь, ул. " + streets[rand() % 10] +
                      ", д. " + to_string(rand() % 150 + 1) +
                      ", кв. " + to_string(rand() % 300 + 1);
            unique = true;
            for (int j = 0; j < i; j++)
            {
                if (records[j].address == address)
                {
                    unique = false;
                    break;
                }
            }
        } while (!unique);

        records[i].fio = surnames[rand() % 10] + " " +
                         names[rand() % 10] + " " +
                         patronymics[rand() % 10];
        records[i].passport = passport;
        records[i].address = address;
        records[i].deleted = false;
    }
}

// ---------- Файловые операции ----------

// Запись массива в текстовый файл в формате "флаг;ФИО;паспорт;адрес".
bool saveToFile(const string& fileName)
{
    ofstream file(fileName);
    if (!file.is_open())
    {
        cout << "Ошибка открытия файла " << fileName << " для записи." << endl;
        return false;
    }

    for (int i = 0; i < recordCount; i++)
    {
        file << (records[i].deleted ? 1 : 0) << ';'
             << records[i].fio << ';'
             << records[i].passport << ';'
             << records[i].address << '\n';
    }
    file.close();

    if (file.fail())
    {
        cout << "Ошибка записи в файл " << fileName << "." << endl;
        return false;
    }

    modified = false;
    cout << "Данные сохранены в файл " << fileName
         << " (всего записей: " << recordCount
         << ", помечено удалёнными: " << countDeleted() << ")." << endl;
    return true;
}

// Разбор строки файла "флаг;ФИО;паспорт;адрес".
bool parseRecord(const string& line, Record& r)
{
    size_t p1 = line.find(';');
    if (p1 == string::npos)
        return false;
    size_t p2 = line.find(';', p1 + 1);
    if (p2 == string::npos)
        return false;
    size_t p3 = line.find(';', p2 + 1);
    if (p3 == string::npos)
        return false;

    string flag = line.substr(0, p1);
    r.fio = line.substr(p1 + 1, p2 - p1 - 1);
    r.passport = line.substr(p2 + 1, p3 - p2 - 1);
    r.address = line.substr(p3 + 1);

    if (flag != "0" && flag != "1")
        return false;
    if (r.fio.empty() || r.passport.empty() || r.address.empty())
        return false;

    r.deleted = (flag == "1");
    return true;
}

// Загрузка массива из файла. При ошибке старый массив не изменяется.
bool loadFromFile(const string& fileName)
{
    ifstream file(fileName);
    if (!file.is_open())
    {
        cout << "Ошибка открытия файла " << fileName << " для чтения." << endl;
        return false;
    }

    Record* loaded = nullptr;
    int count = 0;
    int capacity = 0;
    string line;

    while (getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;

        Record r;
        if (!parseRecord(line, r))
        {
            cout << "Ошибка формата строки файла: " << line << endl;
            delete[] loaded;
            return false;
        }

        // Если массив заполнен, выделяется массив в два раза больше.
        if (count == capacity)
        {
            int newCapacity = (capacity == 0 ? 16 : capacity * 2);
            Record* bigger = new Record[newCapacity];
            for (int i = 0; i < count; i++)
                bigger[i] = loaded[i];
            delete[] loaded;
            loaded = bigger;
            capacity = newCapacity;
        }

        loaded[count] = r;
        count++;
    }
    file.close();

    delete[] records;
    records = loaded;
    recordCount = count;
    hasLastDeleted = false;
    modified = false;

    cout << "Загружено записей из файла " << fileName << ": " << recordCount
         << " (активных: " << countActive()
         << ", помечено удалёнными: " << countDeleted() << ")." << endl;
    return true;
}

// ---------- Хэш-функция и хэш-таблица ----------

// Преобразование строки-адреса в целое число k (полиномиальный хэш).
long long addressToNumber(const string& address)
{
    const long long P = 1000000007;
    long long k = 0;
    for (size_t i = 0; i < address.size(); i++)
    {
        unsigned char c = address[i];
        k = (k * 31 + c) % P;
    }
    return k;
}

// Мультипликативная хэш-функция: H(k) = [M * (k * A mod 1)], A = 0,618...
int hashAddress(const string& address, int tableSize)
{
    if (tableSize <= 0)
        return 0;

    const double A = 0.6180339887498949; // (sqrt(5) - 1) / 2
    double value = (double)addressToNumber(address) * A;
    double fraction = value - floor(value);
    int index = (int)(tableSize * fraction);
    if (index >= tableSize)
        index = tableSize - 1;
    if (index < 0)
        index = 0;
    return index;
}

// Проверка, является ли число x простым.
bool isPrime(int x)
{
    if (x < 2)
        return false;
    for (int d = 2; d <= x / d; d++)
    {
        if (x % d == 0)
            return false;
    }
    return true;
}

// Наименьшее простое число, не меньшее x.
int nextPrime(int x)
{
    if (x < 2)
        return 2;
    while (!isPrime(x))
        x++;
    return x;
}

// Рабочий размер таблицы: ближайшее простое число >= 2*active + 1.
int workingTableSize(int active)
{
    return nextPrime(2 * active + 1);
}

// Построение хэш-таблицы методом открытой адресации (линейное опробование).
// table[i] хранит индекс записи в массиве или -1, если ячейка свободна.
HashStats buildTable(int M, int* table)
{
    HashStats stats;
    stats.size = M;
    stats.attempted = 0;
    stats.placed = 0;
    stats.notPlaced = 0;
    stats.collisions = 0;
    stats.keysWithCollision = 0;
    stats.maxProbes = 0;

    for (int i = 0; i < M; i++)
        table[i] = -1;

    for (int i = 0; i < recordCount; i++)
    {
        if (records[i].deleted)
            continue;

        stats.attempted++;

        // Если все M ячеек уже заняты, запись разместить негде.
        if (stats.placed == M)
        {
            stats.notPlaced++;
            continue;
        }

        int start = hashAddress(records[i].address, M);
        int step = 0;
        while (table[(start + step) % M] != -1)
        {
            stats.collisions++;
            step++;
        }

        table[(start + step) % M] = i;
        stats.placed++;
        if (step > 0)
            stats.keysWithCollision++;
        if (step + 1 > stats.maxProbes)
            stats.maxProbes = step + 1;
    }

    return stats;
}

// Поиск ключа в готовой хэш-таблице линейным опробованием.
// Возвращает индекс записи в массиве или -1; checked - число просмотренных ячеек.
int findInTable(const string& key, int M, int* table, int& checked)
{
    int start = hashAddress(key, M);
    checked = 0;

    for (int step = 0; step < M; step++)
    {
        int position = (start + step) % M;
        checked++;

        if (table[position] == -1)
            return -1;

        int index = table[position];
        if (records[index].address == key)
            return index;
    }
    return -1;
}

// ---------- Вспомогательный односвязный список ----------

// Создание списка из массива. onlyActive = true - только активные записи.
Node* makeList(bool onlyActive)
{
    Node* head = nullptr;
    Node* tail = nullptr;

    for (int i = 0; i < recordCount; i++)
    {
        if (onlyActive && records[i].deleted)
            continue;

        Node* node = new Node;
        node->data = records[i];
        node->next = nullptr;

        if (head == nullptr)
            head = node;
        else
            tail->next = node;
        tail = node;
    }
    return head;
}

// Освобождение памяти всех узлов списка.
void freeList(Node* head)
{
    while (head != nullptr)
    {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

// Перенос элементов списка в новый динамический массив.
void listToArray(Node* head)
{
    int count = 0;
    for (Node* p = head; p != nullptr; p = p->next)
        count++;

    Record* newRecords = nullptr;
    if (count > 0)
        newRecords = new Record[count];

    int i = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        newRecords[i] = p->data;
        i++;
    }

    delete[] records;
    records = newRecords;
    recordCount = count;
}

// Добавление узла в начало списка.
void listAddFirst(Node*& head, const Record& r)
{
    Node* node = new Node;
    node->data = r;
    node->next = head;
    head = node;
}

// Добавление узла в конец списка.
void listAddLast(Node*& head, const Record& r)
{
    Node* node = new Node;
    node->data = r;
    node->next = nullptr;

    if (head == nullptr)
    {
        head = node;
        return;
    }

    Node* p = head;
    while (p->next != nullptr)
        p = p->next;
    p->next = node;
}

// Добавление узла на позицию pos (1..active+1) среди активных записей списка.
bool listAddAt(Node*& head, const Record& r, int pos)
{
    int active = 0;
    for (Node* p = head; p != nullptr; p = p->next)
    {
        if (!p->data.deleted)
            active++;
    }

    if (pos < 1 || pos > active + 1)
        return false;

    if (pos == 1)
    {
        listAddFirst(head, r);
        return true;
    }

    int seen = 0;
    Node* p = head;
    while (p != nullptr)
    {
        if (!p->data.deleted)
        {
            seen++;
            if (seen == pos - 1)
                break;
        }
        p = p->next;
    }

    if (p == nullptr)
    {
        listAddLast(head, r);
        return true;
    }

    Node* node = new Node;
    node->data = r;
    node->next = p->next;
    p->next = node;
    return true;
}

// Добавление записи через вспомогательный список.
// mode = 0 - в начало, 1 - в конец, 2 - на позицию pos среди активных записей.
bool addRecord(const Record& r, int mode, int pos)
{
    Record copy = r;
    copy.deleted = false;

    Node* head = makeList(false);
    bool ok = true;

    if (mode == 0)
        listAddFirst(head, copy);
    else if (mode == 1)
        listAddLast(head, copy);
    else
        ok = listAddAt(head, copy, pos);

    if (!ok)
    {
        freeList(head);
        return false;
    }

    listToArray(head);
    freeList(head);
    modified = true;
    return true;
}

// Физическое удаление помеченных записей: в массив переносятся только активные.
void compactDeleted()
{
    Node* list = makeList(true);
    listToArray(list);
    freeList(list);
    modified = true;
}

// Удаление записи по номеру среди активных записей (запись помечается).
// Если помеченных стало больше половины файла, выполняется физическое удаление.
bool deleteByNumber(int number)
{
    Node* list = makeList(false);
    int totalBefore = recordCount;
    int seen = 0;
    Node* target = nullptr;

    for (Node* p = list; p != nullptr; p = p->next)
    {
        if (!p->data.deleted)
        {
            seen++;
            if (seen == number)
            {
                target = p;
                break;
            }
        }
    }

    if (target == nullptr)
    {
        freeList(list);
        return false;
    }

    // Запоминаем удаляемую запись для возможной отмены.
    lastDeleted = target->data;
    lastDeleted.deleted = false;
    lastDeletedPos = number;
    hasLastDeleted = true;

    target->data.deleted = true;
    listToArray(list);
    freeList(list);
    modified = true;

    if (countDeleted() > recordCount / 2)
    {
        compactDeleted();
        cout << "Помеченных записей стало больше половины файла (всего было "
             << totalBefore << ") — выполнено физическое удаление." << endl;
    }
    return true;
}

// Удаление записи по ключу (адресу). Поиск номера активной записи,
// само удаление выполняет deleteByNumber через вспомогательный список.
bool deleteByKey(const string& key)
{
    int number = 0;
    for (int i = 0; i < recordCount; i++)
    {
        if (!records[i].deleted)
        {
            number++;
            if (records[i].address == key)
                return deleteByNumber(number);
        }
    }
    return false;
}

// Отмена последнего удаления.
bool undoLastDelete()
{
    if (!hasLastDeleted)
        return false;

    // Если запись ещё находится в массиве с пометкой, снимаем пометку.
    int found = -1;
    for (int i = 0; i < recordCount; i++)
    {
        if (records[i].deleted && records[i].address == lastDeleted.address)
        {
            found = i;
            break;
        }
    }

    if (found >= 0)
    {
        records[found].deleted = false;
    }
    else
    {
        // После физического удаления запись возвращается на прежнее место.
        Node* list = makeList(false);
        int active = 0;
        for (Node* p = list; p != nullptr; p = p->next)
        {
            if (!p->data.deleted)
                active++;
        }

        int pos = lastDeletedPos;
        if (pos < 1)
            pos = 1;
        if (pos > active + 1)
            pos = active + 1;

        Record restored = lastDeleted;
        restored.deleted = false;
        listAddAt(list, restored, pos);
        listToArray(list);
        freeList(list);
    }

    hasLastDeleted = false;
    modified = true;
    return true;
}

// ---------- Ввод и корректировка записей ----------

// Вывод приглашения, чтение строки и удаление пробелов по краям.
string readLine(const string& prompt)
{
    cout << prompt;
    string s;
    if (!getline(cin, s))
        return "";

    while (!s.empty() && (s[0] == ' ' || s[0] == '\t' || s[0] == '\r'))
        s.erase(0, 1);
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r'))
        s.pop_back();

    return s;
}

// Преобразование строки из цифр в целое число.
bool parseNumber(const string& s, int& value)
{
    if (s.empty())
        return false;

    value = 0;
    for (size_t i = 0; i < s.size(); i++)
    {
        if (s[i] < '0' || s[i] > '9')
            return false;
        value = value * 10 + (s[i] - '0');
    }
    return true;
}

// Ввод полей новой записи с проверкой корректности.
bool inputNewRecord(Record& r)
{
    r.fio = readLine("ФИО: ");
    r.passport = readLine("Номер паспорта: ");
    r.address = readLine("Адрес (ключ): ");
    r.deleted = false;

    if (r.fio.empty() || r.passport.empty() || r.address.empty())
    {
        cout << "Ошибка: все поля должны быть заполнены." << endl;
        return false;
    }
    if (r.fio.find(';') != string::npos || r.passport.find(';') != string::npos)
    {
        cout << "Ошибка: поля ФИО и номер паспорта не должны содержать ';'." << endl;
        return false;
    }
    if (findActiveIndexByKey(r.address) >= 0)
    {
        cout << "Ошибка: запись с таким адресом (ключом) уже существует." << endl;
        return false;
    }
    return true;
}

// Корректировка активной записи по индексу массива.
// Пустая строка при вводе оставляет поле без изменений.
bool editRecordByIndex(int index)
{
    if (index < 0 || index >= recordCount || records[index].deleted)
        return false;

    cout << "Текущая запись: ФИО: " << records[index].fio
         << " | паспорт: " << records[index].passport
         << " | адрес: " << records[index].address << endl;

    Record updated = records[index];
    string s;

    s = readLine("Новое ФИО (Enter - оставить без изменений): ");
    if (!s.empty())
        updated.fio = s;

    s = readLine("Новый номер паспорта (Enter - оставить без изменений): ");
    if (!s.empty())
        updated.passport = s;

    s = readLine("Новый адрес (ключ) (Enter - оставить без изменений): ");
    if (!s.empty())
        updated.address = s;

    if (updated.fio.empty() || updated.passport.empty() || updated.address.empty())
    {
        cout << "Ошибка: поля не могут быть пустыми." << endl;
        return false;
    }
    if (updated.fio.find(';') != string::npos ||
        updated.passport.find(';') != string::npos)
    {
        cout << "Ошибка: поля ФИО и номер паспорта не должны содержать ';'." << endl;
        return false;
    }

    int sameKey = findActiveIndexByKey(updated.address);
    if (sameKey >= 0 && sameKey != index)
    {
        cout << "Ошибка: запись с таким адресом (ключом) уже существует." << endl;
        return false;
    }

    records[index] = updated;
    modified = true;
    return true;
}

// ---------- Вывод и поиск ----------

// Печать одной записи в одной строке.
void printRecordLine(int number, const Record& r)
{
    cout << number << ". ФИО: " << r.fio
         << " | паспорт: " << r.passport
         << " | адрес: " << r.address << endl;
}

// Печать всех активных записей и итоговой статистики.
void printAllRecords()
{
    int number = 0;
    for (int i = 0; i < recordCount; i++)
    {
        if (!records[i].deleted)
        {
            number++;
            printRecordLine(number, records[i]);
        }
    }
    cout << "Всего записей в массиве: " << recordCount
         << ", активных: " << countActive()
         << ", помечено удалёнными: " << countDeleted() << "." << endl;
}

// Поиск записи по ключу с помощью хэш-таблицы рабочего размера.
bool searchByKey(const string& key)
{
    int active = countActive();
    if (active == 0)
    {
        cout << "Массив пуст." << endl;
        return false;
    }

    int M = workingTableSize(active);
    int* table = new int[M];
    buildTable(M, table);

    int checked = 0;
    int index = findInTable(key, M, table, checked);
    delete[] table;

    if (index >= 0)
    {
        cout << "Найдено (размер хэш-таблицы " << M
             << ", просмотрено ячеек: " << checked << "):" << endl;
        printRecordLine(indexToActiveNumber(index), records[index]);
        return true;
    }

    cout << "Запись с адресом \"" << key << "\" не найдена (размер "
         << "хэш-таблицы " << M
         << ", просмотрено ячеек: " << checked << ")." << endl;
    return false;
}

// Статистика коллизий для M = 40, 75 и 90.
void printCollisionStats()
{
    int active = countActive();
    cout << "Активных записей: " << active << endl;
    cout << "M | Размещено | Не помещ. | Ключей с колл. | "
         << "Всего коллизий | Макс. проб" << endl;

    int sizes[3] = { 40, 75, 90 };
    for (int k = 0; k < 3; k++)
    {
        int M = sizes[k];
        int* table = new int[M];
        HashStats stats = buildTable(M, table);
        delete[] table;

        cout << stats.size << " | " << stats.placed << " | "
             << stats.notPlaced << " | " << stats.keysWithCollision << " | "
             << stats.collisions << " | " << stats.maxProbes << endl;
    }

    if (active > 40)
    {
        cout << "Примечание: при M < " << active
             << " таблица открытой адресации заполняется полностью, "
             << "поэтому оставшиеся записи не помещаются." << endl;
    }
}

// Вывод текущего состояния массива.
void printState()
{
    int active = countActive();
    cout << "Файл данных: " << DATA_FILE
         << " | изменения сохранены: " << (modified ? "нет" : "да") << endl;
    cout << "Всего записей в массиве: " << recordCount
         << ", активных: " << active
         << ", помечено удалёнными: " << countDeleted() << endl;
    cout << "Рабочий размер хэш-таблицы: M="
         << workingTableSize(active) << endl;

    if (hasLastDeleted)
    {
        cout << "Доступна отмена последнего удаления: "
             << lastDeleted.fio
             << " (адрес: " << lastDeleted.address
             << ", позиция " << lastDeletedPos << ")" << endl;
    }
    else
    {
        cout << "Отмена последнего удаления недоступна." << endl;
    }
}

// ---------- Меню ----------

void printMenu()
{
    cout << "\n========== Меню (лабораторная работа №11, вариант 6) ==========" << endl;
    cout << " 1 - Сгенерировать массив (120 записей) и сохранить в файл" << endl;
    cout << " 2 - Загрузить массив из файла" << endl;
    cout << " 3 - Сохранить изменения в файл" << endl;
    cout << " 4 - Показать все записи" << endl;
    cout << " 5 - Добавить запись в начало" << endl;
    cout << " 6 - Добавить запись в конец" << endl;
    cout << " 7 - Добавить запись на позицию" << endl;
    cout << " 8 - Удалить запись по ключу (адресу)" << endl;
    cout << " 9 - Удалить запись по номеру" << endl;
    cout << "10 - Отменить последнее удаление" << endl;
    cout << "11 - Изменить запись по ключу (адресу)" << endl;
    cout << "12 - Изменить запись по номеру" << endl;
    cout << "13 - Поиск по ключу (адресу) с помощью хэш-таблицы" << endl;
    cout << "14 - Подсчитать коллизии для M = 40, 75, 90" << endl;
    cout << "15 - Показать состояние массива" << endl;
    cout << " 0 - Выход" << endl;
}

// Чтение номера пункта меню.
// Возвращает -1 при ошибке ввода и -2 при конце ввода (EOF).
int readMenuChoice()
{
    string s = readLine("Выберите пункт меню: ");
    if (s.empty() && cin.eof())
        return -2;

    int choice;
    if (!parseNumber(s, choice))
        return -1;
    return choice;
}

// Главный цикл меню.
void runMenu()
{
    while (true)
    {
        printMenu();
        int choice = readMenuChoice();

        if (choice == -2)
            break;
        if (choice == -1)
        {
            cout << "Ошибка ввода: введите номер пункта меню." << endl;
            continue;
        }

        if (choice == 0)
        {
            return;
        }
        else if (choice == 1)
        {
            generateRecords(GENERATED_COUNT);
            cout << "Сгенерировано записей: " << recordCount
                 << " (ДСЧ, зерно 2026)." << endl;
            saveToFile(DATA_FILE);
        }
        else if (choice == 2)
        {
            loadFromFile(DATA_FILE);
        }
        else if (choice == 3)
        {
            saveToFile(DATA_FILE);
        }
        else if (choice == 4)
        {
            printAllRecords();
        }
        else if (choice == 5 || choice == 6 || choice == 7)
        {
            Record r;
            if (!inputNewRecord(r))
                continue;

            if (choice == 7)
            {
                string posText = readLine("Позиция для вставки (1.." +
                                          to_string(countActive() + 1) + "): ");
                int pos;
                if (!parseNumber(posText, pos))
                    pos = 0;
                if (!addRecord(r, 2, pos))
                {
                    cout << "Ошибка: неверная позиция." << endl;
                    continue;
                }
            }
            else
            {
                addRecord(r, choice == 5 ? 0 : 1, 0);
            }
            cout << "Запись добавлена. Активных записей: "
                 << countActive() << "." << endl;
        }
        else if (choice == 8)
        {
            string key = readLine("Введите адрес (ключ) для удаления: ");
            if (deleteByKey(key))
            {
                cout << "Запись с адресом \"" << key
                     << "\" помечена как удалённая." << endl;
            }
            else
            {
                cout << "Запись с адресом \"" << key << "\" не найдена." << endl;
            }
        }
        else if (choice == 9)
        {
            string numText = readLine("Введите номер записи для удаления: ");
            int number;
            if (!parseNumber(numText, number))
                number = 0;
            if (deleteByNumber(number))
            {
                cout << "Запись №" << number << " помечена как удалённая." << endl;
            }
            else
            {
                cout << "Запись с номером " << number << " не найдена." << endl;
            }
        }
        else if (choice == 10)
        {
            if (undoLastDelete())
                cout << "Последнее удаление отменено." << endl;
            else
                cout << "Отмена невозможна: нет данных о последнем удалении." << endl;
        }
        else if (choice == 11 || choice == 12)
        {
            int index = -1;

            if (choice == 11)
            {
                string key = readLine("Введите адрес (ключ) изменяемой записи: ");
                index = findActiveIndexByKey(key);
                if (index < 0)
                    cout << "Запись с адресом \"" << key << "\" не найдена." << endl;
            }
            else
            {
                string numText = readLine("Введите номер изменяемой записи: ");
                int number;
                if (!parseNumber(numText, number))
                    number = 0;
                index = activeNumberToIndex(number);
                if (index < 0)
                    cout << "Запись с номером " << number << " не найдена." << endl;
            }

            if (index >= 0 && editRecordByIndex(index))
                cout << "Запись изменена." << endl;
        }
        else if (choice == 13)
        {
            string key = readLine("Введите адрес (ключ) для поиска: ");
            searchByKey(key);
        }
        else if (choice == 14)
        {
            printCollisionStats();
        }
        else if (choice == 15)
        {
            printState();
        }
        else
        {
            cout << "Неизвестный пункт меню." << endl;
        }
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    cout << "Лабораторная работа №11. Поиск данных с помощью хэш-таблиц."
         << endl;
    cout << "Вариант 6: ФИО, номер паспорта, адрес; ключ - адрес; "
         << "открытая адресация." << endl;

    ifstream probe(DATA_FILE);
    bool fileExists = probe.good();
    probe.close();

    if (fileExists)
    {
        if (!loadFromFile(DATA_FILE))
        {
            cout << "Файл не загружен — формируется новый массив." << endl;
            generateRecords(GENERATED_COUNT);
            saveToFile(DATA_FILE);
        }
    }
    else
    {
        cout << "Файл " << DATA_FILE << " не найден — формируется массив из "
             << GENERATED_COUNT << " записей." << endl;
        generateRecords(GENERATED_COUNT);
        saveToFile(DATA_FILE);
    }

    runMenu();

    if (modified)
        cout << "Внимание: есть несохранённые изменения (пункт 3 меню)."
             << endl;

    delete[] records;
    records = nullptr;
    recordCount = 0;
    return 0;
}
