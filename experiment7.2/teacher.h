#ifndef TEACHER_H
#define TEACHER_H

#include "borrower.h"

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
