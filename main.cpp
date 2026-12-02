#include "Library.h"
#include "BookResource.h"
#include "Student.h"
#include <iostream>
#include <cstdlib>

using namespace std;

int main()
{
    Library myLib;
    
    // 1. 创建两本书
    Resource* b1 = new BookResource(101, "C++ Primer", 5, "Lippman");
    Resource* b2 = new BookResource(102, "Data Structures", 3, "Weiss");
    myLib.addResource(b1);
    myLib.addResource(b2);

    // 2. 创建一个学生，最多借 2 本 (学号 2024001, 姓名 张三, 院系 计算机, 上限 2本)
    User* s = new Student(2024001, "张三", "计算机", 2);
    myLib.addUser(s);

    cout << "\n=== 初始状态 ===" << endl;
    s->showInfo();
    b1->showInfo();
    b2->showInfo();

    cout << "\n=== 学生借书 ===" << endl;
    myLib.borrowResource(2024001, 101); // 借第一本
    myLib.borrowResource(2024001, 102); // 借第二本

    cout << "\n=== 借书后 ===" << endl;
    b1->showInfo();
    b2->showInfo();

    cout << "\n=== 再借一本（应该失败）===" << endl;
    // 再建一本新书
    Resource* b3 = new BookResource(103, "Effective C++", 1, "Meyers");
    myLib.addResource(b3);
    myLib.borrowResource(2024001, 103); // 已到最大数量，应该失败

    cout << "\n=== 还书 ===" << endl;
    // 借了 20 天，逾期测试
    myLib.returnResource(2024001, 101, 20); 

    cout << "\n=== 逾期还书后 ===" << endl;
    b1->showInfo();

    system("pause");
    return 0;
}