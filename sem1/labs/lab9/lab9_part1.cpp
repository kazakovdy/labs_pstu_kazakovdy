// 1) 	Скопировать из файла F1 в файл F2 строки, начиная с N до K.

#include <iostream>
#include <fstream>
#include <string>
using namespace std;
int main()
{
    int N,K;
    cout<<"Enter N and K ";
    cin>>N>>K;
    if (N>K || N<1)
    {
        cout<<"Incorrect answer";
        return 67;
    }
    // часть 1
    ifstream fin("f1.txt");
    if (!fin.is_open())
    {
        cout<<"Error file 1";
        return 67;
    }
    ofstream fout("f2.txt");
    if (!fout.is_open())
    {
        cout<<"Error file 2";
        return 67;
    }
    string line;
    int num=0;
    while(getline(fin,line))
    {
        num++;
        if (num>K) break;
        if (num>=N)
            fout<<line<<'\n';
    }
    fin.close();
    fout.close();
}