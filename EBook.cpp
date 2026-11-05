#include "EBook.h"

EBook::EBook(int i, string t, int tot, string f, double s)
    : Resource(i, t, tot), format(f), size(s) {}

void EBook::showInfo() const
{
    cout << "【电子资源】编号：" << id << " | 名称：" << title 
         << " | 可借：" << available << "/" << total 
         << " | 格式：" << format << " | 大小：" << size << "MB" << endl;
}

string EBook::getType() const { return "电子资源"; }