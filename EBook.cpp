#include "EBook.h"

// 同样补齐5个参数
EBook::EBook(int i, string t, int tot, string fmt, double sz)
    : Resource(i, "Unknown", t, "Unknown", tot), format(fmt), size(sz) {}

void EBook::showInfo() const {
    cout << "【电子资源】编号：" << id << " | 名称：" << title 
         << " | 可借：" << available << "/" << total 
         << " | 格式：" << format << " | 大小：" << size << "MB" << endl;
}

string EBook::getType() const { return "电子资源"; }