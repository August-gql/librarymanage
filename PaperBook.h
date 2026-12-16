#ifndef PAPERBOOK_H
#define PAPERBOOK_H

#include "Book.h"

class PaperBook : public Book {
private:
    std::string location;
    int pages;
    bool isHardcover;       // 是否精装

public:
    PaperBook(int id, const std::string& isbn, const std::string& title,
        const std::string& author, const std::string& publisher,
        int year, double price,
        const std::string& loc, int pages, bool isHardcover);
    ~PaperBook() override = default;

    void display() const override;
    std::string getType() const override;
    int getMaxBorrowDays() const override;
    double calcLateFee(int overdueDays) const override; // 纸质书罚款不同

    // 文件流读写使用
    const std::string& getLocation() const;
    int getPages() const;
    bool getHardcover() const;
};

#endif
