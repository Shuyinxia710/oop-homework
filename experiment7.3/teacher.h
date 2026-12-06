#ifndef TEACHER_H
#define TEACHER_H

#include "borrower.h"

//子类重写基类的纯虚函数
class Teacher : public Borrower
{
public:
    Teacher(
        string id,
        string n,
        string department,
        int maxBorrowCount
    );

    string getRole() const override;
    void showInfo() const override;
};

#endif
