// 1) 	Скопировать из файла F1 в файл F2 строки, начиная с N до K.

#include <iostream>
#include <fstream>
#include <string>
using namespace std;
int main()
{
    cout << "Программа копирует строки с N по K из файла f1.txt в файл f2.txt." << endl;
    cout << "Файл f1.txt должен находиться в папке с программой." << endl;

    int N = 0, K = 0;
    cout << "Введите N и K (N — первая строка, K — последняя, нумерация с 1): ";
    if (!(cin >> N >> K) || N > K || N < 1)
    {
        cout << "Ошибка: должно выполняться условие 1 <= N <= K" << endl;
        return 1;
    }
    // часть 1
    ifstream fin("f1.txt");
    if (!fin.is_open())
    {
        cout << "Ошибка: не удалось открыть файл f1.txt для чтения" << endl;
        return 1;
    }
    ofstream fout("f2.txt");
    if (!fout.is_open())
    {
        cout << "Ошибка: не удалось открыть файл f2.txt для записи" << endl;
        return 1;
    }
    string line;
    int num = 0;
    while (getline(fin, line))
    {
        num++;
        if (num > K) break;
        if (num >= N)
            fout << line << '\n';
    }
    fin.close();
    fout.close();
    cout << "Готово: строки с " << N << " по " << K << " скопированы в файл f2.txt" << endl;
    return 0;
}