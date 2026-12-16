#include "User.h"
#include "Book.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <sstream>

using namespace std;

User::User(int id, const string& name, const string& studentId,
           const string& department, double unpaidFine)
    : id(id), name(name), studentId(studentId),
      department(department), unpaidFine(unpaidFine) {}
User::~User() {}

int User::getId() const { return id; }
string User::getName() const { return name; }
string User::getStudentId() const { return studentId; }
string User::getDepartment() const { return department; }
double User::getUnpaidFine() const { return unpaidFine; }
const vector<Book*>& User::getBorrowedBooks() const { return borrowedBooks; }

void User::attachBorrowedBook(Book* book) {
    if (book) borrowedBooks.push_back(book);   // 建立 User -> Book 关联
}

void User::detachBorrowedBook(Book* book) {
    borrowedBooks.erase(
        remove(borrowedBooks.begin(), borrowedBooks.end(), book),
        borrowedBooks.end());
}

void User::addFine(double amount) {
    if (amount > 0) unpaidFine += amount;
}

bool User::canBorrowMore() const {
    return (int)borrowedBooks.size() < getMaxBorrowCount();
}

int User::getAllowedDays(const Book& book) const {
    // 直接通过 Book 的多态接口计算，体现两个类之间的协作（组合多态）
    return (int)(book.getMaxBorrowDays() * getBorrowDayMultiplier());
}

double User::getBorrowDayMultiplier() const { return 1.0; }

void User::display() const {
    ostringstream fineText;
    fineText << fixed << setprecision(2) << unpaidFine;
    cout << "学号/工号：" << studentId
        << " | 姓名：" << name
        << " | 院系/专业：" << (department.empty() ? "未填写" : department)
        << " | 类型：" << (getType() == "Teacher" ? "教师" : "学生")
        << " | 已借：" << borrowedBooks.size()
        << "/" << getMaxBorrowCount() << " 本"
        << " | 累计未缴罚款：" << fineText.str() << " 元" << endl;
}
