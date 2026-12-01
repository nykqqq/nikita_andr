#include <iostream>
#include <string>
#include <cctype>
#include <stdexcept>

using namespace std;

class Parser {
    string s;
    size_t pos = 0;

    void skipSpaces() {
        while (pos < s.size() && isspace((unsigned char)s[pos])) ++pos;
    }

    char peek() {
        skipSpaces();
        return pos < s.size() ? s[pos] : '\0';
    }

    // Число (целое или дробное)
    double parseNumber() {
        skipSpaces();
        size_t start = pos;
        bool hasDot = false;
        while (pos < s.size() &&
            (isdigit((unsigned char)s[pos]) || s[pos] == '.')) {
            if (s[pos] == '.') {
                if (hasDot) break;
                hasDot = true;
            }
            ++pos;
        }
        if (start == pos)
            throw runtime_error("Ожидалось число в позиции " + to_string(pos));
        return stod(s.substr(start, pos - start));
    }

    //В этой функции мы смотрим на текущий символ и выбираем один из трёх вариантов разбора:

    double parseFactor() {
        char c = peek();
        if (c == '(') {
            ++pos; // '('
            double v = parseExpr();
            if (peek() != ')')
                throw runtime_error("Не закрыта скобка");
            ++pos; // ')'
            return v;
        }
        if (c == '-') {
            ++pos;
            return -parseFactor();
        }
        if (c == '+') {
            ++pos;
            return parseFactor();
        }
        return parseNumber();
    }

    // Определение выражения по правилу { ('*' | '/')}
    double parseTerm() {
        double v = parseFactor();
        while (true) {
            char c = peek();
            if (c == '*') {
                ++pos;
                v *= parseFactor();
            }
            else if (c == '/') {
                ++pos;
                double d = parseFactor();
                if (d == 0.0)
                    throw runtime_error("Деление на ноль");
                v /= d;
            }
            else break;
        }
        return v;
    }

    // Определение выражения по правилу { ('+' | '-')}
    double parseExpr() {
        double v = parseTerm();
        while (true) {
            char c = peek();
            if (c == '+') {
                ++pos;
                v += parseTerm();
            }
            else if (c == '-') {
                ++pos;
                v -= parseTerm();
            }
            else break;
        }
        return v;
    }

public:
    explicit Parser(const string& str) : s(str) {}

    double parse() {
        double v = parseExpr();
        skipSpaces();
        if (pos >= s.size() || s[pos] != '=')
            throw runtime_error("Ожидался символ '=' в конце выражения");
        ++pos; // '='
        skipSpaces();
        if (pos != s.size())
            throw runtime_error("Лишние символы после '='");
        return v;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Введите арифметическое выражение (окончание — '='):\n";
    string line;
    getline(cin, line);

    if (line.empty()) {
        cout << "Строка не существует (пустая)" << endl;
        return 0;
    }
    if (line.back() != '=') {
        cout << "Ошибка: выражение должно заканчиваться на '='" << endl;
        return 0;
    }

    try {
        Parser p(line);
        double result = p.parse();
        //вывод: целое или дробное
        if (result == (long long)result)
            cout << "Результат: " << (long long)result << endl;
        else
            cout << "Результат: " << result << endl;
    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }

    return 0;
}