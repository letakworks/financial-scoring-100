#include <iostream>
#include "../scoring.hpp"

using namespace Scoring;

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

int main() {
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
