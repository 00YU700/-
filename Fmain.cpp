#include "Library.h"
#include "BookResource.h"
#include "Magazine.h"
#include "EBook.h"
#include <iostream>

using namespace std;

int main() {
    Library lib;
    string resFile  = "library_data.txt";      // 资源存档
    string userFile = "users.txt";             // 用户存档
    string recFile  = "borrow_records.txt";    // 借阅记录存档

    lib.loadFromFile(resFile);
    lib.loadUsers(userFile);
    lib.loadRecords(recFile);

    int choice = -1;
    while (choice != 0) {
        cout << "\n===== 图书馆综合管理系统 =====" << endl;
        cout << "1. 增加资源(书/杂志/电子书)" << endl;
        cout << "2. 注册用户(学生/教师)" << endl;
        cout << "3. 显示所有资源" << endl;
        cout << "4. 显示所有用户" << endl;
        cout << "5. 修改资源信息" << endl;
        cout << "6. 删除资源" << endl;
        cout << "7. 借阅资源" << endl;
        cout << "8. 归还资源(自动计算借了几天、是否逾期)" << endl;
        cout << "9. 保存数据" << endl;
        cout << "10. 查看所有借阅记录" << endl;
        cout << "11. 查询某用户借了哪些书" << endl;
        cout << "12. 查询某本书被谁借走" << endl;
        cout << "0. 保存并退出" << endl;
        cout << "请选择：";
        cin >> choice;

        if (choice == 1) {
            int type, id, tot; string title, extra1, extra2;
            cout << "选择类型(1.书 2.杂志 3.电子书)："; cin >> type;
            cout << "输入编号："; cin >> id;
            cout << "输入名称(无空格)："; cin >> title;
            cout << "输入总数："; cin >> tot;
            
            if (type == 1) {
                cout << "输入作者："; cin >> extra1;
                lib.addResource(new BookResource(id, title, tot, extra1));
            } else if (type == 2) {
                int issue; cout << "输入期号："; cin >> issue;
                cout << "输入月份："; cin >> extra2;
                lib.addResource(new Magazine(id, title, tot, issue, extra2));
            } else if (type == 3) {
                double size; cout << "输入格式："; cin >> extra1;
                cout << "输入大小："; cin >> size;
                lib.addResource(new EBook(id, title, tot, extra1, size));
            }
        }
        else if (choice == 2) {
            int type, id, maxB; string name, dept;
            cout << "选择身份(1.学生 2.教师)："; cin >> type;
            cout << "输入学号/工号："; cin >> id;
            cout << "输入姓名："; cin >> name;
            cout << "输入院系："; cin >> dept;
            cout << "输入最大借阅量："; cin >> maxB;
            
            if (type == 1) lib.addUser(new Student(id, name, dept, maxB));
            else lib.addUser(new Teacher(id, name, dept, maxB));
            cout << "注册成功！\n";
        }
        else if (choice == 3) lib.showAllResources();
        else if (choice == 4) lib.showAllUsers();
        else if (choice == 5) {
            int id; cout << "输入要修改的资源编号："; cin >> id;
            lib.modifyResource(id);
        }
        else if (choice == 6) {
            int id; cout << "输入要删除的编号："; cin >> id;
            lib.removeResource(id);
        }
        else if (choice == 7) {
            int uId, rId;
            cout << "请输入用户学号/工号："; cin >> uId;
            cout << "请输入资源编号："; cin >> rId;
            lib.borrowResource(uId, rId);
        }
        else if (choice == 8) {
            int uId, rId;
            cout << "请输入用户学号/工号："; cin >> uId;
            cout << "请输入资源编号："; cin >> rId;
            lib.returnResource(uId, rId);     // 天数由系统按借阅日期自动算
        }
        else if (choice == 9) {
            lib.saveToFile(resFile);
            lib.saveUsers(userFile);
            lib.saveRecords(recFile);
        }
        else if (choice == 10) lib.showAllRecords();
        else if (choice == 11) {
            int id; cout << "输入用户学号/工号："; cin >> id;
            lib.showRecordsByUser(id);
        }
        else if (choice == 12) {
            int id; cout << "输入资源编号："; cin >> id;
            lib.showRecordsByResource(id);
        }
        else if (choice == 0) {
            lib.saveToFile(resFile);
            lib.saveUsers(userFile);
            lib.saveRecords(recFile);
        }
    }
    return 0;
}