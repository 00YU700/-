#include "Library.h"
#include "BookResource.h"
#include "Magazine.h"
#include "EBook.h"
#include <fstream>
#include <sstream>
#include <ctime>
#include <cstdio>

// ===== 日期小工具：借阅日期自动取系统时间 =====
static string dateToString(time_t t) {
    struct tm* ti = localtime(&t);
    char buf[16];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d",
             ti->tm_year + 1900, ti->tm_mon + 1, ti->tm_mday);
    return string(buf);
}

static time_t dateFromString(const string& s) {
    int y = 0, m = 0, d = 0;
    if (sscanf(s.c_str(), "%d-%d-%d", &y, &m, &d) != 3) return time(nullptr);
    struct tm ti = {};
    ti.tm_year = y - 1900;
    ti.tm_mon  = m - 1;
    ti.tm_mday = d;
    ti.tm_isdst = -1;
    return mktime(&ti);
}

static int daysBetween(time_t from, time_t to) {
    double diff = difftime(to, from);
    if (diff <= 0) return 0;
    return (int)(diff / 86400.0);      // 满 24 小时算 1 天
}

Library::~Library() { clearAll(); }

void Library::addResource(Resource* r) {
    if (r) resources.push_back(r);
}

void Library::addUser(User* u) {
    if (u) users[u->getId()] = u;
}

void Library::showAllResources() const {
    if (resources.empty()) { cout << "暂无资源。\n"; return; }
    for (Resource* r : resources) r->showInfo();
}

void Library::showAllUsers() const {
    if (users.empty()) { cout << "暂无用户。\n"; return; }
    for (auto& pair : users) pair.second->showInfo();
}

Resource* Library::findResourceById(int id) {
    for (Resource* r : resources) if (r->getId() == id) return r;
    return nullptr;
}

User* Library::findUserById(int id) {
    if (users.find(id) != users.end()) return users[id];
    return nullptr;
}

void Library::removeResource(int id) {
    for (auto it = resources.begin(); it != resources.end(); ++it) {
        if ((*it)->getId() == id) {
            delete *it;
            resources.erase(it); 
            cout << "删除成功！\n";
            return;
        }
    }
    cout << "未找到该资源。\n";
}

void Library::modifyResource(int id) {
    Resource* r = findResourceById(id);
    if (r) {
        string newTitle, newPub;
        cout << "找到资源：" << r->getTitle() << "\n请输入新书名(无空格)："; cin >> newTitle;
        cout << "请输入新出版社(无空格)："; cin >> newPub;
        r->setTitle(newTitle);
        r->setPublisher(newPub);
        cout << "修改成功！\n";
    } else {
        cout << "未找到该资源。\n";
    }
}

void Library::clearAll() {
    for (Resource* r : resources) delete r;
    resources.clear(); 
    for (auto& pair : users) delete pair.second;
    users.clear();
    records.clear();
}

void Library::borrowResource(int userId, int resourceId) {
    User* u = findUserById(userId);
    if (!u) { cout << "借阅失败：用户不存在！\n"; return; }
    Resource* r = findResourceById(resourceId);
    if (!r) { cout << "借阅失败：资源不存在！\n"; return; }

    if (u->hasBorrowed(resourceId)) {
        cout << "借阅失败：该用户已经借了这一本、还没归还，不能重复借！\n";
        return;
    }
    if (!u->canBorrow()) {
        cout << "借阅失败：已达到最大借阅量（" << u->getMaxBooks() << " 本）！\n";
        return;
    }
    if (!r->borrow()) {
        cout << "借阅失败：库存不足，当前可借 0 本！\n";
        return;
    }

    time_t now = time(nullptr);
    u->addBorrowed(resourceId);
    records.push_back({userId, resourceId, now});
    cout << "借阅成功：用户 " << u->getName() << " 借走了《" << r->getTitle() << "》\n";
    cout << "  借阅日期：" << dateToString(now)
         << "，应于 " << dateToString(now + 14 * 86400) << " 前归还（14 天内免罚）\n";
    cout << "  该用户当前在借 " << u->getBorrowCount() << " 本\n";
}

void Library::returnResource(int userId, int resourceId) {
    User* u = findUserById(userId);
    if (!u) { cout << "归还失败：用户不存在！\n"; return; }

    // 关键：必须核对借阅记录，没借过这本不许还
    if (!u->hasBorrowed(resourceId)) {
        cout << "归还失败：该用户没有借这本书（借阅记录里查不到），无法归还！\n";
        return;
    }

    Resource* r = findResourceById(resourceId);
    if (r) r->giveBack();

    u->removeBorrowed(resourceId);

    // 从记录里取出借阅日期，自动算借了多少天
    time_t borrowTime = time(nullptr);
    for (auto it = records.begin(); it != records.end(); ++it) {
        if (it->userId == userId && it->resourceId == resourceId) {
            borrowTime = it->borrowTime;
            records.erase(it);
            break;
        }
    }
    int days = daysBetween(borrowTime, time(nullptr));
    u->setBorrowDays(days);

    cout << "归还成功：用户 " << u->getName() << " 归还了";
    if (r) cout << "《" << r->getTitle() << "》";
    cout << "\n";
    cout << "  借阅日期：" << dateToString(borrowTime)
         << "，今天 " << dateToString(time(nullptr))
         << "，已借 " << days << " 天（系统自动计算）\n";

    double fine = u->calculateFine();
    if (fine > 0) cout << "  逾期 " << days - 14 << " 天，需缴纳罚款：" << fine << " 元\n";
    else cout << "  按期归还，无罚款（还剩 " << (days < 14 ? 14 - days : 0) << " 天宽限）\n";
}

void Library::showAllRecords() const {
    cout << "\n========== 借阅记录（共 " << records.size() << " 条在借）==========\n";
    if (records.empty()) { cout << "当前没有任何在借记录。\n"; return; }
    for (const BorrowRecord& rec : records) {
        auto itu = users.find(rec.userId);
        string uname = (itu != users.end()) ? itu->second->getName() : "未知用户";
        string rtitle;
        for (Resource* r : resources) {
            if (r->getId() == rec.resourceId) { rtitle = r->getTitle(); break; }
        }
        if (rtitle.empty()) rtitle = "已删除的资源";
        int days = daysBetween(rec.borrowTime, time(nullptr));
        cout << "用户 " << rec.userId << " " << uname
             << "  ->  资源 " << rec.resourceId << " " << rtitle
             << "（" << dateToString(rec.borrowTime) << " 借，已借 " << days << " 天";
        if (days > 14) cout << "，已逾期 " << days - 14 << " 天";
        cout << "）\n";
    }
}

void Library::showRecordsByUser(int userId) const {
    auto it = users.find(userId);
    if (it == users.end()) { cout << "查不到该用户！\n"; return; }
    User* u = it->second;
    cout << "\n用户 " << u->getId() << " " << u->getName() << "（在借 "
         << u->getBorrowCount() << "/" << u->getMaxBooks() << " 本）借的书：\n";
    bool none = true;
    for (const BorrowRecord& rec : records) {
        if (rec.userId != userId) continue;
        none = false;
        int days = daysBetween(rec.borrowTime, time(nullptr));
        cout << "  - 编号 " << rec.resourceId;
        for (Resource* r : resources) {
            if (r->getId() == rec.resourceId) {
                cout << " 《" << r->getTitle() << "》（库存 " << r->getAvailable() << "/" << r->getTotal() << "）";
                break;
            }
        }
        cout << "  借阅日期 " << dateToString(rec.borrowTime) << "，已借 " << days << " 天";
        if (days > 14) cout << "，已逾期 " << days - 14 << " 天";
        cout << "\n";
    }
    if (none) cout << "  （没有借书）\n";
}

void Library::showRecordsByResource(int resourceId) const {
    Resource* target = nullptr;
    for (Resource* r : resources) if (r->getId() == resourceId) { target = r; break; }
    if (!target) { cout << "查不到该资源！\n"; return; }
    cout << "\n《" << target->getTitle() << "》 编号 " << resourceId
         << " 库存 " << target->getAvailable() << "/" << target->getTotal() << "，被这些人借走：\n";
    int cnt = 0;
    for (const BorrowRecord& rec : records) {
        if (rec.resourceId != resourceId) continue;
        auto itu = users.find(rec.userId);
        if (itu != users.end()) {
            int days = daysBetween(rec.borrowTime, time(nullptr));
            cout << "  - " << itu->second->getId() << " " << itu->second->getName()
                 << "（" << dateToString(rec.borrowTime) << " 借，已借 " << days << " 天";
            if (days > 14) cout << "，已逾期 " << days - 14 << " 天";
            cout << "）\n";
            cnt++;
        }
    }
    if (cnt == 0) cout << "  （暂时没人借）\n";
}

void Library::saveToFile(const string& filename) {
    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cout << "保存失败：无法打开文件！\n";
        return;
    }

    // 第一部分：资源（Book / Magazine / EBook）
    for (Resource* r : resources) {
        if (BookResource* b = dynamic_cast<BookResource*>(r)) {
            outFile << "Book " << b->getId() << " " << b->getTitle() << " "
                    << b->getTotal() << " " << b->getAvailable() << " "
                    << b->getAuthor() << "\n";
        }
        else if (Magazine* m = dynamic_cast<Magazine*>(r)) {
            outFile << "Magazine " << m->getId() << " " << m->getTitle() << " "
                    << m->getTotal() << " " << m->getAvailable() << " "
                    << m->getIssueNum() << " " << m->getMonth() << "\n";
        }
        else if (EBook* e = dynamic_cast<EBook*>(r)) {
            outFile << "EBook " << e->getId() << " " << e->getTitle() << " "
                    << e->getTotal() << " " << e->getAvailable() << " "
                    << e->getFormat() << " " << e->getSize() << "\n";
        }
    }

    outFile.close();
    cout << "资源已保存 " << resources.size() << " 条 -> " << filename << "\n";
}

void Library::loadFromFile(const string& filename) {
    ifstream inFile(filename);
    if (!inFile.is_open()) return;   // 第一次运行没有文件，正常

    clearAll();
    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string type;
        ss >> type;

        if (type == "Book") {
            int id, total, avail; string title, author;
            ss >> id >> title >> total >> avail >> author;
            BookResource* b = new BookResource(id, title, total, author);
            b->setAvailable(avail);          // 恢复借出后的可借份数
            addResource(b);
        }
        else if (type == "Magazine") {
            int id, total, avail, issue; string title, month;
            ss >> id >> title >> total >> avail >> issue >> month;
            Magazine* m = new Magazine(id, title, total, issue, month);
            m->setAvailable(avail);
            addResource(m);
        }
        else if (type == "EBook") {
            int id, total, avail; string title, format; double size;
            ss >> id >> title >> total >> avail >> format >> size;
            EBook* e = new EBook(id, title, total, format, size);
            e->setAvailable(avail);
            addResource(e);
        }
    }
    inFile.close();
}

// ========== 用户文件 users.txt ==========
void Library::saveUsers(const string& filename) {
    ofstream outFile(filename);
    if (!outFile.is_open()) { cout << "用户保存失败：无法打开文件！\n"; return; }

    for (auto& pair : users) {
        User* u = pair.second;
        string role = dynamic_cast<Teacher*>(u) ? "Teacher" : "Student";
        outFile << role << " " << u->getId() << " " << u->getName() << " "
                << u->getDept() << " " << u->getMaxBooks() << "\n";
    }

    outFile.close();
    cout << "用户已保存 " << users.size() << " 人 -> " << filename << "\n";
}

void Library::loadUsers(const string& filename) {
    ifstream inFile(filename);
    if (!inFile.is_open()) return;

    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string role;
        ss >> role;
        if (role == "Student" || role == "Teacher") {
            int id = 0, maxB = 0; string name, dept;
            ss >> id >> name >> dept >> maxB;
            if (role == "Student") addUser(new Student(id, name, dept, maxB));
            else addUser(new Teacher(id, name, dept, maxB));
        }
    }
    inFile.close();
}

// ========== 借阅记录文件 borrow_records.txt ==========
void Library::saveRecords(const string& filename) {
    ofstream outFile(filename);
    if (!outFile.is_open()) { cout << "借阅记录保存失败：无法打开文件！\n"; return; }

    for (const BorrowRecord& rec : records) {
        outFile << rec.userId << " " << rec.resourceId << " "
                << dateToString(rec.borrowTime) << "\n";
    }

    outFile.close();
    cout << "借阅记录已保存 " << records.size() << " 条 -> " << filename << "\n";
}

void Library::loadRecords(const string& filename) {
    ifstream inFile(filename);
    if (!inFile.is_open()) return;

    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        int uid, rid; string dateStr;
        if (!(ss >> uid >> rid)) continue;           // 格式不对的行跳过
        time_t borrowTime = time(nullptr);
        if (ss >> dateStr) borrowTime = dateFromString(dateStr);  // 老文件没日期就按"今天"算
        User* u = findUserById(uid);
        Resource* r = findResourceById(rid);
        if (!u || !r) continue;                       // 用户/资源已被删掉，记录作废
        if (u->hasBorrowed(rid)) continue;            // 防止重复记一条
        u->addBorrowed(rid);                          // 顺便把"已借数量"补回来
        records.push_back({uid, rid, borrowTime});
    }
    inFile.close();
    cout << "已读取借阅记录 " << records.size() << " 条 -> " << filename << "\n";
}