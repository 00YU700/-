#pragma once
#include <iostream>
#include <string>
using namespace std;

class Resource {
protected:
    int id;             // 图书条码号
    string isbn;        // ISBN号
    string title;       // 书名
    string publisher;   // 出版社
    int total;          // 总库存
    int available;      // 当前可借

public:
    Resource(int i, string isbn, string t, string pub, int tot)
        : id(i), isbn(isbn), title(t), publisher(pub), total(tot >= 0 ? tot : 0), available(total) {}
        
    virtual ~Resource() {}

    int getId() const { return id; }
    string getTitle() const { return title; }
    int getAvailable() const { return available; }
    int getTotal() const { return total; }                 // 总库存（存档要用）
    string getIsbn() const { return isbn; }
    string getPublisher() const { return publisher; }
    void setAvailable(int a) {                             // 读档恢复"可借份数"要用
        if (a >= 0 && a <= total) available = a;
    }
    
    void setTitle(const string& t) { title = t; }
    void setPublisher(const string& p) { publisher = p; }

    bool borrow() {
        if (available <= 0) return false;
        available--;
        return true;
    }
    
    bool giveBack() {
        if (available >= total) return false;
        available++;
        return true;
    }

    virtual void showInfo() const = 0; 
    virtual string getType() const = 0;
};