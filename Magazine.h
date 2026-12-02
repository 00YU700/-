#pragma once
#include "Resource.h"

class Magazine : public Resource {
private:
    int issueNum;
    string month;

public:
    Magazine(int i, string t, int tot, int issue, string m);
    int getIssueNum() const { return issueNum; }
    string getMonth() const { return month; }
    
    void showInfo() const override;
    string getType() const override;
};