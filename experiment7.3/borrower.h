#ifndef BORROWER_H

#define BORROWER_H

#include <string>

#include <vector>

#include <fstream>

#include <ctime>

#include "libraryresource.h"

using namespace std;

class Library;

//用于创建一条借阅记录
struct LoanRecord
{
    LibraryResource* resource;
    time_t borrowDate;
    time_t dueDate;

    LoanRecord(
        LibraryResource* r = NULL,
        time_t b = 0,
        time_t d = 0)
        : resource(r), borrowDate(b), dueDate(d)
    {

    }
};

class Borrower
{
protected:
    string borrowerId;
    string name;
    string department;
    int maxBorrowCount;
    vector<LoanRecord> borrowedResources;

    // 检查借阅人是否存在逾期未还的资源，供借书前校验使用
    bool hasOverdueResource() const;
    void showBorrowedRecords() const;

public:
    static const int LOAN_PERIOD_DAYS = 30;

    Borrower(string id, string n, string d, int maxCount);
    // [答辩4] 虚析构
    virtual ~Borrower();
    string getBorrowerId() const;
    string getName() const;
    string getDepartment() const;
    int getMaxBorrowCount() const;
    int getBorrowedCount() const;

    virtual string getRole() const = 0;
    virtual void showInfo() const = 0;

    bool borrowResource(Library& library, string resourceId);
    bool returnResource(string resourceId);
    bool hasBorrowedResource(string resourceId) const;
    void modifyInfo(
        string newName,
        string newDepartment,
        int newMaxCount
    );
    void saveBorrowedInfo(ofstream& out) const;
    void restoreBorrowedResource(
        LibraryResource* resource,
        time_t borrowDate = 0,
        time_t dueDate = 0
    );
};

#endif

