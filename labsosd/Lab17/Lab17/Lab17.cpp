#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>

using namespace std;



struct CNode {
    double data;
    CNode* next;
    CNode(double d) : data(d), next(nullptr) {}
};

class CircularList {
    CNode* head = nullptr; 
    int    sz = 0;

public:
    ~CircularList() {
        if (!head) return;
        CNode* cur = head->next;
        while (cur != head) {
            CNode* t = cur; cur = cur->next; delete t;
        }
        delete head;
    }

    int size() const { return sz; }

    // Добавление в конец 
    void pushBack(double x) {
        CNode* n = new CNode(x);
        if (!head) {
            head = n;
            head->next = head;   
        }
        else {         
            CNode* tail = head;
            while (tail->next != head) tail = tail->next;
            tail->next = n;
            n->next = head;   
        }
        ++sz;
    }

    
    bool removeValue(double x) {
        if (!head) return false;

        if (fabs(head->data - x) < 1e-12) {
            if (sz == 1) {              
                delete head;
                head = nullptr;
                sz = 0;
                return true;
            }
            CNode* tail = head;
            while (tail->next != head) tail = tail->next;
            CNode* newHead = head->next;
            tail->next = newHead;
            delete head;
            head = newHead;
            --sz;
            return true;
        } 

        CNode* prev = head;
        CNode* cur = head->next;
        while (cur != head) {
            if (fabs(cur->data - x) < 1e-12) {
                prev->next = cur->next;
                delete cur;
                --sz;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    
    void print(ostream& os) const {
        if (!head) { os << "(пусто)\n"; return; }
        CNode* cur = head;
        do {
            os << cur->data << " ";
            cur = cur->next;
        } while (cur != head);  
        os << "(кольцо)\n";
    }

    
    void sortByDistance() {
        if (!head) return;
        vector<double> vals;
        CNode* cur = head;
        do {
            vals.push_back(cur->data);
            cur = cur->next;
        } while (cur != head);

        stable_sort(vals.begin(), vals.end(), [](double a, double b) {
            return fabs(a - 5.0) < fabs(b - 5.0);
            });

        cur = head;
        size_t i = 0;
        do {
            cur->data = vals[i++];
            cur = cur->next;
        } while (cur != head);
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
    CircularList list;

    cout << "===== Лаба 17: Циклический список =====\n";
    cout << "Введите числа :\n";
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
            list.print(cout);
        }
    }

    cout << "\nИтоговый список: ";
    list.print(cout);
    return 0;
}
