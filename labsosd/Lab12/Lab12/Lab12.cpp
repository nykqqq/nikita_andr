#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>
#include <cstdio>

using namespace std;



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
// len1, len2 — сколько элементов осталось в каждой серии.
void mergeSeries(ifstream& in1, ifstream& in2, ofstream& out,
    int len1, int len2) {
    int a = 0, b = 0;
    bool hasA = (bool)(in1 >> a);
    bool hasB = (bool)(in2 >> b);

    while ((len1 > 0 || len2 > 0) && (hasA || hasB)) {
        if (len1 > 0 && hasA && (len2 == 0 || !hasB || a <= b)) {
            out << a << "\n";
            --len1;
            hasA = (bool)(in1 >> a);
        }
        else if (len2 > 0 && hasB) {
            out << b << "\n";
            --len2;
            hasB = (bool)(in2 >> b);
        }
        else {
            break;
        }
    }
}

// Внешняя многофазная сортировка
void externalMultiPhaseSort(const string& inputFile,
    const string& outputFile) {
    vector<int> data = readAll(inputFile);
    if (data.empty()) { writeAll(outputFile, {}); return; }

    
    int SERIES_SIZE = max(2, (int)data.size() / 4);

    // 2. Разбиваем на серии и сортируем каждую в памяти
    vector<vector<int>> series;
    for (int i = 0; i < (int)data.size(); i += SERIES_SIZE) {
        int hi = min((int)data.size(), i + SERIES_SIZE);
        vector<int> s(data.begin() + i, data.begin() + hi);
        sort(s.begin(), s.end());
        series.push_back(s);
    }

    // 3. Раскладываем серии поочерёдно по FA и FB
    const string FA = "__fa.tmp", FB = "__fb.tmp", FC = "__fc.tmp";
    {
        ofstream fa(FA, ios::trunc), fb(FB, ios::trunc);
        for (int s = 0; s < (int)series.size(); ++s) {
            ostream& dst = (s % 2 == 0) ? (ostream&)fa : (ostream&)fb;
            for (int v : series[s]) dst << v << "\n";
        }
    }

    int curA = ((int)series.size() + 1) / 2; // серий в FA
    int curB = (int)series.size() / 2;       // серий в FB
    int len = SERIES_SIZE;                  // текущая длина серии

    // 4 Многофазное слияние
    while (curA + curB > 1) {
        ifstream ia(FA), ib(FB);
        ofstream oc(FC, ios::trunc);

        while (curA > 0 || curB > 0) {
            if (curA > 0 && curB > 0) {
                mergeSeries(ia, ib, oc, len, len);
                --curA; --curB;
            }
            else if (curA > 0) {
                mergeSeries(ia, ib, oc, len, 0);
                --curA;
            }
            else {
                mergeSeries(ia, ib, oc, 0, len);
                --curB;
            }
        }
        ia.close(); ib.close(); oc.close();

        len *= 2; // после слияния длина серии удваивается

        // Перечитываем серии из FC и снова делим на FA и FB
        vector<int> cData = readAll(FC);
        vector<vector<int>> newSeries;
        for (int i = 0; i < (int)cData.size(); i += len) {
            int hi = min((int)cData.size(), i + len);
            newSeries.emplace_back(cData.begin() + i, cData.begin() + hi);
        }

        ofstream fa(FA, ios::trunc), fb(FB, ios::trunc);
        int na = 0, nb = 0;
        for (int s = 0; s < (int)newSeries.size(); ++s) {
            ostream& dst = (s % 2 == 0) ? (ostream&)fa : (ostream&)fb;
            for (int v : newSeries[s]) dst << v << "\n";
            ((s % 2 == 0) ? na : nb)++;
        }
        curA = na;
        curB = nb;
    }

    // 5. Результат — единственная оставшаяся серия
    vector<int> result = (curA > 0) ? readAll(FA) : readAll(FB);
    writeAll(outputFile, result);

    // Чистим временные файлы
    remove(FA.c_str());
    remove(FB.c_str());
    remove(FC.c_str());
}



void printArray(const vector<int>& a) {
    for (int v : a) cout << v << " ";
    cout << endl;
}



int main() {
    setlocale(LC_ALL, "Russian");

    cout << "===== Лаба 12: Внешняя многофазная сортировка =====\n";

    int n;
    cout << "Введите количество элементов: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Некорректный размер массива." << endl;
        return 0;
    }

    vector<int> a(n);
    cout << "Введите " << n << " чисел: ";
    for (int& v : a) cin >> v;

    // Пишем во входной файл
    const string inFile = "__input.txt";
    const string outFile = "__output.txt";
    writeAll(inFile, a);

    // Запускаем внешнюю сортировку
    externalMultiPhaseSort(inFile, outFile);

    // Читаем результат
    vector<int> result = readAll(outFile);

    cout << "\nИсходный массив:    ";
    printArray(a);
    cout << "Отсортированный:    ";
    printArray(result);

    if (is_sorted(result.begin(), result.end()))
        cout << "Проверка: массив отсортирован корректно." << endl;
    else
        cout << "ОШИБКА: массив НЕ отсортирован!" << endl;

    // Чистим за собой
    remove(inFile.c_str());
    remove(outFile.c_str());

    return 0;
}