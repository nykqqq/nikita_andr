#include <iostream>
#include <set>
#include <vector>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    long long x;
    cout << "Введите число x: ";
    if (!(cin >> x) || x < 1) {
        cout << "Число не существует (должно быть натуральным)" << endl;
        return 0;
    }

    set<long long> nums;

    // Перебираем степени 3, 5, 7 так, чтобы произведение <= x
    for (long long p3 = 1; p3 <= x; p3 *= 3) {
        for (long long p5 = 1; p3 * p5 <= x; p5 *= 5) {
            for (long long p7 = 1; p3 * p5 * p7 <= x; p7 *= 7) {
                nums.insert(p3 * p5 * p7);
                if (p7 > x / 7) break; // защита от переполнения
            }
            if (p5 > x / 5) break;
        }
        if (p3 > x / 3) break;
    }

    cout << "Числа вида 3^K * 5^L * 7^M, не превосходящие " << x << ":" << endl;
    for (long long v : nums)
        cout << v << " ";
    cout << endl;

    return 0;
}