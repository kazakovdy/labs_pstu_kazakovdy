// Сформировать двоичный файл из элементов, заданной в ва-рианте структуры, распечатать его содержимое, выполнить удаление
// и добавление элементов в соответствии со своим вариантом, используя для поиска удаляемых или 
// добавляе-мых элементов функцию. Формирование, печать, добавление и удаление элементов оформить в виде функций. 
// Преду-смотреть сообщения об ошибках при открытии файла и вы-полнении операций ввода/вывода.
// 6.	 Структура "Школьник":
// -	фамилия, имя, отчество;
// -	класс;
// -	номер телефона;
// -	оценки по предметам (математика, физика, русский язык, литература).
// Удалить все элементы, у которых есть 2 хотя бы по одно-му предмету, добавить элемент в начало файла.
// Лабораторная работа №8. Вариант 6. Структура "Школьник".
// Удалить всех, у кого есть двойка, добавить элемент в начало файла.

#include <iostream>
#include <cstdio>
#include <clocale>
using namespace std;

struct Student {
    char surname[30];
    char name[30];
    char patronymic[30];
    int  klass;
    char phone[20];
    int  marks[4];      // математика, физика, русский, литература
};

// ввод одного школьника
void input(Student& s)
{
    cout << "Введите ФИО (фамилия имя отчество): ";
    cin >> s.surname >> s.name >> s.patronymic;
    cout << "Введите класс (например, 10): ";
    cin >> s.klass;
    cout << "Введите номер телефона: ";
    cin >> s.phone;
    cout << "Введите 4 оценки (математика физика русский литература): ";
    for (int i = 0; i < 4; i++)
        cin >> s.marks[i];
}

// вывод одного школьника
void printOne(Student& s)
{
    cout << s.surname << " " << s.name << " " << s.patronymic
         << ", класс " << s.klass << ", тел. " << s.phone << ", оценки:";
    for (int i = 0; i < 4; i++)
        cout << " " << s.marks[i];
    cout << endl;
}
//есть ли хотя бы одна двойка
bool hasTwo(Student& s)
{
    for (int i = 0; i < 4; i++)
        if (s.marks[i] == 2) return true;
    return false;
}
// формирование файла
void create()
{
    FILE* f = fopen("students.dat", "wb");
    if (f == NULL)
    {
        cout << "Ошибка открытия файла students.dat для записи" << endl;
        return;
    }
    int n;
    cout << "Сколько школьников добавить в файл? ";
    if (!(cin >> n) || n < 0)
    {
        cout << "Ошибка ввода количества школьников" << endl;
        fclose(f);
        return;
    }
    for (int i = 0; i < n; i++) {
        Student s;
        input(s);
        if (fwrite(&s, sizeof(Student), 1, f) != 1)
        {
            cout << "Ошибка записи в файл students.dat" << endl;
            fclose(f);
            return;
        }
    }
    if (fclose(f) != 0)
        cout << "Ошибка закрытия файла students.dat" << endl;
}
// печать файла
void print()
{
    FILE* f = fopen("students.dat", "rb");
    if (f == NULL)
    {
        cout << "Ошибка открытия файла students.dat для чтения" << endl;
        return;
    }
    Student s;
    cout << "--- Файл ---" << endl;
    while (fread(&s, sizeof(Student), 1, f) == 1)
        printOne(s);
    if (ferror(f))
        cout << "Ошибка чтения из файла students.dat" << endl;
    fclose(f);
}
// удаление: переписываем во временный файл всех, кроме тех, у кого есть двойка
void removeBad()
{
    FILE* in = fopen("students.dat", "rb");
    if (in == NULL)
    {
        cout << "Ошибка открытия файла students.dat для чтения" << endl;
        return;
    }
    FILE* out = fopen("tmp.dat", "wb");
    if (out == NULL)
    {
        cout << "Ошибка открытия файла tmp.dat для записи" << endl;
        fclose(in);
        return;
    }
    Student s;
    bool ok = true;
    while (fread(&s, sizeof(Student), 1, in) == 1)
    {
        if (!hasTwo(s) && fwrite(&s, sizeof(Student), 1, out) != 1)
        {
            cout << "Ошибка записи в файл tmp.dat" << endl;
            ok = false;
            break;
        }
    }
    if (ferror(in))
    {
        cout << "Ошибка чтения из файла students.dat" << endl;
        ok = false;
    }
    if (fclose(in) != 0)
    {
        cout << "Ошибка закрытия файла students.dat" << endl;
        ok = false;
    }
    if (fclose(out) != 0)
    {
        cout << "Ошибка закрытия файла tmp.dat" << endl;
        ok = false;
    }
    if (!ok)
    {
        remove("tmp.dat");
        return;
    }
    if (remove("students.dat") != 0)
    {
        cout << "Ошибка удаления файла students.dat" << endl;
        return;
    }
    if (rename("tmp.dat", "students.dat") != 0)
        cout << "Ошибка переименования файла tmp.dat" << endl;
}
// добавление в начало: сначала новая запись, потом все старые
void addToStart()
{
    FILE* in = fopen("students.dat", "rb");
    if (in == NULL)
    {
        cout << "Ошибка открытия файла students.dat для чтения" << endl;
        return;
    }
    FILE* out = fopen("tmp.dat", "wb");
    if (out == NULL)
    {
        cout << "Ошибка открытия файла tmp.dat для записи" << endl;
        fclose(in);
        return;
    }
    Student s;
    input(s);
    bool ok = true;
    if (fwrite(&s, sizeof(Student), 1, out) != 1)
    {
        cout << "Ошибка записи в файл tmp.dat" << endl;
        ok = false;
    }
    while (ok && fread(&s, sizeof(Student), 1, in) == 1)
    {
        if (fwrite(&s, sizeof(Student), 1, out) != 1)
        {
            cout << "Ошибка записи в файл tmp.dat" << endl;
            ok = false;
        }
    }
    if (ferror(in))
    {
        cout << "Ошибка чтения из файла students.dat" << endl;
        ok = false;
    }
    if (fclose(in) != 0)
    {
        cout << "Ошибка закрытия файла students.dat" << endl;
        ok = false;
    }
    if (fclose(out) != 0)
    {
        cout << "Ошибка закрытия файла tmp.dat" << endl;
        ok = false;
    }
    if (!ok)
    {
        remove("tmp.dat");
        return;
    }
    if (remove("students.dat") != 0)
    {
        cout << "Ошибка удаления файла students.dat" << endl;
        return;
    }
    if (rename("tmp.dat", "students.dat") != 0)
        cout << "Ошибка переименования файла tmp.dat" << endl;
}

int main()
{
    setlocale(LC_ALL, "rus");
    cout << "=== Формирование файла students.dat ===" << endl;
    create();
    print();
    cout << "=== Удаление школьников, у которых есть хотя бы одна двойка ===" << endl;
    removeBad();
    print();
    cout << "=== Добавление нового школьника в начало файла ===" << endl;
    addToStart();
    print();
    return 0;
}
