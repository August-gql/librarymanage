#ifndef LIBRARY_H
#define LIBRARY_H

#include <vector>
#include <memory>
#include <string>
#include "Book.h"
#include "User.h"

class Library {
private:
    std::vector<std::unique_ptr<Book>> books;
    std::vector<std::unique_ptr<User>> users;

    Book* findBook(int bookId);
    User* findUser(int userId);
    User* findUserByStudentId(const std::string& sid);
    int nextUserId() const;   // 新用户的内部编号：当前最大 id + 1
    // 按"书名 + 作者"查找候选图书
    std::vector<Book*> findBooksByTitleAuthor(const std::string& title,
                                              const std::string& author) const;
    // 校验"姓名 + 10 位学号/工号"是否匹配
    User* verifyUser(const std::string& sid, const std::string& name);

public:
    Library();
    ~Library();

    void addBookInteractive();
    void addUserInteractive();
    bool deleteBook(int bookId);
    bool deleteUser(int userId);
    bool deleteUserByStudentId(const std::string& sid);
    void showAllBooks() const;
    void showAllUsers() const;
    void showUserBorrowed(int userId) const;
    void showUserBorrowedByStudentId(const std::string& sid) const;
    void searchByTitle(const std::string& keyword) const;

    // 借还书以 Book 与 User 对象为参数：两个类通过指针双向关联并协作完成办理，
    // 不再是各自记一个 int 编号（Book 认识借阅者，User 认识已借的图书）。
    bool borrowBook(User& user, Book& book);
    bool returnBook(User& user, Book& book);
    // 新交互：按姓名+学号/工号、书名+作者办理，符合日常使用习惯
    void borrowBookInteractive();
    void returnBookInteractive();

    // 文件输入输出流：持久化时写编号，加载完成后重连对象关联
    // verbose=false 用于每次数据变更后静默自动保存
    bool saveToFile(const std::string& filename = "library_data.txt", bool verbose = true) const;
    bool loadFromFile(const std::string& filename = "library_data.txt");
};

#endif
