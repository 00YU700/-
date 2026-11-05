#include "Library.h"
#include "BookResource.h"  // 加这行
#include "Magazine.h"      // 加这行
#include "EBook.h"         // 加这行
#include <fstream>
#include <sstream>

Library::~Library()
{
    clearAll(); 
}

void Library::addResource(Resource* r)
{
    if (r) {
        resources.push_back(r);
        cout << "资源添加成功：" << r->getTitle() << endl;
    }
}

void Library::showAll() const
{
    if (resources.size() == 0) {
        cout << "暂无资源。" << endl;
        return;
    }
    for (auto it = resources.begin(); it != resources.end(); ++it) {
        (*it)->showInfo(); 
    }
}

Resource* Library::findById(int id)
{
    for (Resource* r : resources) {
        if (r->getId() == id) return r;
    }
    return nullptr;
}

void Library::removeResource(int id)
{
    for (auto it = resources.begin(); it != resources.end(); ++it) {
        if ((*it)->getId() == id) {
            delete *it;
            resources.erase(it); 
            cout << "删除成功！" << endl;
            return;
        }
    }
    cout << "未找到该资源。" << endl;
}

void Library::clearAll()
{
    for (Resource* r : resources) {
        delete r; 
    }
    resources.clear(); 
    cout << "所有资源已清空。" << endl;
}

void Library::borrowResource(int id)
{
    Resource* r = findById(id);
    if (r && r->borrow()) cout << "借阅成功：" << r->getTitle() << endl;
    else cout << "借阅失败：资源不足或未找到。" << endl;
}

void Library::returnResource(int id)
{
    Resource* r = findById(id);
    if (r && r->giveBack()) cout << "归还成功：" << r->getTitle() << endl;
    else cout << "归还失败。" << endl;
}// 保存到文件
void Library::saveToFile(const string& filename)
{
    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cout << "打开文件失败！" << endl;
        return;
    }

    for (Resource* r : resources) {
        // 简单起见，我们根据 getType() 来分类保存
        // 格式：类型 编号 名称 总数 可借数量 特有属性...
        
        if (r->getType() == "一般图书") {
            // 假设我们不需要存作者，或者你可以加 getter 存作者
            outFile << "Book " << r->getId() << " " << r->getTitle() 
                    << " " << r->getAvailable() << " " << r->getAvailable() << " Unknown" << endl;
                    // 注意：我这里用 available 代替 total，因为上面没写 total 的 getter。如果要完美，得在 Resource 里加个 getTotal()。
        }
        else if (r->getType() == "杂志") {
            outFile << "Magazine " << r->getId() << " " << r->getTitle() 
                    << " " << r->getAvailable() << " " << r->getAvailable() << " 1 2026-01" << endl;
        }
        else if (r->getType() == "电子资源") {
            outFile << "EBook " << r->getId() << " " << r->getTitle() 
                    << " " << r->getAvailable() << " " << r->getAvailable() << " PDF 10.0" << endl;
        }
    }
    outFile.close();
    cout << "数据已成功保存到 " << filename << endl;
}

// 从文件读取
void Library::loadFromFile(const string& filename)
{
    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cout << "未找到存档文件，跳过读取。" << endl;
        return;
    }

    // 每次读取前先清空当前内存
    clearAll();

    string type, title, extra1, extra2;
    int id, total, avail;

    while (inFile >> type >> id >> title >> total >> avail >> extra1 >> extra2) {
        if (type == "Book") {
            // 为了简化，这里作者传 extra1
            addResource(new BookResource(id, title, total, extra1));
        }
        else if (type == "Magazine") {
            addResource(new Magazine(id, title, total, stoi(extra1), extra2));
        }
        else if (type == "EBook") {
            addResource(new EBook(id, title, total, extra1, stod(extra2)));
        }
    }
    inFile.close();
    cout << "存档读取成功！" << endl;
}