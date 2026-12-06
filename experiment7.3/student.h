#ifndef STUDENT_H
#define STUDENT_H
#include "libraryresource.h" 
#include "borrower.h"

class Student : public Borrower
{
public:
    Student(
        string id,
        string n,
        string department,
        int maxBorrowCount
    );

    string getRole() const override;
    void showInfo() const override;

};

#endif

