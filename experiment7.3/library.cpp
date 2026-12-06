#include <iostream>
#include <fstream>
#include <sstream>

#include "library.h"
#include "printedbook.h"
#include "magazine.h"
#include "electronicresource.h"
#include "student.h"
#include "teacher.h"

using namespace std;

bool g_silentLoad = false;

bool readInteger(ifstream& in, int& value)
{
    string line;
    getline(in, line);

    stringstream stream(line);
    return static_cast<bool>(stream >> value);
}

Library::Library()
{
}

Library::~Library()
{
    clearData();
}

void Library::clearData()
{
    for (vector<Borrower*>::iterator it = borrowers.begin();
         it != borrowers.end(); ++it)
    {
        delete *it;
    }

    borrowers.clear();

    for (vector<LibraryResource*>::iterator it = resources.begin();
         it != resources.end(); ++it)
    {
        delete *it;
    }

    resources.clear();
}

bool Library::addResource(LibraryResource* resource)
{
    if (resource == NULL)
    {
        cout << "添加失败：资源不能为空。" << endl;
        return false;
    }

    if (findResource(resource->getResourceId()) != NULL)
    {
        cout << "添加失败：资源编号已存在。" << endl;
        delete resource;
        return false;
    }

    resources.push_back(resource);

    cout << "资源添加成功！" << endl;
    return true;
}

LibraryResource* Library::findResource(string id) const
{
    for (vector<LibraryResource*>::const_iterator it = resources.begin();
         it != resources.end(); ++it)
    {
        if ((*it)->getResourceId() == id)
        {
            return *it;
        }
    }

    return NULL;
}

bool Library::showResource(string id) const
{
    LibraryResource* resource = findResource(id);

    if (resource == NULL)
    {
        cout << "查询失败：没有找到该资源。" << endl;
        return false;
    }

    resource->showInfo();
    return true;
}

void Library::showAllResources() const
{
    if (resources.empty())
    {
        cout << "当前没有资源。" << endl;
        return;
    }

    cout << "\n当前共有 " << resources.size()
         << " 个资源：" << endl;

    for (vector<LibraryResource*>::const_iterator it = resources.begin();
         it != resources.end(); ++it)
    {
        cout << "\n--------------------" << endl;
        (*it)->showInfo();
    }
}

bool Library::increaseResourceQuantity(string id, int amount)
{
    LibraryResource* resource = findResource(id);

    if (resource == NULL)
    {
        cout << "增加失败：没有找到该资源。" << endl;
        return false;
    }

    return resource->increaseQuantity(amount);
}

bool Library::decreaseResourceQuantity(string id, int amount)
{
    LibraryResource* resource = findResource(id);

    if (resource == NULL)
    {
        cout << "减少失败：没有找到该资源。" << endl;
        return false;
    }

    return resource->decreaseQuantity(amount);
}

bool Library::removeResource(string id)
{
    for (vector<LibraryResource*>::iterator it = resources.begin();
         it != resources.end(); ++it)
    {
        if ((*it)->getResourceId() == id)
        {
            if ((*it)->getBorrowedCount() > 0)
            {
                cout << "删除失败：该资源仍有借阅记录。" << endl;
                return false;
            }

            delete *it;
            resources.erase(it);

            cout << "资源删除成功！" << endl;
            return true;
        }
    }

    cout << "删除失败：没有找到该资源。" << endl;
    return false;
}

bool Library::addBorrower(Borrower* borrower)
{
    if (borrower == NULL)
    {
        cout << "添加失败：借阅人不能为空。" << endl;
        return false;
    }

    if (findBorrower(borrower->getBorrowerId()) != NULL)
    {
        cout << "添加失败：借阅人编号已经存在。" << endl;
        delete borrower;
        return false;
    }

    borrowers.push_back(borrower);

    if (!g_silentLoad)
    {
        cout << borrower->getRole()
             << "添加成功！" << endl;
    }

    return true;
}

// const_iterator 从 begin 到 end；end 是哨兵用 != 判断；*it 是 Borrower*
Borrower* Library::findBorrower(string id) const
{
    for (vector<Borrower*>::const_iterator it = borrowers.begin();
         it != borrowers.end(); ++it)
    {
        if ((*it)->getBorrowerId() == id)
        {
            return *it;
        }
    }

    return NULL;
}

bool Library::modifyBorrower(
    string id,
    string name,
    string department,
    int maxBorrowCount)
{
    Borrower* borrower = findBorrower(id);

    if (borrower == NULL)
    {
        cout << "修改失败：没有找到该借阅人。" << endl;
        return false;
    }

    borrower->modifyInfo(
        name,
        department,
        maxBorrowCount
    );

    cout << "借阅人信息修改成功！" << endl;
    return true;
}

bool Library::removeBorrower(string id)
{
    for (vector<Borrower*>::iterator it = borrowers.begin();
         it != borrowers.end(); ++it)
    {
        if ((*it)->getBorrowerId() == id)
        {
            if ((*it)->getBorrowedCount() > 0)
            {
                cout << "删除失败：该借阅人还有未归还资源。"
                     << endl;
                return false;
            }

            delete *it;
            borrowers.erase(it);

            cout << "借阅人删除成功！" << endl;
            return true;
        }
    }

    cout << "删除失败：没有找到该借阅人。" << endl;
    return false;
}

void Library::showBorrower(string id) const
{
    Borrower* borrower = findBorrower(id);

    if (borrower == NULL)
    {
        cout << "没有找到该借阅人。" << endl;
        return;
    }

    borrower->showInfo();
}

void Library::showAllBorrowers() const
{
    if (borrowers.empty())
    {
        cout << "当前没有借阅人。" << endl;
        return;
    }

    for (vector<Borrower*>::const_iterator it = borrowers.begin();
         it != borrowers.end(); ++it)
    {
        cout << "\n====================" << endl;

        // 通过基类指针调用虚函数
        (*it)->showInfo();
    }
}

// [答辩3] 写资源文件：版本头 + 资源数量 + 各子类专属字段
bool Library::saveResources(string fileName) const
{
    ofstream out(fileName.c_str());

    if (!out)
    {
        cout << "资源文件打开失败。" << endl;
        return false;
    }

    out << "LIBRARY_RESOURCES_V1" << endl;

    out << resources.size() << endl;

    for (vector<LibraryResource*>::const_iterator it = resources.begin();
         it != resources.end(); ++it)
    {
        PrintedBook* book =
            dynamic_cast<PrintedBook*>(*it);

        Magazine* magazine =
            dynamic_cast<Magazine*>(*it);

        ElectronicResource* electronic =
            dynamic_cast<ElectronicResource*>(*it);

        if (book != NULL)
        {
            out << "BOOK" << endl;
            out << book->getResourceId() << endl;
            out << book->getName() << endl;
            out << book->getPublisher() << endl;
            out << book->getIsbn() << endl;
            out << book->getAuthor() << endl;
            out << book->getTotalQuantity() << endl;
        }
        else if (magazine != NULL)
        {
            out << "MAGAZINE" << endl;
            out << magazine->getResourceId() << endl;
            out << magazine->getName() << endl;
            out << magazine->getPublisher() << endl;
            out << magazine->getIssueNumber() << endl;
            out << magazine->getPublicationCycle() << endl;
            out << magazine->getTotalQuantity() << endl;
        }
        else if (electronic != NULL)
        {
            out << "ELECTRONIC" << endl;
            out << electronic->getResourceId() << endl;
            out << electronic->getName() << endl;
            out << electronic->getPublisher() << endl;
            out << electronic->getFileFormat() << endl;
            out << electronic->getAccessAddress() << endl;
            out << electronic->getAuthorizationType() << endl;
            out << electronic->getTotalQuantity() << endl;
        }
    }

    out.close();
    return true;
}

// [答辩3] 写借阅文件：版本头 + 借阅人数量 + 各人的借阅记录
bool Library::saveLoans(string fileName) const
{
    ofstream out(fileName.c_str());

    if (!out)
    {
        cout << "借阅文件打开失败。" << endl;
        return false;
    }

    out << "LIBRARY_LOANS_V1" << endl;

    out << borrowers.size() << endl;

    //写入借阅记录
    for (vector<Borrower*>::const_iterator it = borrowers.begin();
         it != borrowers.end(); ++it)
    {
        (*it)->saveBorrowedInfo(out);
    }

    out.close();

    cout << "数据保存成功！" << endl;
    return true;
}

// [答辩3] 读资源文件：校验版本 → clearData → 按标记 new 回子类
bool Library::loadResources(string fileName)
{
    ifstream in(fileName.c_str());

    if (!in)
    {
        return false;
    }

    string version;
    getline(in, version);

    if (version != "LIBRARY_RESOURCES_V1")
    {
        cout << "资源文件版本不匹配。" << endl;
        in.close();
        return false;
    }

    clearData();

    int resourceCount;

    if (!readInteger(in, resourceCount))
    {
        cout << "读取失败：资源数据错误。" << endl;
        in.close();
        return false;
    }

    for (int i = 0; i < resourceCount; i++)
    {
        string type;
        string id;
        string name;
        string publisher;
        string firstInfo;
        string secondInfo;
        string thirdInfo;
        int quantity;

        getline(in, type);
        getline(in, id);
        getline(in, name);
        getline(in, publisher);

        if (type == "BOOK")
        {
            getline(in, firstInfo); //ISBN
            getline(in, secondInfo); //作者
            readInteger(in, quantity);

            resources.push_back(
                // [答辩1] 读档还原：纸质图书
                new PrintedBook(
                    id,
                    name,
                    publisher,
                    firstInfo,
                    secondInfo,
                    quantity
                )
            );
        }
        else if (type == "MAGAZINE")
        {
            getline(in, firstInfo); //期号
            getline(in, secondInfo); //出版日期
            readInteger(in, quantity);

            resources.push_back(
                new Magazine(
                    id,
                    name,
                    publisher,
                    firstInfo,
                    secondInfo,
                    quantity
                )
            );
        }
        else if (type == "ELECTRONIC")
        {
            getline(in, firstInfo); //文件格式
            getline(in, secondInfo); //访问地址
            getline(in, thirdInfo); //授权方式
            readInteger(in, quantity);

            resources.push_back(
                new ElectronicResource(
                    id,
                    name,
                    publisher,
                    firstInfo,
                    secondInfo,
                    thirdInfo,
                    quantity
                )
            );
        }
    }

    in.close();
    return true;
}

// [答辩3] 读借阅文件：校验版本 → 读借阅人 → 按编号找回资源恢复借阅关系
bool Library::loadLoans(string fileName,
                        bool silent, //恢复借阅状态时，是否抑制借阅操作产生的提示
                        bool showResult)
{
    ifstream in(fileName.c_str());

    if (!in)
    {
        return false;
    }

    string version;
    getline(in, version);

    bool oldVersion = false;

    if (version == "LIBRARY_LOANS_V2")
    {
        oldVersion = true;

        cout << "提示：读取的是旧版借阅数据，"
             << "旧借阅记录没有日期信息。"
             << endl;
    }
    else if (version != "LIBRARY_LOANS_V1")
    {
        cout << "借阅文件版本不匹配。" << endl;
        in.close();
        return false;
    }

    int borrowerCount;

    if (!readInteger(in, borrowerCount))
    {
        cout << "读取失败：借阅人数据错误。" << endl;
        in.close();
        return false;
    }

    bool previousSilent = g_silentLoad; // 记住原来的状态
    g_silentLoad = silent; // 按 loadData 的 silent 参数设置新状态

    for (int i = 0; i < borrowerCount; i++)
    {
        string role;
        string id;
        string name;
        string department;
        int maxCount;
        int borrowedCount;

        getline(in, role);
        getline(in, id);
        getline(in, name);
        getline(in, department);

        if (!readInteger(in, maxCount))
        {
            in.close();
            return false;
        }

        if (!readInteger(in, borrowedCount))
        {
            in.close();
            return false;
        }

        Borrower* borrower = NULL;

        if (role == "学生")
        {
            // [答辩1] 读档还原：学生
            borrower = new Student(
                id,
                name,
                department,
                maxCount
            );
        }
        else
        {
            // [答辩1] 读档还原：教师
            borrower = new Teacher(
                id,
                name,
                department,
                maxCount
            );
        }

        if (!addBorrower(borrower))
        {
            continue;
        }

        Borrower* savedBorrower =
            findBorrower(id);

//逐条读取借阅记录
        for (int j = 0; j < borrowedCount; j++)
        {
            string resourceId;
            getline(in, resourceId);

            long long borrowValue = 0;
            long long dueValue = 0;

            if (!oldVersion)
            {
                string borrowLine;
                string dueLine;

                getline(in, borrowLine);
                getline(in, dueLine);

                stringstream borrowStream(borrowLine);
                stringstream dueStream(dueLine);

                borrowStream >> borrowValue;
                dueStream >> dueValue;
            }

            LibraryResource* resource =
                findResource(resourceId);

            if (savedBorrower != NULL &&
                resource != NULL &&
                resource->borrow())
            { 
                //[答辩3]资源和日期放回借阅人的借阅列表
                savedBorrower->restoreBorrowedResource(
                    resource,
                    static_cast<time_t>(borrowValue),
                    static_cast<time_t>(dueValue)
                );
            }
        }
    }

    in.close();

    g_silentLoad = previousSilent;

    if (showResult)
    {
        cout << "数据读取成功！" << endl;
    }

    return true;
}
