#include "Resource.h"

Resource::Resource(int i, string t, int tot)
{
    id = i;
    title = t;
    total = (tot >= 0) ? tot : 0;
    available = total;
}

void Resource::addCount(int n)
{
    if (n > 0) {
        total += n;
        available += n;
        cout << "增加成功！当前总数：" << total << endl;
    }
}

bool Resource::reduceCount(int n)
{
    if (n <= 0 || n > available) {
        cout << "减少失败！数量不足或不合法。" << endl;
        return false;
    }
    total -= n;
    available -= n;
    cout << "减少成功！当前总数：" << total << endl;
    return true;
}

bool Resource::borrow()
{
    if (available <= 0) return false;
    available--;
    return true;
}

bool Resource::giveBack()
{
    if (available >= total) return false;
    available++;
    return true;
}