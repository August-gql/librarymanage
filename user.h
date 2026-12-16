#ifndef USER_H
#define USER_H

#include <string>
#include <vector>

// 前向声明
class Book;

class User {
protected:
    int id;                          // 系统内部编号
    std::string name;
    std::string studentId;           // 学号/工号：固定 10 位数字
    std::string department;          // 院系/专业
    double unpaidFine;               // 累计未缴罚款（元）
    std::vector<Book*> borrowedBooks; // 已借图书对象：User -> Book 关联

public:
    User(int id, const std::string& name,
         const std::string& studentId = "",
         const std::string& department = "",
         double unpaidFine = 0.0);
    virtual ~User();//虚析构：用 User* 删除 Student/Teacher 时能正确释放

    int getId() const;
    std::string getName() const;
    std::string getStudentId() const;
    std::string getDepartment() const;
    double getUnpaidFine() const;
    const std::vector<Book*>& getBorrowedBooks() const;

    // 与 Book 建立/解除对象关联
    void attachBorrowedBook(Book* book);
    void detachBorrowedBook(Book* book);
    void addFine(double amount);      // 还书产生超期罚款时累计

    // 与 Book 协作：借阅资格、可借天数直接依赖 Book 的多态接口
    bool canBorrowMore() const;
    int getAllowedDays(const Book& book) const;

    virtual int getMaxBorrowCount() const = 0;
    virtual std::string getType() const = 0;
    virtual double getBorrowDayMultiplier() const;
    virtual void display() const;
};

#endif
