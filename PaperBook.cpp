#include "PaperBook.h"
#include <iomanip>

using namespace std;

PaperBook::PaperBook(int id, const string& isbn, const string& title,
    const string& author, const string& publisher,
    int year, double price,
    const string& loc, int pages, bool isHardcover)
    : Book(id, isbn, title, author, publisher, year, price),
    location(loc), pages(pages), isHardcover(isHardcover) {
}

void PaperBook::display() const {
    displayBase();
    cout << "类型：纸质书[" << (isHardcover ? "精装" : "平装")
        << "，" << pages << "页]";
    displayBorrower();
    cout << endl;
}

const string& PaperBook::getLocation() const { return location; }
int PaperBook::getPages() const { return pages; }
bool PaperBook::getHardcover() const { return isHardcover; }

string PaperBook::getType() const { return "PaperBook"; }
int PaperBook::getMaxBorrowDays() const { return 30; }

// 纸质书罚款：基础 1 元/天 + 书本定价的 1%
double PaperBook::calcLateFee(int overdueDays) const {
    if (overdueDays <= 0) return 0.0;
    return overdueDays * (1.0 + price * 0.01);
}
