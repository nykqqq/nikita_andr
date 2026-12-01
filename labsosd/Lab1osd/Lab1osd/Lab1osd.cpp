#include <iostream>
#include <string>
#include <stack>
#include <set>

using namespace std;

// Проверка: является ли символ скобкой
bool isBracket(char c) {
    return c == '(' || c == ')' ||
        c == '[' || c == ']' ||
        c == '{' || c == '}';
}

// Возвращает true, если c — открывающая скобка
bool isOpen(char c) {
    return c == '(' || c == '[' || c == '{';
}

// Проверяет, что пара скобок согласована
bool isMatch(char open, char close) {
    return (open == '(' && close == ')') ||
        (open == '[' && close == ']') ||
        (open == '{' && close == '}');
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Введите строку со скобками: ";
    string s;
    getline(cin, s);

    // Проверка: строка не пустая
    if (s.empty()) {
        cout << "Строка не существует (пустая)" << endl;
        return 0;
    }

    // Проверка: в строке только скобки
    bool onlyBrackets = true;
    for (char c : s) {
        if (!isBracket(c)) { onlyBrackets = false; break; }
    }
    if (!onlyBrackets) {
        cout << "Строка не существует (содержит посторонние символы)" << endl;
        return 0;
    }

    stack<char> st;
    bool correct = true;
    for (char c : s) {
        if (isOpen(c)) {
            st.push(c);
        }
        else { // закрывающая
            if (st.empty() || !isMatch(st.top(), c)) {
                correct = false;
                break;
            }
            st.pop();
        }
    }

    if (correct && st.empty())
        cout << "Строка существует" << endl;
    else
        cout << "Строка не существует" << endl;

    return 0;
}