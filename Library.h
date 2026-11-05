#pragma once
#include <vector>
#include <string>
#include "Resource.h"

class Library
{
private:
    vector<Resource*> resources; 

public:
    ~Library(); 

    void addResource(Resource* r);
    void showAll() const;
    Resource* findById(int id);
    void removeResource(int id);
    void clearAll(); 
    
    void borrowResource(int id);
    void returnResource(int id);

    // ===== 实验六：文件存储相关 =====
    void saveToFile(const string& filename);
    void loadFromFile(const string& filename);
};