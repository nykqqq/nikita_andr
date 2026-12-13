#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <sstream>

using namespace std;


struct Node {
    double data;
    Node* next;
    Node(double d) : data(d), next(nullptr) {}
};

class SinglyList {
    Node* head = nullptr;
    Node* tail = nullptr;

public:
    ~SinglyList() {
        while (head) { Node* t = head; head = head->next; delete t; }
    }

    // Добавление в конец
    void pushBack(double x) {
        Node* n = new Node(x);
        if (!head) { head = tail = n; }
        else { tail->next = n; tail = n; }
    }

    // Удаление первого вхождения значения x. Возвращает true, если удалили.
    bool removeValue(double x) {
        Node* cur = head;
        Node* prev = nullptr;
        while (cur) {
            if (fabs(cur->data - x) < 1e-12) {  
                if (prev) prev->next = cur->next;
                else      head = cur->next;
                if (cur == tail) tail = prev;
                delete cur;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    // Вывод списка в поток
    void print(ostream& os) const {
        for (Node* cur = head; cur; cur = cur->next)
            os << cur->data << " ";
        os << "\n";
    }

   
    void sortByDistance() {
        vector<double> vals;
        for (Node* cur = head; cur; cur = cur->next)
            vals.push_back(cur->data);
        stable_sort(vals.begin(), vals.end(), [](double a, double b) {
            return fabs(a - 5.0) < fabs(b - 5.0);
            });
        size_t i = 0;
        for (Node* cur = head; cur; cur = cur->next)
            cur->data = vals[i++];
    }

    void readFrom(istream& in) {
        string token;
        while (in >> token) {
            for (char& c : token) if (c == ',') c = '.';

            stringstream ss(token);
            double x;
            if (ss >> x) {
                char leftover;
                if (ss >> leftover) {
                    break; 
                }
                pushBack(x);
            }
            else {
                break; 
            }
        }
    }
};
int main() {
    setlocale(LC_ALL, "Russian");
    SinglyList list;

    cout << "===== Лаба 15: Односвязный список =====\n";
    cout << "Введите числа:\n";
    list.readFrom(cin);

    cout << "\nИсходный список: ";
    list.print(cout);

    while (true) {
        cout << "\n1 - добавить в конец\n"
            << "2 - удалить по значению\n"
            << "3 - отсортировать по расстоянию до 5\n"
            << "4 - вывести список\n"
            << "0 - выход\n"
            << "Выбор: ";
        int cmd;
        if (!(cin >> cmd)) break;

        if (cmd == 0) break;
        if (cmd == 1) {
            double x;
            cout << "Значение: ";
            cin >> x;
            list.pushBack(x);
        }
        else if (cmd == 2) {
            double x;
            cout << "Значение для удаления: ";
            cin >> x;
            cout << (list.removeValue(x) ? "Удалено." : "Не найдено.") << "\n";
        }
        else if (cmd == 3) {
            list.sortByDistance();
            cout << "Отсортировано.\n";
        }
        else if (cmd == 4) {
            list.print(cout);
        }
    }

    cout << "\nИтоговый список: ";
    list.print(cout);
    return 0;
}