#include "BookResource.h"

BookResource::BookResource(int i, string t, int tot, string a)
    : Resource(i, "Unknown", t, "Unknown", tot), author(a) {}

void BookResource::showInfo() const
{
    cout << "【一般图书】编号：" << id << " | 名称：" << title 
         << " | 可借：" << available << "/" << total 
         << " | 作者：" << author << endl;
}

string BookResource::getType() const { return "一般图书"; }