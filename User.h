#pragma once
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class User {
protected:
    int id;           
    string name;      
    string dept;      
    int maxBooks;     
    int borrowCount;  
    int borrowDays;   
    vector<int> borrowedIds;   // 借阅记录：当前在借的资源编号

public:
    User(int i, string n, string d, int maxB) 
        : id(i), name(n), dept(d), maxBooks(maxB), borrowCount(0), borrowDays(0) {}

    int getId() const { return id; }
    string getName() const { return name; }
    string getDept() const { return dept; }
    int getMaxBooks() const { return maxBooks; }
    int getBorrowCount() const { return borrowCount; }
    int getBorrowDays() const { return borrowDays; }
    const vector<int>& getBorrowedIds() const { return borrowedIds; }

    bool canBorrow() const { return borrowCount < maxBooks; }

    void addBorrowed(int rid) {
        borrowedIds.push_back(rid);
        borrowCount++;
    }

    bool removeBorrowed(int rid) {
        for (auto it = borrowedIds.begin(); it != borrowedIds.end(); ++it) {
            if (*it == rid) {
                borrowedIds.erase(it);
                if (borrowCount > 0) borrowCount--;
                return true;
            }
        }
        return false;
    }

    bool hasBorrowed(int rid) const {
        for (int x : borrowedIds) if (x == rid) return true;
        return false;
    }

    void setBorrowDays(int d) { borrowDays = d; }

    double calculateFine() {
        if (borrowDays > 14) return (borrowDays - 14) * 0.5;
        return 0.0;
    }

    virtual void showInfo() const = 0;
    virtual ~User() {}
};

class Student : public User {
public:
    Student(int i, string n, string d, int maxB) : User(i, n, d, maxB) {}
    void showInfo() const override {
        cout << "[学生] 学号:" << id << " 姓名:" << name << " 院系:" << dept << " 最大借阅量:" << maxBooks << endl;
    }
};

class Teacher : public User {
public:
    Teacher(int i, string n, string d, int maxB) : User(i, n, d, maxB) {}
    void showInfo() const override {
        cout << "[教师] 工号:" << id << " 姓名:" << name << " 院系:" << dept << " 最大借阅量:" << maxBooks << endl;
    }
};