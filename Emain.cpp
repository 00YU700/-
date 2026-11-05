#include "Resource.h"
#include "BookResource.h"
#include "Magazine.h"
#include "EBook.h"
#include <cstdlib>

int main()
{
    cout << "===== 实验三：继承与多态演示 =====" << endl;

    // 直接创建三个派生类对象
    BookResource b(1, "C++ Primer", 3, "Lippman");
    Magazine m(2, "读者", 5, 12, "2025-12");
    EBook e(3, "Effective C++", 2, "PDF", 15.5);

    // 1. 直接调用派生类对象的函数
    cout << "\n--- 派生类直接调用 ---" << endl;
    b.showInfo();
    m.showInfo();
    e.showInfo();

    // 2. 使用基类指针调用虚函数（体现多态）
    cout << "\n--- 基类指针调用虚函数（多态） ---" << endl;
    
    Resource* p;

    p = &b;
    p->showInfo(); // 会调用 BookResource 的 showInfo
    cout << "当前类型：" << p->getType() << endl;
    cout << endl;

    p = &m;
    p->showInfo(); // 会调用 Magazine 的 showInfo
    cout << "当前类型：" << p->getType() << endl;
    cout << endl;

    p = &e;
    p->showInfo(); // 会调用 EBook 的 showInfo
    cout << "当前类型：" << p->getType() << endl;
    cout << endl;

    // 3. 测试借阅功能
    cout << "--- 借阅与归还测试 ---" << endl;
    b.borrow(); // 借一本 C++ Primer
    b.borrow(); // 再借一本
    b.borrow(); // 再借一本（此时可借数量为0）
    b.borrow(); // 第4次借，应该失败（已全部借出）
    b.giveBack(); // 归还一本

    system("pause");
    return 0;
}