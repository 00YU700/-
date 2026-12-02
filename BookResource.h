#pragma once
#include "Resource.h"

class BookResource : public Resource
{
private:
    string author;
public:
    BookResource(int i, string t, int tot, string a);
    string getAuthor() const { return author; }
    
    void showInfo() const override;
    string getType() const override;
};