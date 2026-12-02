#pragma once
#include "Resource.h"

class EBook : public Resource
{
private:
    string format;
    double size;
public:
    EBook(int i, string t, int tot, string f, double s);
    string getFormat() const { return format; }
    double getSize() const { return size; }
    
    void showInfo() const override;
    string getType() const override;
};