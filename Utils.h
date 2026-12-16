#ifndef UTILS_H
#define UTILS_H

#include <string>

void clearInput();
int  readInt(const std::string& prompt);
std::string readLine(const std::string& prompt);
double readDouble(const std::string& prompt);
// 学号/工号：必须恰好 10 位数字
bool isValidStudentId(const std::string& s);
std::string readStudentId(const std::string& prompt);
// 按终端显示宽度输出（UTF-8 中文按 2 列计算），解决中文表格错位
int  displayWidth(const std::string& s);
void printColumn(const std::string& s, int width);

#endif
