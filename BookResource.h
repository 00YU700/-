#pragma once
#include "Resource.h"

class BookResource : public Resource
{
private:
    string author;
public:
    BookResource(int i, string t, int tot, string a);
    
    void showInfo() const override; // 必须带 const
    string getType() const override;
};