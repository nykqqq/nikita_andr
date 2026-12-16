#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>
#include <cstdio>

using namespace std;

// ============================================================
//  ЛАБА №12. ВНЕШНЯЯ МНОГОФАЗНАЯ СОРТИРОВКА
// ============================================================
//
//  Схема:
//   1. Читаем исходный файл, режем данные на упорядоченные серии
//      (каждая серия сортируется в памяти std::sort).
//   2. Раскладываем серии поочерёдно по двум файлам FA и FB.
//   3. Многофазно сливаем: попарно серии из FA и FB -> FC,
//      затем перераспределяем обратно в FA и FB.
//   4. Когда осталась одна серия — это результат.
//
//  Важно: размер КАЖДОЙ серии хранится отдельно (vector<int> sizes).
//  Это позволяет корректно обрабатывать неполные серии
//  (когда n не делится нацело на размер серии).
// ============================================================

// Прочитать все числа из файла
vector<int> readAll(const string& fname) {
    vector<int> v;
    ifstream in(fname);
    int x;
    while (in >> x) v.push_back(x);
    return v;
}

// Записать вектор в файл (перезаписывая)
void writeAll(const string& fname, const vector<int>& v) {
    ofstream out(fname, ios::trunc);
    for (int x : v) out << x << "\n";
}

// Слить две серии из потоков in1/in2 в поток out.
// len1, len2 — РЕАЛЬНОЕ число элементов в каждой серии.
void mergeSeries(ifstream& in1, ifstream& in2, ofstream& out,
                 int len1, int len2) {
    int a = 0, b = 0;
    bool hasA = (len1 > 0) && (bool)(in1 >> a);
    bool hasB = (len2 > 0) && (bool)(in2 >> b);

    while (len1 > 0 || len2 > 0) {
        if (len1 > 0 && hasA && (len2 == 0 || !hasB || a <= b)) {
            out << a << "\n";
            --len1;
            hasA = (len1 > 0) && (bool)(in1 >> a);
        } else if (len2 > 0 && hasB) {
            out << b << "\n";
            --len2;
            hasB = (len2 > 0) && (bool)(in2 >> b);
        } else {
            break;
        }
    }
}

// Внешняя многофазная сортировка
void externalMultiPhaseSort(const string& inputFile,
                            const string& outputFile) {
    vector<int> data = readAll(inputFile);
    if (data.empty()) { writeAll(outputFile, {}); return; }

    // 1. Разбиваем на серии и сортируем каждую в памяти.
    //    SERIES_SIZE = n/4, но не меньше 2 (для наглядности на малых n).
    int SERIES_SIZE = max(2, (int)data.size() / 4);

    vector<vector<int>> series;
    for (int i = 0; i < (int)data.size(); i += SERIES_SIZE) {
        int hi = min((int)data.size(), i + SERIES_SIZE);
        vector<int> s(data.begin() + i, data.begin() + hi);
        sort(s.begin(), s.end());
        series.push_back(s);
    }

    // 2. Раскладываем серии поочерёдно по FA и FB.
    //    sizesA/sizesB — реальные размеры каждой серии в файле.
    const string FA = "__fa.tmp", FB = "__fb.tmp", FC = "__fc.tmp";

    vector<int> sizesA, sizesB;
    {
        ofstream fa(FA, ios::trunc), fb(FB, ios::trunc);
        for (int s = 0; s < (int)series.size(); ++s) {
            ostream& dst = (s % 2 == 0) ? (ostream&)fa : (ostream&)fb;
            for (int v : series[s]) dst << v << "\n";
            if (s % 2 == 0) sizesA.push_back((int)series[s].size());
            else            sizesB.push_back((int)series[s].size());
        }
    }

    // 3. Многофазное слияние, пока серий больше одной.
    while (sizesA.size() + sizesB.size() > 1) {
        ifstream ia(FA), ib(FB);
        ofstream oc(FC, ios::trunc);

        size_t ia_idx = 0, ib_idx = 0;
        while (ia_idx < sizesA.size() || ib_idx < sizesB.size()) {
            if (ia_idx < sizesA.size() && ib_idx < sizesB.size()) {
                mergeSeries(ia, ib, oc, sizesA[ia_idx], sizesB[ib_idx]);
                ++ia_idx; ++ib_idx;
            } else if (ia_idx < sizesA.size()) {
                mergeSeries(ia, ib, oc, sizesA[ia_idx], 0);
                ++ia_idx;
            } else {
                mergeSeries(ia, ib, oc, 0, sizesB[ib_idx]);
                ++ib_idx;
            }
        }
        ia.close(); ib.close(); oc.close();

        // Перечитываем FC и заново делим на серии.
        // Длина новой серии = 2 * SERIES_SIZE (но последняя может быть короче).
        SERIES_SIZE *= 2;

        vector<int> cData = readAll(FC);
        vector<vector<int>> newSeries;
        for (int i = 0; i < (int)cData.size(); i += SERIES_SIZE) {
            int hi = min((int)cData.size(), i + SERIES_SIZE);
            newSeries.emplace_back(cData.begin() + i, cData.begin() + hi);
        }

        // Раскладываем новые серии по FA и FB, обновляем размеры.
        sizesA.clear(); sizesB.clear();
        ofstream fa(FA, ios::trunc), fb(FB, ios::trunc);
        for (int s = 0; s < (int)newSeries.size(); ++s) {
            ostream& dst = (s % 2 == 0) ? (ostream&)fa : (ostream&)fb;
            for (int v : newSeries[s]) dst << v << "\n";
            if (s % 2 == 0) sizesA.push_back((int)newSeries[s].size());
            else            sizesB.push_back((int)newSeries[s].size());
        }
    }

    // 4. Результат — единственная оставшаяся серия.
    vector<int> result;
    if (!sizesA.empty()) result = readAll(FA);
    else                 result = readAll(FB);

    writeAll(outputFile, result);

    // Чистим временные файлы
    remove(FA.c_str());
    remove(FB.c_str());
    remove(FC.c_str());
}

// ============================================================
//                       ВСПОМОГАТЕЛЬНОЕ
// ============================================================

void printArray(const vector<int>& a) {
    for (int v : a) cout << v << " ";
    cout << endl;
}

// ============================================================
//                          MAIN
// ============================================================

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "===== Лаба №12: Внешняя многофазная сортировка =====\n";

    int n;
    cout << "Введите количество элементов: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Некорректный размер массива." << endl;
        return 0;
    }

    vector<int> a(n);
    cout << "Введите " << n << " чисел: ";
    for (int& v : a) cin >> v;

    const string inFile = "__input.txt";
    const string outFile = "__output.txt";
    writeAll(inFile, a);

    externalMultiPhaseSort(inFile, outFile);

    vector<int> result = readAll(outFile);

    cout << "\nИсходный массив:    ";
    printArray(a);
    cout << "Отсортированный:    ";
    printArray(result);

    // Самопроверка: размеры должны совпадать
    if (result.size() != a.size())
        cout << "ОШИБКА: потеряны элементы! было " << a.size()
             << ", стало " << result.size() << endl;
    else if (is_sorted(result.begin(), result.end()))
        cout << "Проверка: массив отсортирован корректно, все "
             << result.size() << " элементов на месте." << endl;
    else
        cout << "ОШИБКА: массив НЕ отсортирован!" << endl;

    remove(inFile.c_str());
    remove(outFile.c_str());

    return 0;
}