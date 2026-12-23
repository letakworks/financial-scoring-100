#pragma execution_character_set("utf-8")
#include <iostream>
#include <iomanip>
#ifdef _WIN32
#include <windows.h>
#endif
#include <cmath>
#include <sstream>
#include <string>

const bool RUN_TESTS = false;

namespace Scoring {
using std::string;

const int COUNT = 5;
const string NAME[COUNT] = {
    "Автономия", "Покрытие", "Оборачиваемость",
    "Рентабельность активов", "Рентабельность продаж"
};
const int LOW[COUNT] = {0, 0, 0, -1, -1};
const int HIGH[COUNT] = {1, 10, 10, 1, 1};
const double TARGET[COUNT] = {0.6, 2, 0.75, 0.5, 1};
const double K = -4;

struct Input {
    double x[COUNT] = {};
};

struct Output {
    double score;
    int group;
    int percent;
    string advice;
};

bool parseNumber(const string& line, double& value) {
    std::istringstream input(line);
    string s, extra;
    if (!(input >> s) || input >> extra) return false;
    if (s.size() > 32) return false;

    int start = 0;
    if (s[0] == '-' || s[0] == '+') start = 1;
    int length = static_cast<int>(s.size());
    if (start == length) return false;

    bool dot = false;
    for (int j = start; j < length; ++j) {
        if (s[j] == '.' || s[j] == ',') {
            if (dot || j == start || j == length - 1) return false;
            if (length - j - 1 > 12) return false;
            dot = true;
            s[j] = '.';
        } else if (s[j] < '0' || s[j] > '9') {
            return false;
        }
    }
    std::istringstream number(s);
    return (number >> value) && std::isfinite(value);
}

bool inRange(int i, double value) {
    return value >= LOW[i] && value <= HIGH[i];
}

Output calculate(const Input& in) {
    const string tips[COUNT] = {
        "Проверьте долю заёмных средств.",
        "Сопоставьте оборотные активы и краткосрочные долги.",
        "Проверьте сроки оборота запасов и оплаты счетов.",
        "Оцените отдачу от используемых активов.",
        "Сравните себестоимость и выручку от продаж."
    };
    double sum = 0;
    double minimum = 1;
    string advice = "Все ориентиры достигнуты.";
    for (int i = 0; i < COUNT; ++i) {
        double n = in.x[i] / TARGET[i];
        if (n < 0) n = 0;
        if (n > 1) n = 1;
        sum += n;
        if (n < minimum) {
            minimum = n;
            advice = tips[i];
        }
    }
    double score = std::round(sum / COUNT * 1e12) / 1e12;
    int group;
    if (score > 0.8) group = 1;
    else if (score >= 0.6) group = 2;
    else if (score >= 0.4) group = 3;
    else group = 4;
    double pd = 1.0 / (1.0 + std::exp(-K * score));
    int percent = static_cast<int>(std::round(100 * pd));
    return {score, group, percent, advice};
}
}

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

int total = 0;
int passed = 0;

void check(bool ok) {
    ++total;
    if (ok) ++passed;
    std::cout << total << (ok ? " OK" : " FAIL") << '\n';
}

void testScore(Input in, double score, int group, int percent) {
    Output out = calculate(in);
    check(std::abs(out.score - score) < 1e-10
          && out.group == group && out.percent == percent
          && !out.advice.empty());
}

int runTests() {
    testScore({{0.6, 1.8, 0.3, 0.4, 0.7}}, 0.76, 2, 5);
    testScore({{0.3, 1.2, 0.6, 0.2, 0.5}}, 0.56, 3, 10);
    testScore({{0, 0, 0, -1, -1}}, 0, 4, 50);
    testScore({{1, 10, 10, 1, 1}}, 1, 1, 2);
    testScore({{0.6, 1.99, 0, 0, 0}}, 0.399, 4, 17);
    testScore({{0.6, 2, 0, 0, 0}}, 0.4, 3, 17);
    testScore({{0.6, 2, 0.75, 0, 0}}, 0.6, 2, 8);
    testScore({{0.6, 2, 0.75, 0.5, 0}}, 0.8, 2, 4);
    testScore({{0.6, 2, 0.75, 0.5, 0.01}}, 0.802, 1, 4);

    double v;
    check(parseNumber(" 0,6 ", v) && v == 0.6);
    check(parseNumber("-0.2", v) && v == -0.2);
    check(!parseNumber("abc", v));
    check(!parseNumber("12abc", v));
    check(!parseNumber("", v));
    check(!parseNumber("1.2.3", v));
    check(!parseNumber("0 1", v));
    check(!inRange(0, -0.1));
    check(!inRange(1, 10.1));
    check(!inRange(3, -1.01));
    check(inRange(4, -1) && inRange(4, 1));

    std::cout << passed << "/" << total << '\n';
    return passed == total ? 0 : 1;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
    if (RUN_TESTS) return runTests();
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
