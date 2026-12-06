#include <iostream>
#include "teacher.h"

using namespace std;

// 构造函数：初始化教师借阅人的信息
Teacher::Teacher(
    string id,
    string n,
    string department,
    int maxBorrowCount)
    : Borrower(
          id,
          n,
          department,
          maxBorrowCount)
{
}

string Teacher::getRole() const
{
    return "教师";
}

void Teacher::showInfo() const
{
    cout << "身份：教师" << endl;
    cout << "工号：" << borrowerId << endl;
    cout << "姓名：" << name << endl;
    cout << "院系：" << department << endl;
    cout << "最大借阅数量："
         << maxBorrowCount << endl;
    cout << "当前借阅数量："
         << getBorrowedCount() << endl;

    cout << "借阅记录：" << endl;
    showBorrowedRecords();
}
