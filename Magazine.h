#pragma once
#include "Resource.h"

class Magazine : public Resource
{
private:
    int issue;
    string month;
public:
    Magazine(int i, string t, int tot, int iss, string m);
    
    void showInfo() const override;
    string getType() const override;
};