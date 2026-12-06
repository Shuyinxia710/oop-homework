#ifndef LIBRARY_H
#define LIBRARY_H

#include <vector>
#include <string>
#include "libraryresource.h"
#include "borrower.h"

using namespace std;
//管理层（管容器，不管借还）
class Library
{
private:
    vector<LibraryResource*> resources;
    vector<Borrower*> borrowers;

public:
    Library();
    ~Library();

    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    bool addResource(LibraryResource* resource);
    LibraryResource* findResource(string id) const;
    bool showResource(string id) const;
    void showAllResources() const;
    bool increaseResourceQuantity(string id, int amount);
    bool decreaseResourceQuantity(string id, int amount);
    bool removeResource(string id);

    bool addBorrower(Borrower* borrower);
    Borrower* findBorrower(string id) const;
    bool modifyBorrower(
        string id,
        string name,
        string department,
        int maxBorrowCount
    );
    bool removeBorrower(string id);
    void showBorrower(string id) const;
    void showAllBorrowers() const;

    // [答辩3] 资源与借阅分开存：两组独立的读写函数
    bool saveResources(string fileName) const;
    bool saveLoans(string fileName) const;
    bool loadResources(string fileName);
    bool loadLoans(string fileName,
                   bool silent = false,
                   bool showResult = true);
    void clearData();
};

#endif
