#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;



const int CAPACITY = 101;   // размер таблицы 

struct Slot {
    string key;             // слово
    int    count = 0;       // сколько раз встретилось
    bool   used = false;   // занята ли ячейка
};

// Полиномиальный хеш строки
unsigned long long hashString(const string& s) {
    unsigned long long h = 0;
    for (unsigned char c : s)
        h = h * 31 + c;
    return h;
}

class HashTableOpen {
    vector<Slot> table;

public:
    HashTableOpen() : table(CAPACITY) {}

    
    void insert(const string& word) {
        size_t idx = hashString(word) % CAPACITY;
        int probes = 0;

        while (probes < CAPACITY) {
            if (!table[idx].used) {          
                table[idx].used = true;
                table[idx].key = word;
                table[idx].count = 1;
                return;
            }
            if (table[idx].key == word) {    
                ++table[idx].count;
                return;
            }
            idx = (idx + 1) % CAPACITY;      
            ++probes;
        }
        
    }

    // Вывод таблицы в файл
    void dump(ofstream& out) const {
        out << "===== ХЕШ-ТАБЛИЦА С НАЛОЖЕНИЕМ (CAPACITY = "
            << CAPACITY << ") =====\n";
        out << "Индекс | Слово                | Частота\n";
        out << "-------|----------------------|--------\n";
        for (int i = 0; i < CAPACITY; ++i) {
            out << "  " << i << "\t| ";
            if (table[i].used) {
                out << table[i].key;
                for (size_t k = table[i].key.size(); k < 20; ++k) out << ' ';
                out << " | " << table[i].count;
            }
            else {
                out << "(пусто)              | -";
            }
            out << "\n";
        }
    }
};

vector<string> readWords(const string& fname) {
    ifstream in(fname);
    if (!in) {
        cerr << "Не удалось открыть файл: " << fname << endl;
        exit(1);
    }
    vector<string> words;
    string cur;
    char c;
    while (in.get(c)) {
        unsigned char uc = (unsigned char)c;
        if (isalpha(uc) || uc >= 128) {
            cur += (char)tolower(uc);
        }
        else {
            if (!cur.empty()) { words.push_back(cur); cur.clear(); }
        }
    }
    if (!cur.empty()) words.push_back(cur);
    return words;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "===== Лаба №13: Хеш-таблица с наложением =====\n";
    cout << "Введите имя входного файла: ";
    string inFile;
    cin >> inFile;

    cout << "Введите имя выходного файла: ";
    string outFile;
    cin >> outFile;

    vector<string> words = readWords(inFile);
    cout << "Прочитано слов: " << words.size() << endl;

    HashTableOpen ht;
    for (const string& w : words)
        ht.insert(w);

    ofstream out(outFile);
    if (!out) {
        cerr << "Не удалось создать файл: " << outFile << endl;
        return 1;
    }
    ht.dump(out);

    cout << "Таблица записана в файл: " << outFile << endl;
    return 0;
}