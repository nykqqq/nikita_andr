#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <list>
#include <cctype>

using namespace std;



const int BUCKETS = 101;   // число корзин

struct Entry {
    string key;
    int    count;
};

unsigned long long hashString(const string& s) {
    unsigned long long h = 0;
    for (unsigned char c : s)
        h = h * 31 + c;
    return h;
}

class HashTableChains {
    vector<list<Entry>> buckets;

public:
    HashTableChains() : buckets(BUCKETS) {}


    void insert(const string& word) {
        size_t idx = hashString(word) % BUCKETS;
        for (auto& e : buckets[idx]) {
            if (e.key == word) { ++e.count; return; }
        }
        buckets[idx].push_back({ word, 1 });
    }

    // Вывод таблицы в файл
    void dump(ofstream& out) const {
        out << "===== ХЕШ-ТАБЛИЦА СО СПИСКАМИ (BUCKETS = "
            << BUCKETS << ") =====\n";
        for (int i = 0; i < BUCKETS; ++i) {
            out << "[" << i << "]";
            if (buckets[i].empty()) {
                out << " (пусто)\n";
            }
            else {
                out << "\n";
                for (const auto& e : buckets[i])
                    out << "    " << e.key << " : " << e.count << "\n";
            }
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

    cout << "===== Лаба №14: Хеш-таблица со списками =====\n";
    cout << "Введите имя входного файла: ";
    string inFile;
    cin >> inFile;

    cout << "Введите имя выходного файла: ";
    string outFile;
    cin >> outFile;

    vector<string> words = readWords(inFile);
    cout << "Прочитано слов: " << words.size() << endl;

    HashTableChains ht;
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