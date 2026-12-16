#include "EBook.h"
#include <iomanip>

using namespace std;

EBook::EBook(int id, const string& isbn, const string& title,
    const string& author, const string& publisher,
    int year, double price,
    const string& url, double size, const string& format)
    : Book(id, isbn, title, author, publisher, year, price),
    downloadUrl(url), fileSize(size), format(format) {
}

void EBook::display() const {
    displayBase();
    cout << "类型：电子书（" << format << "，" << fileSize << "MB）";
    displayBorrower();
    cout << endl;
}

const string& EBook::getDownloadUrl() const { return downloadUrl; }
double EBook::getFileSize() const { return fileSize; }
const string& EBook::getFormat() const { return format; }

string EBook::getType() const { return "EBook"; }
int EBook::getMaxBorrowDays() const { return 90; }

// 电子书罚款每天 0.2 
double EBook::calcLateFee(int overdueDays) const {
    if (overdueDays <= 0) return 0.0;
    return overdueDays * 0.2;
}
