#ifndef EBOOK_H
#define EBOOK_H

#include "Book.h"

class EBook : public Book {
private:
    std::string downloadUrl;
    double fileSize;
    std::string format;     // 增加文件格式 

public:
    EBook(int id, const std::string& isbn, const std::string& title,
        const std::string& author, const std::string& publisher,
        int year, double price,
        const std::string& url, double size, const std::string& format);
    ~EBook() override = default;

	void display() const override;//override检测是否正确重写了基类的虚函数
    std::string getType() const override;
    int getMaxBorrowDays() const override;
    double calcLateFee(int overdueDays) const override; // 电子书罚款不同

    // 文件流读写使用
    const std::string& getDownloadUrl() const;
    double getFileSize() const;
    const std::string& getFormat() const;
};

#endif