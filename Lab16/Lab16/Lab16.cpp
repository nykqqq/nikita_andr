#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>

using namespace std;



struct DNode {
    double data;
    DNode* prev;
    DNode* next;
    DNode(double d) : data(d), prev(nullptr), next(nullptr) {}
};

class DoublyList {
    DNode* head = nullptr;
    DNode* tail = nullptr;

public:
    ~DoublyList() {
        while (head) { DNode* t = head; head = head->next; delete t; }
    }

    // Добавление в конец
    void pushBack(double x) {
        DNode* n = new DNode(x);
        if (!head) { head = tail = n; }
        else { n->prev = tail; tail->next = n; tail = n; }
    }

    // Удаление первого вхождения
    bool removeValue(double x) {
        for (DNode* cur = head; cur; cur = cur->next) {
            if (fabs(cur->data - x) < 1e-12) {
                if (cur->prev) cur->prev->next = cur->next;
                else           head = cur->next;
                if (cur->next) cur->next->prev = cur->prev;
                else           tail = cur->prev;
                delete cur;
                return true;
            }
        }
        return false;
    }

    // Вывод в прямом порядке
    void print(ostream& os) const {
        for (DNode* cur = head; cur; cur = cur->next)
            os << cur->data << " ";
        os << "\n";
    }

    // Вывод в обратном порядке
    void printReverse(ostream& os) const {
        for (DNode* cur = tail; cur; cur = cur->prev)
            os << cur->data << " ";
        os << "\n";
    }

    
    void sortByDistance() {
        vector<double> vals;
        for (DNode* cur = head; cur; cur = cur->next)
            vals.push_back(cur->data);
        stable_sort(vals.begin(), vals.end(), [](double a, double b) {
            return fabs(a - 5.0) < fabs(b - 5.0);
            });
        size_t i = 0;
        for (DNode* cur = head; cur; cur = cur->next)
            cur->data = vals[i++];
    }

    void readFrom(istream& in) {
        string token;
        while (in >> token) {
            for (char& c : token) if (c == ',') c = '.';
            try {
                size_t pos;
                double x = stod(token, &pos);
                if (pos != token.size()) break;
                pushBack(x);
            }
            catch (...) { break; }
        }
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    DoublyList list;

    cout << "===== Лаба 16: Двусвязный список =====\n";
    cout << "Введите числа:\n";
    list.readFrom(cin);

    cout << "\nИсходный список (прямой порядок):  ";
    list.print(cout);
    cout << "Исходный список (обратный порядок): ";
    list.printReverse(cout);

    while (true) {
        cout << "\n1 - добавить в конец\n"
            << "2 - удалить по значению\n"
            << "3 - отсортировать по расстоянию до 5\n"
            << "4 - вывести (прямо / обратно)\n"
            << "0 - выход\n"
            << "Выбор: ";
        int cmd;
        if (!(cin >> cmd)) break;

        if (cmd == 0) break;
        if (cmd == 1) {
            double x; cout << "Значение: "; cin >> x;
            list.pushBack(x);
        }
        else if (cmd == 2) {
            double x; cout << "Значение для удаления: "; cin >> x;
            cout << (list.removeValue(x) ? "Удалено." : "Не найдено.") << "\n";
        }
        else if (cmd == 3) {
            list.sortByDistance();
            cout << "Отсортировано.\n";
        }
        else if (cmd == 4) {
            cout << "Прямо:    "; list.print(cout);
            cout << "Обратно:  "; list.printReverse(cout);
        }
    }

    cout << "\nИтоговый список: ";
    list.print(cout);
    return 0;
}