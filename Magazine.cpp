#include "Magazine.h"

Magazine::Magazine(int i, string t, int tot, int iss, string m)
    : Resource(i, t, tot), issue(iss), month(m) {}

void Magazine::showInfo() const
{
    cout << "【杂志】  编号：" << id << " | 名称：" << title 
         << " | 可借：" << available << "/" << total 
         << " | 期号：" << issue << " | 月份：" << month << endl;
}

string Magazine::getType() const { return "杂志"; }