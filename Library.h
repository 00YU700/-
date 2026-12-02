#pragma once
#include <vector>
#include <string>
#include <map>
#include <ctime>
#include "Resource.h"
#include "User.h"

struct BorrowRecord {
    int userId;
    int resourceId;
    time_t borrowTime;      // 借阅日期（系统自动记录，不用手输）
};

class Library {
private:
    vector<Resource*> resources; 
    map<int, User*> users; 
    vector<BorrowRecord> records;      // 借阅记录：谁借了哪一本

public:
    ~Library(); 

    void addResource(Resource* r);
    void addUser(User* u);
    
    void showAllResources() const;
    void showAllUsers() const;

    // 借阅记录的三种查看方式
    void showAllRecords() const;             // 所有在借记录
    void showRecordsByUser(int userId) const;// 某人借了哪几本
    void showRecordsByResource(int resourceId) const; // 某本书被谁借走
    
    Resource* findResourceById(int id);
    User* findUserById(int id);
    
    void removeResource(int id);
    void modifyResource(int id);
    
    void clearAll(); 
    
    void borrowResource(int userId, int resourceId);
    void returnResource(int userId, int resourceId);   // 借了多少天由系统自动算

    // 三个数据文件：资源 / 用户 / 借阅记录
    void saveToFile(const string& filename);
    void loadFromFile(const string& filename);
    void saveUsers(const string& filename);
    void loadUsers(const string& filename);
    void saveRecords(const string& filename);
    void loadRecords(const string& filename);
};