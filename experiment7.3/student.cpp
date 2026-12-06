#include <iostream>
#include "student.h"

using namespace std;

// 构造函数：初始化学生借阅人的信息
Student::Student(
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

string Student::getRole() const
{
    return "学生";
}

void Student::showInfo() const
{
    cout << "身份：学生" << endl;
    cout << "学号：" << borrowerId << endl;
    cout << "姓名：" << name << endl;
    cout << "院系：" << department << endl;
    cout << "最大借阅数量："
         << maxBorrowCount << endl;
    cout << "当前借阅数量："
         << getBorrowedCount() << endl;

    cout << "借阅记录：" << endl;
    showBorrowedRecords();
}
