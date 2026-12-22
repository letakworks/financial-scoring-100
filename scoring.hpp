#pragma once
#include <cmath>
#include <sstream>
#include <string>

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

inline bool parseNumber(const string& line, double& value) {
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

inline bool inRange(int i, double value) {
    return value >= LOW[i] && value <= HIGH[i];
}

inline Output calculate(const Input& in) {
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
