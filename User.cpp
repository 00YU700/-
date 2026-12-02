#pragma once
#include <iostream>
#include <string>
using namespace std;

class Student {
private:
    int id;           // 学号
    string name;      // 姓名
    int borrowCount;  // 已借数量
    int borrowDays;   // 借阅天数（用于判断是否逾期）

public:
    Student(int i, string n) : id(i), name(n), borrowCount(0), borrowDays(0) {}

    int getId() const { return id; }
    string getName() const { return name; }
    int getBorrowDays() const { return borrowDays; }

    bool borrow() {
        if (borrowCount >= 5) { // 假设最多借5本
            return false;
        }
        borrowCount++;
        return true;
    }

    void returnBook(int days) {
        borrowCount--;
        borrowDays = days;
    }

    // 计算逾期费用：假设免费借14天，每天逾期费0.5元
    double calculateFine() {
        if (borrowDays > 14) {
            return (borrowDays - 14) * 0.5;
        }
        return 0.0;
    }
};