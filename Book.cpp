#include "Book.h"
#include "User.h"
#include "Utils.h"
#include <iomanip>
#include <ctime>

using namespace std;

Book::Book(int id, const string& isbn, const string& title,
    const string& author, const string& publisher,
    int year, double price)
    : id(id), isbn(isbn), title(title), author(author),
    publisher(publisher), publishYear(year), price(price),
    isBorrowed(false), borrower(nullptr), borrowCount(0), borrowDate(0) {
}

Book::~Book() {}

int Book::getId() const { return id; }
string Book::getIsbn() const { return isbn; }
string Book::getTitle() const { return title; }
string Book::getAuthor() const { return author; }
string Book::getPublisher() const { return publisher; }
int Book::getPublishYear() const { return publishYear; }
double Book::getPrice() const { return price; }
bool Book::getBorrowedStatus() const { return isBorrowed; }
User* Book::getBorrower() const { return borrower; }
int Book::getBorrowerId() const { return borrower ? borrower->getId() : -1; }//没找到则返回-1即空指针
int Book::getBorrowCount() const { return borrowCount; }
long long Book::getBorrowDate() const { return borrowDate; }

void Book::borrowTo(User& user, long long date) {
    isBorrowed = true;
    borrower = &user;                 // Book和User 的对象关联保证不传空
    borrowDate = date == 0 ? static_cast<long long>(time(nullptr)) : date;
}

void Book::returnFrom() {
    isBorrowed = false;
    borrower = nullptr;// 解除关联
    borrowDate = 0;
}

void Book::addBorrowCount() {
    borrowCount++;
}

void Book::displayBase() const {
    // setw 按字节数填充，中文会错位；改用按显示宽度对齐
    printColumn(to_string(id), 5);
    printColumn(title, 24);
    printColumn(author, 18);
    printColumn(isBorrowed ? "已借出" : "可借阅", 10);
    printColumn(to_string(borrowCount), 6);
}

void Book::displayBorrower() const {
    if (!isBorrowed) return;
    cout << "（借阅者：";
    if (borrower)
        cout << borrower->getName() << "，学号/工号：" << borrower->getStudentId();
    else
        cout << "未知";
    cout << "）";
}

void Book::display() const {
    displayBase();
	cout << "类型：" << (getType() == "EBook" ? "电子书" : "纸质书");//多态的展现
    displayBorrower();
    cout << endl;
}

int Book::getMaxBorrowDays() const { return 30; }

// 基类默认罚款规则：每天 0.5 元
double Book::calcLateFee(int overdueDays) const {
    if (overdueDays <= 0) return 0.0;
    return overdueDays * 0.5;
}
