#include "librarymanage.h"
#include "Utils.h"
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

void printMenu() {
    cout << "\n=============== 图书馆管理系统 ===============" << endl;
    cout << "  1.  查看所有图书" << endl;
    cout << "  2.  查看所有用户" << endl;
    cout << "  3.  添加图书" << endl;
    cout << "  4.  添加用户" << endl;
    cout << "  5.  删除图书" << endl;
    cout << "  6.  删除用户" << endl;
    cout << "  7.  借书（姓名+10位学号 / 书名+作者）" << endl;
    cout << "  8.  还书（姓名+10位学号 / 书名+作者）" << endl;
    cout << "  9.  查看某用户借阅的图书" << endl;
    cout << "  10. 按书名搜索" << endl;
    cout << "  11. 保存数据到文件" << endl;
    cout << "  12. 从文件导入数据" << endl;
    cout << "  0.  退出" << endl;
    cout << "===============================================" << endl;
}

int main() {
    // Windows 控制台的输入/输出都统一为 UTF-8，避免中文输入后显示乱码
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    Library lib;
    cout << "欢迎使用图书馆管理系统！" << endl;

    // 启动时自动从文件恢复上次的数据（文件流输入）
    if (!lib.loadFromFile())
        cout << "[提示] 未找到数据文件，当前以空图书馆启动。" << endl;

    int choice = -1;
    while (choice != 0) {
        printMenu();
        choice = readInt("请选择操作：");

        switch (choice) {
        case 1:  lib.showAllBooks();       break;
        case 2:  lib.showAllUsers();       break;
        case 3:  lib.addBookInteractive(); break;
        case 4:  lib.addUserInteractive(); break;
        case 5: lib.deleteBook(readInt("请输入要删除的图书编号：")); break;
        case 6: lib.deleteUserByStudentId(readStudentId("请输入要删除的学号/工号（10 位数字）：")); break;
        case 7: lib.borrowBookInteractive();  break;
        case 8: lib.returnBookInteractive();  break;
        case 9: lib.showUserBorrowedByStudentId(readStudentId("请输入学号/工号（10 位数字）：")); break;
        case 10: lib.searchByTitle(readLine("请输入书名关键词：")); break;
        case 11: lib.saveToFile(); break;
        case 12: {
            string name = readLine("请输入要导入的数据文件名（直接回车使用 library_data.txt）：");
            if (name.empty()) name = "library_data.txt";
            if (!lib.loadFromFile(name))
                cout << "[错误] 未找到可导入的数据文件：" << name << endl;
            break;
        }
        case 0:
            lib.saveToFile();   // 退出时自动保存（文件流输出）
            cout << "再见！" << endl;
            break;
        default: cout << "[错误] 无效选择，请重新输入。" << endl; break;
        }
    }
    return 0;
}
