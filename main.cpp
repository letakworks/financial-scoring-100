#include <iostream>
#include <iomanip>
#include <windows.h>
#include "scoring.hpp"

using namespace std;
using namespace Scoring;

bool readInput(Input& in) {
    string line;
    for (int i = 0; i < COUNT; ++i) {
        while (true) {
            cout << NAME[i] << " [" << LOW[i] << " ... "
                 << HIGH[i] << "]: ";
            if (!getline(cin, line) || line == "q") return false;
            double value;
            if (!parseNumber(line, value)) {
                cout << "Ошибка ввода. Введите одно число.\n";
            } else if (!inRange(i, value)) {
                cout << "Ошибка диапазона. Допустимо от "
                     << LOW[i] << " до " << HIGH[i] << ".\n";
            } else {
                in.x[i] = value;
                break;
            }
        }
    }
    return true;
}

void printResult(const Output& out) {
    const string label[] = {
        "", "хорошее", "удовлетворительное",
        "неустойчивое", "кризисное"
    };
    cout << fixed << setprecision(2);
    cout << "\nИнтегральный показатель: " << out.score << '\n';
    double shown = round(out.score * 100) / 100;
    if (shown != out.score) {
        cout << "До округления для вывода: "
             << defaultfloat << setprecision(12) << out.score << '\n';
    }
    cout << "Группа финансового состояния: " << out.group
         << " (" << label[out.group] << ")\n";
    cout << "Вероятность банкротства: " << out.percent << "%\n";
    cout << "Рекомендация: " << out.advice << "\n\n";
}

bool repeat() {
    string answer;
    while (true) {
        cout << "Новый расчёт? 1 - да, 0 - выход: ";
        if (!getline(cin, answer)) return false;
        if (answer == "1") return true;
        if (answer == "0" || answer == "q") return false;
        cout << "Ошибка выбора. Введите 1 или 0.\n";
    }
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    cout << "Финансовый скоринг предприятия\n";
    cout << "Введите пять чисел по одному. Для выхода введите q.\n";
    Input in;
    do {
        if (!readInput(in)) break;
        Output out = calculate(in);
        printResult(out);
    } while (repeat());
    return 0;
}
