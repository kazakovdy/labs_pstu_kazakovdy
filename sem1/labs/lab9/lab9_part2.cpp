// 2) 	Подсчитать количество согласных букв в файле F2.
#include <iostream>
#include <fstream>
#include <string>
#include <clocale>
using namespace std;

int main()
{
    ifstream f2("f2.txt");
    if (!f2.is_open())
    {
        cout << "Error reading f2" << endl;
        return 1;
    }
    const string alf =
        "бвгджзйклмнпрстфхцчшщ"
        "БВГДЖЗЙКЛМНПРСТФХЦЧШЩ"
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