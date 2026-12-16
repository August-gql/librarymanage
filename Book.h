#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>

// 前向声明：Book 直接关联借阅者 User 对象，避免与 User.h 循环包含
class User;

class Book {
protected:
    int id;                 // 系统内部编号
    std::string isbn;       // 国际标准书号
    std::string title;      // 书名
    std::string author;     // 作者
    std::string publisher;  // 出版社
    int publishYear;        // 出版年份
    double price;           // 图书定价（用于计算超期罚款）
    bool isBorrowed;        // 是否借出
    User* borrower;         // 借阅者对象（未借出为 nullptr）：Book -> User 关联
    int borrowCount;        // 被借阅次数
    long long borrowDate;   // 借出日期.0 表示未借出

    // 供基类与派生类 display() 复用，保证列宽一致
    void displayBase() const;
    // 直接通过 borrower 对象输出借阅者姓名与学号/工号
    void displayBorrower() const;

public:
    Book(int id, const std::string& isbn, const std::string& title,
        const std::string& author, const std::string& publisher,
        int year, double price);
    virtual ~Book();

    // 基础 Getters
    int getId() const;
    std::string getIsbn() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getPublisher() const;
    int getPublishYear() const;
    double getPrice() const;
    bool getBorrowedStatus() const;
    bool isAvailable() const { return !isBorrowed; }
    User* getBorrower() const;          // 关联的借阅者对象
    int getBorrowerId() const;           // 持久化用：从 borrower 对象取编号
    int getBorrowCount() const;
    long long getBorrowDate() const;

    // 与 User 协作：借出时建立关联，归还时解除关联
    // date=0 表示使用当前时间；次数由调用方显式 addBorrowCount()
    void borrowTo(User& user, long long date = 0);
    void returnFrom();
    void addBorrowCount();  // 借阅次数 +1

    // 多态接口
	virtual void display() const;//各书显示信息不同，派生类重写
    virtual std::string getType() const = 0;
    virtual int getMaxBorrowDays() const;

    // 计算超期罚款（电子书和纸质书的罚款规则不同）
    virtual double calcLateFee(int overdueDays) const;
};

#endif
