#include "Utils.h"
#include <iostream>
#include <limits>
//输入处理
using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        cout << "[错误] 输入无效，请输入整数。" << endl;
        clearInput();
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        cout << "[错误] 输入无效，请输入数字。" << endl;
        clearInput();
    }
}

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

bool isValidStudentId(const string& s) {
    if (s.size() != 10) return false;
    for (char c : s)
        if (c < '0' || c > '9') return false;
    return true;
}

string readStudentId(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        if (isValidStudentId(value)) return value;
        cout << "[错误] 学号/工号必须是恰好 10 位数字，请重新输入。" << endl;
    }
}

// UTF-8 下：ASCII 占 1 列，2 字节字符占 1 列，3/4 字节（中文等）占 2 列
int displayWidth(const string& s) {
    int width = 0;
    for (size_t i = 0; i < s.size(); ) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c < 0x80) { width += 1; i += 1; }
        else if ((c & 0xE0) == 0xC0) { width += 1; i += 2; }
        else if ((c & 0xF0) == 0xE0) { width += 2; i += 3; }
        else if ((c & 0xF8) == 0xF0) { width += 2; i += 4; }
        else { width += 1; i += 1; }
    }
    return width;
}

void printColumn(const string& s, int width) {
    cout << s;
    int padding = width - displayWidth(s);
    if (padding > 0) cout << string(padding, ' ');
}
