#include "Library.h"
#include "BookResource.h"
#include "Magazine.h"
#include "EBook.h"
#include <cstdlib>

int main()
{
    Library lib;
    string filename = "library_data.txt";

    // 程序启动时，尝试加载存档
    cout << "正在加载存档..." << endl;
    lib.loadFromFile(filename);

    int choice = -1;

    while (choice != 0)
    {
        cout << "\n===== 图书馆资源管理系统 (实验六) =====" << endl;
        cout << "1. 增加一般图书" << endl;
        cout << "2. 显示所有资源" << endl;
        cout << "3. 删除资源" << endl;
        cout << "4. 手动保存数据到文件" << endl;
        cout << "0. 保存并退出" << endl; // 退出时自动保存
        cout << "请选择：";
        cin >> choice;

        if (choice == 1)
        {
            int id, tot;
            string title, author;
            cout << "输入编号："; cin >> id;
            cout << "输入书名（不能有空格）："; cin >> title;
            cout << "输入总数："; cin >> tot;
            cout << "输入作者："; cin >> author;
            lib.addResource(new BookResource(id, title, tot, author));
        }
        else if (choice == 2) 
        {
            lib.showAll();
        }
        else if (choice == 3)
        {
            int id; cout << "输入要删除的编号："; cin >> id;
            lib.removeResource(id);
        }
        else if (choice == 4)
        {
            lib.saveToFile(filename);
        }
        else if (choice == 0)
        {
            cout << "正在保存数据并退出..." << endl;
            lib.saveToFile(filename); // 退出前自动保存
        }
    }

    return 0;
}