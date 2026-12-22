// 2) 	Подсчитать количество согласных букв в файле F2.
#include <iostream>
#include <fstream>
#include <string>
#include <clocale>
using namespace std;

int main()
{
    cout << "Программа считает количество согласных букв в файле f2.txt." << endl;
    cout << "Файл f2.txt должен находиться в папке с программой." << endl;

    ifstream f2("f2.txt");
    if (!f2.is_open())
    {
        cout << "Ошибка: не удалось открыть файл f2.txt для чтения" << endl;
        return 1;
    }
    // Байты согласных заданы в кодировке Windows-1251, чтобы результат
    // не зависел от кодировки исходного файла программы.
    const string alf =
        "\xE1\xE2\xE3\xE4\xE6\xE7\xE9\xEA\xEB\xEC\xED\xEF\xF0\xF1\xF2\xF4\xF5\xF6\xF7\xF8\xF9"
        "\xC1\xC2\xC3\xC4\xC6\xC7\xC9\xCA\xCB\xCC\xCD\xCF\xD0\xD1\xD2\xD4\xD5\xD6\xD7\xD8\xD9"
        "bcdfghjklmnpqrstvwxyz"
        "BCDFGHJKLMNPQRSTVWXYZ";
    char symv;
    int count = 0;
    while (f2.get(symv))
    {
        if (alf.find(symv) != string::npos)
            count++;
    }
    f2.close();
    cout << "Количество согласных: " << count << endl;
    return 0;
}
