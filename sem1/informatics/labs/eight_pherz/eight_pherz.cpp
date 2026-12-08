#include <iostream>
#include <cstdlib>   // abs
#include <chrono>    // для паузы
#include <thread>    // для паузы
using namespace std;

const int N = 8;     // размер доски и количество ферзей
int pos[N];          // pos[строка] = столбец, где стоит ферзь (-1 = в строке ферзя нет)
int solutions = 0;       // сколько решений найдено

// Рисуем доску в консоли
void draw() {
    cout << "\033[H\033[2J";            // очистить экран (ANSI-код; если не работает, замени на system("cls");)
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            if (pos[r] == c) cout << "Q ";   // в этой клетке стоит ферзь
            else             cout << ". ";   // пустая клетка
        }
        cout << "\n";
    }
    // пауза 100 мс, чтобы анимацию было видно (чем меньше число, тем быстрее)
    this_thread::sleep_for(chrono::milliseconds(100));
}

// Можно ли поставить ферзя в клетку (row, col)?
// Проверяем только строки выше, ниже ферзей ещё нет.
bool isSafe(int row, int col) {
    for (int r = 0; r < row; r++) {
        if (pos[r] == col) return false;                  // тот же столбец
        if (abs(pos[r] - col) == row - r) return false;   // та же диагональ
    }
    return true;   // никто не бьёт эту клетку
}

// Расставляем ферзей, начиная со строки row (перебор с возвратом)
void solve(int row) {
    if (row == N) {                       // все 8 ферзей стоят, решение найдено
        solutions++;                          // увеличиваем счётчик решений
        draw();
        cout << "\nРешение №" << solutions << "\n";
        cout << "Нажмите Enter для продолжения...";
        cin.get();                        // ждём, пока пользователь нажмёт Enter
        return;                           // возвращаемся назад и ищем следующее решение
    }

    for (int col = 0; col < N; col++) {   // пробуем каждый столбец в этой строке
        if (isSafe(row, col)) {
            pos[row] = col;               // ставим ферзя
            draw();                       // показываем это

            solve(row + 1);               // расставляем остальных

            pos[row] = -1;                // убираем ферзя (возврат назад)
            draw();                       // показываем, как ферзь исчез
        }
    }
}

int main() {
    for (int i = 0; i < N; i++) pos[i] = -1;   // сначала доска пустая

    solve(0);

    cout << "\nВсего решений: " << solutions << "\n";
    return 0;
}