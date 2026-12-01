#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>

using namespace std;


//СОРТИРОВКИ

// 4 Прочесывание (Comb Sort)
void combSort(vector<int>& a) {
    int n = a.size();
    int gap = n;
    bool swapped = true;
    while (gap > 1 || swapped) {
        gap = max(1, (int)(gap / 1.3));
        swapped = false;
        for (int i = 0; i + gap < n; ++i) {
            if (a[i] > a[i + gap]) {
                swap(a[i], a[i + gap]);
                swapped = true;
            }
        }
    }
}

// 5 Вставками
void insertionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 1; i < n; ++i) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = key;
    }
}

// 6 Выбором
void selectionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[minIdx]) minIdx = j;
        if (minIdx != i) swap(a[i], a[minIdx]);
    }
}

// 7 Шелла
void shellSort(vector<int>& a) {
    int n = a.size();
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; ++i) {
            int key = a[i];
            int j = i;
            while (j >= gap && a[j - gap] > key) {
                a[j] = a[j - gap];
                j -= gap;
            }
            a[j] = key;
        }
    }
}

// 8 Поразрядная (LSD, с поддержкой отрицательных)
void radixSort(vector<int>& a) {
    if (a.empty()) return;

    vector<long long> neg, pos;
    for (int v : a) (v < 0 ? neg : pos).push_back(llabs(v));

    auto lsd = [](vector<long long>& arr) {
        if (arr.empty()) return;
        long long mx = *max_element(arr.begin(), arr.end());
        for (long long exp = 1; mx / exp > 0; exp *= 10) {
            vector<vector<long long>> bucket(10);
            for (long long v : arr) bucket[(v / exp) % 10].push_back(v);
            size_t idx = 0;
            for (auto& b : bucket)
                for (long long v : b) arr[idx++] = v;
        }
        };

    lsd(pos);
    lsd(neg);

    a.clear();
    for (int i = (int)neg.size() - 1; i >= 0; --i) a.push_back((int)(-neg[i]));
    for (long long v : pos) a.push_back((int)v);
}

// 9 Пирамидальная (Heap Sort)
void siftDown(vector<int>& a, int n, int i) {
    while (true) {
        int largest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        if (l < n && a[l] > a[largest]) largest = l;
        if (r < n && a[r] > a[largest]) largest = r;
        if (largest == i) break;
        swap(a[i], a[largest]);
        i = largest;
    }
}

void heapSort(vector<int>& a) {
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; --i)
        siftDown(a, n, i);
    for (int i = n - 1; i > 0; --i) {
        swap(a[0], a[i]);
        siftDown(a, i, 0);
    }
}

// 10 Слиянием (Merge Sort)
void mergeSortRec(vector<int>& a, vector<int>& buf, int lo, int hi) {
    if (hi - lo <= 1) return;
    int mid = (lo + hi) / 2;
    mergeSortRec(a, buf, lo, mid);
    mergeSortRec(a, buf, mid, hi);

    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi)
        buf[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i < mid) buf[k++] = a[i++];
    while (j < hi)  buf[k++] = a[j++];
    for (int t = lo; t < hi; ++t) a[t] = buf[t];
}

void mergeSort(vector<int>& a) {
    vector<int> buf(a.size());
    mergeSortRec(a, buf, 0, (int)a.size());
}

// 11 Быстрая (Quick Sort)
int partitionQS(vector<int>& a, int lo, int hi) {
    int pivot = a[(lo + hi) / 2];
    int i = lo, j = hi;
    while (i <= j) {
        while (a[i] < pivot) ++i;
        while (a[j] > pivot) --j;
        if (i <= j) {
            swap(a[i], a[j]);
            ++i;
            --j;
        }
    }
    return i;
}

void quickSortRec(vector<int>& a, int lo, int hi) {
    if (lo >= hi) return;
    int p = partitionQS(a, lo, hi);
    quickSortRec(a, lo, p - 1);
    quickSortRec(a, p, hi);
}

void quickSort(vector<int>& a) {
    if (!a.empty()) quickSortRec(a, 0, (int)a.size() - 1);
}




void printArray(const vector<int>& a) {
    for (int v : a) cout << v << " ";
    cout << endl;
}


int main() {
    setlocale(LC_ALL, "Russian");

    cout << "===== Лабы 4-11: Методы сортировки =====\n";
    cout << " 4  - Прочесывание\n";
    cout << " 5  - Вставками\n";
    cout << " 6  - Выбором\n";
    cout << " 7  - Шелла\n";
    cout << " 8  - Поразрядная\n";
    cout << " 9  - Пирамидальная (Heap Sort)\n";
    cout << "10  - Слиянием (Merge Sort)\n";
    cout << "11  - Быстрая (Quick Sort)\n";
    cout << " 0  - Выход\n";

    while (true) {
        cout << "\nВыберите метод (0-11): ";
        int choice;
        if (!(cin >> choice)) break;

        if (choice == 0) {
            cout << "До свидания!" << endl;
            break;
        }

        if (choice < 4 || choice > 11) {
            cout << "Нет такого метода. Попробуйте снова." << endl;
            continue;
        }

        int n;
        cout << "Введите количество элементов: ";
        cin >> n;
        if (n <= 0) {
            cout << "Некорректный размер массива." << endl;
            continue;
        }

        vector<int> a(n);
        cout << "Введите " << n << " чисел: ";
        for (int& v : a) cin >> v;

        vector<int> original = a;

        switch (choice) {
        case 4:  combSort(a);      break;
        case 5:  insertionSort(a); break;
        case 6:  selectionSort(a); break;
        case 7:  shellSort(a);     break;
        case 8:  radixSort(a);     break;
        case 9:  heapSort(a);      break;
        case 10: mergeSort(a);     break;
        case 11: quickSort(a);     break;
        }

        cout << "Исходный массив:    ";
        printArray(original);
        cout << "Отсортированный:    ";
        printArray(a);

        if (is_sorted(a.begin(), a.end()))
            cout << "Проверка: массив отсортирован корректно." << endl;
        else
            cout << "ОШИБКА: массив НЕ отсортирован!" << endl;
    }

    return 0;
}