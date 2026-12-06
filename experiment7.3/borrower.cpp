#include <iostream>

#include <ctime>

#include <iomanip>

#include "borrower.h"

#include "library.h"

#include "libraryresource.h"

using namespace std;


static string formatDate(time_t value)
{
    if (value == 0)
    {
        return "未知";
    }

    tm localTime;
    tm* temporary = localtime(&value);

    if (temporary == NULL)
    {
        return "未知";
    }

    localTime = *temporary;

    char buffer[20];

    if (strftime(
            buffer,
            sizeof(buffer),
            "%Y-%m-%d",
            &localTime) == 0)
    {
        return "未知";
    }

    return string(buffer);
}


static int overdueDays(time_t dueDate)
{
    if (dueDate == 0)
    {
        return 0;
    }

    time_t now = time(NULL);

    if (now <= dueDate)
    {
        return 0;
    }

    return static_cast<int>(
        (now - dueDate) / (24 * 60 * 60)
    );
}

// 实现“存在逾期未还资源则不能借书”：遍历全部借阅记录，
// 只要有一条已超过应还日（逾期天数大于 0）就返回 true
bool Borrower::hasOverdueResource() const
{
    for (size_t i = 0; i < borrowedResources.size(); i++)
    {
        if (overdueDays(borrowedResources[i].dueDate) > 0)
        {
            return true;
        }
    }
    return false;
}

Borrower::Borrower(
    string id,
    string n,
    string d,
    int maxCount)
{
    borrowerId = id;
    name = n;
    department = d;
    maxBorrowCount = maxCount > 0 ? maxCount : 1;
}

Borrower::~Borrower()
{
    borrowedResources.clear();
}

string Borrower::getBorrowerId() const
{
    return borrowerId;
}

string Borrower::getName() const
{
    return name;
}

string Borrower::getDepartment() const
{
    return department;
}

int Borrower::getMaxBorrowCount() const
{
    return maxBorrowCount;
}

int Borrower::getBorrowedCount() const
{
    return static_cast<int>(borrowedResources.size());
}

bool Borrower::hasBorrowedResource(string resourceId) const
{
    for (size_t i = 0; i < borrowedResources.size(); i++)
    {
        if (borrowedResources[i].resource != NULL &&
            borrowedResources[i].resource->getResourceId()
                == resourceId)
        {
            return true;
        }

    }
    return false;
}


// [答辩2] 借阅核心：逾期校验 → 数量上限 → 重复检查 → 虚调用扣库存 → 记录借阅
bool Borrower::borrowResource(
    Library& library,
    string resourceId)
{
    //检查借阅人相关
    if (hasOverdueResource())
    {
        cout << "借阅失败：存在逾期未还的资源，请先归还后再借阅。" << endl;
        return false;
    }

    if (getBorrowedCount() >= maxBorrowCount)
    {
        cout << "借阅失败：已达到最大借阅数量。" << endl;
        return false;
    }

    if (hasBorrowedResource(resourceId))
    {
        cout << "借阅失败：已经借阅过该资源。" << endl;
        return false;
    }

    //检查资源相关
    // [答辩2] 找到资源对象
    LibraryResource* resource =
        library.findResource(resourceId);

    if (resource == NULL)
    {
        cout << "借阅失败：没有找到该资源。" << endl;
        return false;
    }

    // [答辩4] 虚调用：运行时绑定到具体子类的 borrow()
    if (!resource->borrow())
    {
        return false;
    }

    time_t borrowDate = time(NULL);
    time_t dueDate =
        borrowDate +
        static_cast<time_t>(
            LOAN_PERIOD_DAYS * 24 * 60 * 60
        );

    // [答辩2] 记录借阅：资源指针 + 借阅日 + 应还日（30 天）
    borrowedResources.push_back(
        LoanRecord(resource, borrowDate, dueDate)
    );

    cout << getRole() << " " << name
         << " 借阅成功！" << endl;
    return true;
}

bool Borrower::returnResource(string resourceId)
{
    for (vector<LoanRecord>::iterator it =
             borrowedResources.begin();
         it != borrowedResources.end();
         ++it)
    {
        if (it->resource != NULL &&
            it->resource->getResourceId()
                == resourceId)
        {
            //虚函数调用
            if (!it->resource->returnResource())
            {
                return false;
            }

            int days = overdueDays(it->dueDate);
            if (days > 0)
            {
                cout << "提示：逾期 "
                     << days
                     << " 天归还。" << endl;
            }

            borrowedResources.erase(it);

            cout << getRole() << " "
                 << name
                 << " 归还成功！" << endl;
            return true;
        }

    }

    cout << "归还失败：没有找到该借阅记录。" << endl;
    return false;
}

void Borrower::modifyInfo(
    string newName,
    string newDepartment,
    int newMaxCount)
{
    if (!newName.empty())
    {
        name = newName;
    }

    if (!newDepartment.empty())
    {
        department = newDepartment;
    }

    if (newMaxCount > 0 &&
        newMaxCount >= getBorrowedCount())
    {
        maxBorrowCount = newMaxCount;
    }

}

void Borrower::showBorrowedRecords() const
{
    if (borrowedResources.empty())
    {
        cout << "暂无借阅记录。" << endl;
        return;
    }

    for (size_t i = 0;
         i < borrowedResources.size();
         i++)
    {
        const LoanRecord& record =
            borrowedResources[i];
        cout << "资源编号："
             << record.resource->getResourceId()
             << "，资源名称："
             << record.resource->getName()
             << "，借阅日："
             << formatDate(record.borrowDate)
             << "，应还日："
             << formatDate(record.dueDate)
             << "，当前状态：";
        
             int days = overdueDays(record.dueDate);
        
        if (record.borrowDate == 0 ||
            record.dueDate == 0)
        {
            cout << "未知";
        }
        else if (days > 0)
        {
            cout << "逾期 "
                 << days
                 << " 天";
        }
        else
        {
            cout << "正常";
        }

        cout << endl;
    }

}

// [答辩3] 写文件：借阅记录，日期转成 long long 存盘
void Borrower::saveBorrowedInfo(ofstream& out) const
{
    out << getRole() << endl;
    out << borrowerId << endl;
    out << name << endl;
    out << department << endl;
    out << maxBorrowCount << endl;
    out << borrowedResources.size() << endl;

    for (size_t i = 0;
         i < borrowedResources.size();
         i++)
    {
        long long borrowValue =
            static_cast<long long>(
                borrowedResources[i].borrowDate
            );

        long long dueValue =
            static_cast<long long>(
                borrowedResources[i].dueDate
            );

        //存资源 id，不存指针地址。指针地址只在本次运行有效，写进文件下次启动就失效
        out << borrowedResources[i].resource
                   ->getResourceId()
            << endl;

        out << borrowValue << endl;

        out << dueValue << endl;
    }

}

// [答辩3] 读档：恢复借阅记录（资源指针 + 原借阅日 + 原应还日）
void Borrower::restoreBorrowedResource(
    LibraryResource* resource,
    time_t borrowDate,
    time_t dueDate)
{
    if (resource != NULL)
    {
        borrowedResources.push_back(
            LoanRecord(
                resource,
                borrowDate,
                dueDate
            )
        );
    }
}

