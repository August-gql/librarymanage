#include "librarymanage.h"
#include "EBook.h"
#include "PaperBook.h"
#include "Student.h"
#include "Teacher.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <ctime>
#include <algorithm>

using namespace std;

namespace {
    // 英文转小写，中文 UTF-8 字节保持不变（不影响中文子串匹配）
    string toLower(string s) {
        for (char& c : s)
            if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
        return s;
    }

    bool containsIgnoreCase(const string& text, const string& keyword) {
        return toLower(text).find(toLower(keyword)) != string::npos;
    }

    // 候选只有一本时直接返回；多本时列出让用户选择
    Book* pickBook(const vector<Book*>& candidates) {
        if (candidates.empty()) return nullptr;
        if (candidates.size() == 1) return candidates[0];

        cout << "[提示] 找到 " << candidates.size() << " 本匹配的图书，请选择：" << endl;
        for (size_t i = 0; i < candidates.size(); ++i) {
            cout << "  " << i + 1 << ". [" << candidates[i]->getId() << "] 《"
                 << candidates[i]->getTitle() << "》 "
                 << candidates[i]->getAuthor()
                 << "（" << (candidates[i]->getType() == "EBook" ? "电子书" : "纸质书")
                 << "，" << (candidates[i]->getBorrowedStatus() ? "已借出" : "可借阅")
                 << "）" << endl;
        }
        int idx = readInt("请输入序号：");
        if (idx < 1 || idx > (int)candidates.size()) {
            cout << "[错误] 序号无效，操作已取消。" << endl;
            return nullptr;
        }
        return candidates[idx - 1];
    }

    // 文件加载后按内部编号从临时容器里找对象，用于重连关联
    User* findUserIn(const vector<unique_ptr<User>>& pool, int id) {
        for (const auto& u : pool)
            if (u->getId() == id) return u.get();
        return nullptr;
    }
    Book* findBookIn(const vector<unique_ptr<Book>>& pool, int id) {
        for (const auto& b : pool)
            if (b->getId() == id) return b.get();
        return nullptr;
    }
}

Library::Library() {}
Library::~Library() {}

Book* Library::findBook(int bookId) {
    for (auto& b : books)
        if (b->getId() == bookId) return b.get();
    return nullptr;
}

User* Library::findUser(int userId) {
    for (auto& u : users)
        if (u->getId() == userId) return u.get();
    return nullptr;
}

User* Library::findUserByStudentId(const string& sid) {
    for (auto& u : users)
        if (u->getStudentId() == sid) return u.get();
    return nullptr;
}

int Library::nextUserId() const {
    int maxId = 0;
    for (const auto& u : users)
        if (u->getId() > maxId) maxId = u->getId();
    return maxId + 1;
}

void Library::addBookInteractive() {
    int id = readInt("请输入图书编号：");
    if (findBook(id)) {
        cout << "[错误] 该图书编号已存在！" << endl;
        return;
    }
    string isbn = readLine("请输入 ISBN：");
    string title = readLine("请输入书名：");
    string author = readLine("请输入作者：");
    string publisher = readLine("请输入出版社：");
    int year = readInt("请输入出版年份：");
    double price = readDouble("请输入定价（如 59.9）：");

    cout << "请选择图书类型：" << endl;
    cout << "  1. 纸质书" << endl;
    cout << "  2. 电子书" << endl;
    int type = readInt("请选择：");

    if (type == 1) {
        string loc = readLine("请输入馆藏位置（如 A-3 书架）：");
        int pages = readInt("请输入页数：");
        int hardcoverChoice = readInt("是否精装？（1=是，0=否）：");
        bool isHardcover = (hardcoverChoice == 1);

        books.push_back(std::move(make_unique<PaperBook>(
            id, isbn, title, author, publisher, year, price, loc, pages, isHardcover)));
        cout << "[成功] 纸质书添加完成。" << endl;
        saveToFile("library_data.txt", false);   // 数据变更后立即持久化
    }
    else if (type == 2) {
        string url = readLine("请输入下载地址：");
        double size = readDouble("请输入文件大小（MB）：");
        string format = readLine("请输入格式（如 PDF、EPUB）：");

        books.push_back(std::move(make_unique<EBook>(
            id, isbn, title, author, publisher, year, price, url, size, format)));
        cout << "[成功] 电子书添加完成。" << endl;
        saveToFile("library_data.txt", false);
    }
    else {
        cout << "[错误] 未知图书类型，操作已取消。" << endl;
    }
}

void Library::addUserInteractive() {
    // 学号/工号是 10 位数字，单独校验并保证唯一；内部编号由系统自动生成
    string sid = readStudentId("请输入学号/工号（10 位数字）：");
    if (findUserByStudentId(sid)) {
        cout << "[错误] 该学号/工号已存在！" << endl;
        return;
    }
    string name = readLine("请输入姓名：");
    string dept = readLine("请输入院系/专业：");

    cout << "请选择用户类型：" << endl;
    cout << "  1. 学生" << endl;
    cout << "  2. 教师" << endl;
    int type = readInt("请选择：");
    int id = nextUserId();

    if (type == 1) {
        users.push_back(std::move(make_unique<Student>(id, name, sid, dept)));
        cout << "[成功] 学生添加完成（学号/工号：" << sid << "）。" << endl;
        saveToFile("library_data.txt", false);
    }
    else if (type == 2) {
        users.push_back(std::move(make_unique<Teacher>(id, name, sid, dept)));
        cout << "[成功] 教师添加完成（学号/工号：" << sid << "）。" << endl;
        saveToFile("library_data.txt", false);
    }
    else cout << "[错误] 未知用户类型，操作已取消。" << endl;
}

bool Library::deleteBook(int bookId) {
    for (auto it = books.begin(); it != books.end(); ++it) {
        if ((*it)->getId() == bookId) {
            if ((*it)->getBorrowedStatus()) {
                cout << "[错误] 该图书已被借出，不能删除！" << endl;
                return false;
            }
			books.erase(it);//vetor的专属迭代器，专门用来删除元素，删除后迭代器失效
            cout << "[成功] 图书删除成功。" << endl;
            saveToFile("library_data.txt", false);
            return true;
        }
    }
    cout << "[错误] 未找到该图书。" << endl;
    return false;
}

bool Library::deleteUser(int userId) {
    for (auto it = users.begin(); it != users.end(); ++it) {
        if ((*it)->getId() == userId) {
            if (!(*it)->getBorrowedBooks().empty()) {
                cout << "[错误] 该用户仍有未归还的图书，不能删除！" << endl;
                return false;
            }
            users.erase(it);
            cout << "[成功] 用户删除成功。" << endl;
            saveToFile("library_data.txt", false);
            return true;
        }
    }
    cout << "[错误] 未找到该用户。" << endl;
    return false;
}

bool Library::deleteUserByStudentId(const string& sid) {
    User* u = findUserByStudentId(sid);
    if (!u) {
        cout << "[错误] 未找到该学号/工号对应的用户。" << endl;
        return false;
    }
    return deleteUser(u->getId());
}

void Library::showAllBooks() const {
    if (books.empty()) {
        cout << "【暂无图书】" << endl;
        return;
    }
    cout << "\n===== 图书列表 =====" << endl;
    printColumn("编号", 5);
    printColumn("书名", 24);
    printColumn("作者", 18);
    printColumn("状态", 10);
    printColumn("次数", 6);
    cout << "详情" << endl;
    cout << string(110, '-') << endl;
    for (const auto& b : books) b->display();
}

void Library::showAllUsers() const {
    if (users.empty()) {
        cout << "【暂无用户】" << endl;
        return;
    }
    cout << "\n===== 用户列表 =====" << endl;
    for (const auto& u : users) {
        u->display();

        // 直接通过 User -> Book 的对象关联列出已借图书，无需再按编号查找
        const auto& borrowed = u->getBorrowedBooks();
        if (borrowed.empty()) {
            cout << "    借阅图书：（无）" << endl;
        }
        else {
            cout << "    借阅图书：" << endl;
            for (Book* b : borrowed) {
                cout << "      - [" << b->getId() << "] 《" << b->getTitle() << "》"
                     << "（" << (b->getType() == "EBook" ? "电子书" : "纸质书") << "）";
                long long bd = b->getBorrowDate();
                if (bd > 0) {
                    long long sec = static_cast<long long>(time(nullptr)) - bd;
                    long long days = sec > 0 ? sec / 86400 : 0;
                    int allowed = u->getAllowedDays(*b);
                    cout << "，已借 " << days << " 天";
                    if (days > allowed) cout << "（已超期 " << days - allowed << " 天）";
                }
                cout << endl;
            }
        }
        cout << endl;
    }
}

bool Library::borrowBook(User& user, Book& book) {
    // 借书由 Book 与 User 两个对象协作完成：Book 判断是否可借、User 判断还能否借
    if (!book.isAvailable()) {
        cout << "[错误] 该图书已被借出！" << endl;
        return false;
    }
    if (!user.canBorrowMore()) {
        cout << "[错误] " << user.getName()
            << " 已达到最大借阅数量（" << user.getMaxBorrowCount() << " 本）！" << endl;
        return false;
    }

    book.borrowTo(user);                     // Book -> User 建立关联
    book.addBorrowCount();                   // 累计借阅次数
    user.attachBorrowedBook(&book);          // User -> Book 建立关联

    cout << "[成功] 借书完成！" << endl;
    cout << "   用户：" << user.getName()
        << "（" << (user.getType() == "Teacher" ? "教师" : "学生") << "）" << endl;
    cout << "   图书：" << book.getTitle()
        << "（" << (book.getType() == "EBook" ? "电子书" : "纸质书") << "）" << endl;
    cout << "   可借天数：" << user.getAllowedDays(book) << endl;
    saveToFile("library_data.txt", false);
    return true;
}

bool Library::returnBook(User& user, Book& book) {
    // 直接通过 Book 持有的借阅者对象判断，而不是比对两个 int 编号
    if (book.getBorrower() != &user) {
        cout << "[错误] 该图书并非由此用户借出！" << endl;
        return false;
    }

    // 按借出日期计算超期天数，并调用多态罚款函数（EBook / PaperBook 规则不同）
    int allowedDays = user.getAllowedDays(book);
    long long borrowDate = book.getBorrowDate();
    long long usedDays = 0;
    if (borrowDate > 0) {
        long long seconds = static_cast<long long>(time(nullptr)) - borrowDate;
        usedDays = seconds > 0 ? seconds / 86400 : 0;
    }
    int overdueDays = usedDays > allowedDays ? (int)(usedDays - allowedDays) : 0;
    double fine = book.calcLateFee(overdueDays);

    book.returnFrom();                  // 解除 Book -> User 关联
    user.detachBorrowedBook(&book);      // 解除 User -> Book 关联

    cout << "[成功] 还书完成！" << endl;
    cout << "   " << user.getName() << " 归还了《" << book.getTitle() << "》" << endl;
    cout << "   已借天数：" << usedDays << " / 允许天数：" << allowedDays << endl;
    if (overdueDays > 0) {
        ostringstream feeText;
        feeText << fixed << setprecision(2) << fine;
        cout << "   超期：" << overdueDays << " 天，罚款：" << feeText.str() << " 元" << endl;
        user.addFine(fine);          // 计入该用户的累计未缴罚款
        ostringstream totalText;
        totalText << fixed << setprecision(2) << user.getUnpaidFine();
        cout << "   已计入累计未缴罚款（当前合计：" << totalText.str() << " 元）" << endl;
    }
    else
        cout << "   按时归还，无罚款。" << endl;
    saveToFile("library_data.txt", false);
    return true;
}

User* Library::verifyUser(const string& sid, const string& name) {
    User* user = findUserByStudentId(sid);
    if (!user) {
        cout << "[错误] 学号/工号不存在！" << endl;
        return nullptr;
    }
    if (user->getName() != name) {
        cout << "[错误] 姓名与学号/工号不匹配（该学号对应：" << user->getName() << "）。" << endl;
        return nullptr;
    }
    return user;
}

vector<Book*> Library::findBooksByTitleAuthor(const string& title, const string& author) const {
    vector<Book*> result;
    for (const auto& b : books) {
        if (containsIgnoreCase(b->getTitle(), title) &&
            containsIgnoreCase(b->getAuthor(), author))
            result.push_back(b.get());
    }
    return result;
}

void Library::borrowBookInteractive() {
    string name = readLine("请输入借书人姓名：");
    string sid = readStudentId("请输入学号/工号（10 位数字）：");
    string title = readLine("请输入书名：");
    string author = readLine("请输入作者：");

    if (name.empty() || title.empty() || author.empty()) {
        cout << "[错误] 姓名、书名、作者都不能为空。" << endl;
        return;
    }
    User* user = verifyUser(sid, name);
    if (!user) return;

    vector<Book*> candidates = findBooksByTitleAuthor(title, author);
    if (candidates.empty()) {
        cout << "[错误] 未找到匹配的图书，请检查书名和作者。" << endl;
        return;
    }
    Book* book = pickBook(candidates);
    if (!book) return;

    borrowBook(*user, *book);   // 直接把两个对象交给图书馆办理
}

void Library::returnBookInteractive() {
    string name = readLine("请输入还书人姓名：");
    string sid = readStudentId("请输入学号/工号（10 位数字）：");
    string title = readLine("请输入书名：");
    string author = readLine("请输入作者：");

    if (name.empty() || title.empty() || author.empty()) {
        cout << "[错误] 姓名、书名、作者都不能为空。" << endl;
        return;
    }
    User* user = verifyUser(sid, name);
    if (!user) return;

    // 只在该用户已借的 Book 对象中匹配，避免还错别人的书
    vector<Book*> candidates;
    for (Book* b : user->getBorrowedBooks()) {
        if (b && containsIgnoreCase(b->getTitle(), title) &&
			containsIgnoreCase(b->getAuthor(), author))//忽略大小写匹配contain...
            candidates.push_back(b);
    }
    if (candidates.empty()) {
        cout << "[错误] 该用户名下没有匹配的借阅记录。" << endl;
        return;
    }
    Book* book = pickBook(candidates);
    if (!book) return;

	returnBook(*user, *book);//解引用，再传给图书馆办理
}

void Library::showUserBorrowed(int userId) const {
    for (const auto& u : users) {
        if (u->getId() == userId) {
            cout << "\n【" << u->getName() << "】借阅的图书：" << endl;
            if (u->getBorrowedBooks().empty()) {
                cout << "  （无）" << endl;
                return;
            }
            for (Book* b : u->getBorrowedBooks()) {
                cout << "  - [" << b->getId() << "] 《" << b->getTitle() << "》"
                    << "（" << (b->getType() == "EBook" ? "电子书" : "纸质书") << "）" << endl;
            }
            return;
        }
    }
    cout << "[错误] 用户不存在！" << endl;
}

void Library::showUserBorrowedByStudentId(const string& sid) const {
    for (const auto& u : users) {
        if (u->getStudentId() == sid) {
            showUserBorrowed(u->getId());
            return;
        }
    }
    cout << "[错误] 未找到该学号/工号对应的用户。" << endl;
}

void Library::searchByTitle(const string& keyword) const {
    cout << "\n===== 搜索结果 =====" << endl;
    bool found = false;
    for (const auto& b : books) {
        if (b->getTitle().find(keyword) != string::npos) {
            b->display();
            found = true;
        }
    }
    if (!found) cout << "未找到匹配的图书。" << endl;
}

// 文件输入输出流
//保存文件，verbose=false 用于每次数据变更后静默自动保存
bool Library::saveToFile(const string& filename, bool verbose) const {
	ofstream out(filename, ios::out | ios::trunc);//trunc:清空文件内容，重新写入
    if (!out.is_open()) {
        cerr << "[错误] 无法写入文件：" << filename << endl;
        return false;
    }

    out << "# 图书馆管理系统数据文件（v2）\n";
    out << "[BOOKS]\n" << books.size() << '\n';
    for (const auto& b : books) {
        out << b->getType() << ' '
            << b->getId() << ' '
            << quoted(b->getIsbn()) << ' '//quoted：字符串自动加引号并转义
            << quoted(b->getTitle()) << ' '//书名带空格不会散架
            << quoted(b->getAuthor()) << ' '
            << quoted(b->getPublisher()) << ' '
            << b->getPublishYear() << ' '
            << b->getPrice() << ' '
            << (b->getBorrowedStatus() ? 1 : 0) << ' '
			<< b->getBorrowerId() << ' '//指针指向的对象的编号，没借出则为 -1
            << b->getBorrowCount() << ' '
            << b->getBorrowDate() << ' ';

        if (b->getType() == "PaperBook") {
            const PaperBook* pb = dynamic_cast<const PaperBook*>(b.get());
            out << quoted(pb->getLocation()) << ' '
                << pb->getPages() << ' '
                << (pb->getHardcover() ? 1 : 0);
        }
        else if (b->getType() == "EBook") {
            const EBook* eb = dynamic_cast<const EBook*>(b.get());
            out << quoted(eb->getDownloadUrl()) << ' '
                << eb->getFileSize() << ' '
                << quoted(eb->getFormat());
        }
        out << '\n';
    }

    out << "[USERS]\n" << users.size() << '\n';
    for (const auto& u : users) {
        ostringstream fineText;
		fineText << fixed << setprecision(2) << u->getUnpaidFine();//罚款格式为两位小数
        out << u->getType() << ' '
            << u->getId() << ' '
            << quoted(u->getStudentId()) << ' '
            << quoted(u->getName()) << ' '
            << quoted(u->getDepartment()) << ' '
            << fineText.str() << ' '
			<< u->getBorrowedBooks().size();//借阅图书数量
        // 通过 User -> Book 关联取编号写入文件
        for (Book* b : u->getBorrowedBooks()) out << ' ' << b->getId();
        out << '\n';
    }

    out.close();
	if (verbose) {//静默模式下不输出提示信息，避免干扰操作
        cout << "[成功] 已将 " << books.size() << " 本图书、" << users.size()
             << " 位用户保存到 " << filename << endl;
    }
    return true;
}

//加载文件（导入）
bool Library::loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        // 首次运行时文件不存在属于正常情况
        return false;
    }

    vector<unique_ptr<Book>> loadedBooks;
    vector<unique_ptr<User>> loadedUsers;
    // 文件里存的是编号，先暂存，等所有对象都创建完再重连成对象指针
    struct PendingBorrow { Book* book; int userId; long long date; };// 书的借阅者编号先存着
	struct PendingUserBooks { User* user; vector<int> bookIds; };// 用户的借阅图书编号先存着
    vector<PendingBorrow> pendingBorrows;
    vector<PendingUserBooks> pendingUserBooks;
    string token, comment;
    int count = 0;

    getline(in, comment);  // 注释行，同时用来判断文件版本
    bool v2 = comment.find("v2") != string::npos;

    if (!(in >> token >> count) || token != "[BOOKS]") {
        cerr << "[错误] 数据文件格式无效：缺少 [BOOKS] 段。" << endl;
        return false;
    }

    for (int i = 0; i < count; ++i) {
        string type, isbn, title, author, publisher;
        int id, year, borrowerId, borrowCount, borrowed;
        double price;
        long long borrowDate;

        if (!(in >> type >> id >> quoted(isbn) >> quoted(title)
                 >> quoted(author) >> quoted(publisher)
                 >> year >> price >> borrowed >> borrowerId
                 >> borrowCount >> borrowDate)) {
            cerr << "[错误] 第 " << i + 1 << " 条图书记录格式错误。" << endl;
            return false;
        }

        unique_ptr<Book> book;
        if (type == "PaperBook") {
            string loc;
            int pages, hard;
            if (!(in >> quoted(loc) >> pages >> hard)) {
                cerr << "[错误] 第 " << i + 1 << " 条纸质书记录格式错误。" << endl;
                return false;
            }
            book = make_unique<PaperBook>(id, isbn, title, author, publisher,
                                          year, price, loc, pages, hard == 1);
        }
        else if (type == "EBook") {
            string url, format;
            double size;
            if (!(in >> quoted(url) >> size >> quoted(format))) {
                cerr << "[错误] 第 " << i + 1 << " 条电子书记录格式错误。" << endl;
                return false;
            }
            book = make_unique<EBook>(id, isbn, title, author, publisher,
                                      year, price, url, size, format);
        }
        else {
            cerr << "[错误] 未知图书类型：" << type << "，已跳过。" << endl;
            continue;
        }

		for (int k = 0; k < borrowCount; ++k) book->addBorrowCount();//恢复借阅次数
        // 借阅状态与日期先记录，等用户对象就绪后统一建立关联
        if (borrowed != 0)
            pendingBorrows.push_back({book.get(), borrowerId, borrowDate});
        loadedBooks.push_back(std::move(book));
    }

    if (!(in >> token >> count) || token != "[USERS]") {
        cerr << "[错误] 数据文件格式无效：缺少 [USERS] 段。" << endl;
        return false;
    }

    for (int i = 0; i < count; ++i) {
        string type, name, studentId, department;
        int id, borrowedCount;
        double unpaidFine = 0.0;

        if (v2) {
            if (!(in >> type >> id >> quoted(studentId) >> quoted(name)
                     >> quoted(department) >> unpaidFine >> borrowedCount)) {
                cerr << "[错误] 第 " << i + 1 << " 条用户记录格式错误。" << endl;
                return false;
            }
        }
        else {
            // 旧 v1 格式：类型 内部编号 "姓名" 借阅数量 [bookId...]
            if (!(in >> type >> id >> quoted(name) >> borrowedCount)) {
                cerr << "[错误] 第 " << i + 1 << " 条用户记录格式错误。" << endl;
                return false;
            }
            // 自动补一个 10 位占位学号（按内部编号补零），保证格式合法且唯一
            ostringstream padded;
            padded << setw(10) << setfill('0') << id;
            studentId = padded.str();
            department.clear();
        }

        unique_ptr<User> user;
        if (type == "Student")
            user = make_unique<Student>(id, name, studentId, department, unpaidFine);
        else if (type == "Teacher")
            user = make_unique<Teacher>(id, name, studentId, department, unpaidFine);
        else {
            cerr << "[错误] 未知用户类型：" << type << "，已跳过。" << endl;
            continue;
        }

        vector<int> ids;
        for (int k = 0; k < borrowedCount; ++k) {
            int bid;
            if (!(in >> bid)) {
                cerr << "[错误] 用户 " << id << " 的借阅列表格式错误。" << endl;
                return false;
            }
            ids.push_back(bid);
        }
        pendingUserBooks.push_back({user.get(), ids});
        loadedUsers.push_back(std::move(user));
    }

    //  重连 Book <-> User 的对象关联
    for (const auto& p : pendingBorrows) {
        User* u = findUserIn(loadedUsers, p.userId);
        if (u) p.book->borrowTo(*u, p.date);   // date=0 时自动补当前时间
        else cerr << "[警告] 图书 " << p.book->getId() << " 的借阅者编号 "
                  << p.userId << " 不存在，已按未借出处理。" << endl;
    }
    for (const auto& p : pendingUserBooks) {
        for (int bid : p.bookIds) {
            Book* b = findBookIn(loadedBooks, bid);
            if (b) p.user->attachBorrowedBook(b);
        }
    }

    // 全部解析成功后才替换内存数据，避免坏文件把现有数据清空
    books = std::move(loadedBooks);
    users = std::move(loadedUsers);
    cout << "[信息] 已从 " << filename << " 加载 " << books.size()
         << " 本图书、" << users.size() << " 位用户。" << endl;
    if (!v2)
        cout << "[提示] 该文件为旧版 v1 格式，已自动补 10 位占位学号（如 0000000001），院系留空、累计罚款为 0。" << endl;
    return true;
}
