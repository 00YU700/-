#include "Magazine.h"

// 同样补齐5个参数
Magazine::Magazine(int i, string t, int tot, int issue, string m)
    : Resource(i, "Unknown", t, "Unknown", tot), issueNum(issue), month(m) {}

void Magazine::showInfo() const {
    cout << "【杂志】编号：" << id << " | 名称：" << title 
         << " | 可借：" << available << "/" << total 
         << " | 期号：" << issueNum << " | 月份：" << month << endl;
}

string Magazine::getType() const { return "杂志"; }