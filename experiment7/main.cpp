#include <iostream>
#include <string>
#include <limits>
#include <fstream>

#include "library.h"
#include "printedbook.h"
#include "magazine.h"
#include "electronicresource.h"
#include "student.h"
#include "teacher.h"

using namespace std;

const string DATA_FILE = "library_data.txt";
const string ACCOUNT_FILE = "users.txt";

void clearInput()
{
    cin.clear();
    cin.ignore(
        numeric_limits<streamsize>::max(),
        '\n'
    );
}

int readInt(const string& prompt)
{
    int value;

    while (true)
    {
        cout << prompt;

        if (cin >> value)
        {
            clearInput();
            return value;
        }

        cout << "请输入整数！" << endl;
        clearInput();
    }
}

int readPositiveInt(const string& prompt)
{
    int value;

    do
    {
        value = readInt(prompt);

        if (value <= 0)
        {
            cout << "请输入大于 0 的整数！" << endl;
        }
    } while (value <= 0);

    return value;
}

string readString(const string& prompt)
{
    string value;

    cout << prompt;
    getline(cin >> ws, value);

    return value;
}

bool login()
{
    ifstream in(ACCOUNT_FILE.c_str());

    if (!in)
    {
        ofstream out(ACCOUNT_FILE.c_str());

        if (!out)
        {
            cout << "无法创建用户文件。" << endl;
            return false;
        }

        out << "admin" << endl;
        out << "123456" << endl;
        out.close();

        in.clear();
        in.open(ACCOUNT_FILE.c_str());

        cout << "首次运行，已创建默认账户。" << endl;
        cout << "用户名：admin，密码：123456" << endl;
    }

    string username;
    string password;

    cout << "\n========== 用户登录 ==========" << endl;
    username = readString("用户名：");
    password = readString("密码：");

    string savedUsername;
    string savedPassword;

    while (getline(in, savedUsername))
    {
        if (!getline(in, savedPassword))
        {
            break;
        }

        if (username == savedUsername &&
            password == savedPassword)
        {
            cout << "登录成功！" << endl;
            in.close();
            return true;
        }
    }

    in.close();

    cout << "登录失败：用户名或密码错误。" << endl;
    return false;
}

void showMenu()
{
    cout << "\n====================================" << endl;
    cout << "        图书馆借阅管理系统" << endl;
    cout << "====================================" << endl;
    cout << "1. 添加图书或资源" << endl;
    cout << "2. 修改图书或资源数量" << endl;
    cout << "3. 查看某一资源" << endl;
    cout << "4. 查看所有资源" << endl;
    cout << "5. 删除资源" << endl;
    cout << "6. 添加学生或教师" << endl;
    cout << "7. 修改借阅人信息" << endl;
    cout << "8. 删除借阅人" << endl;
    cout << "9. 查看某个借阅人" << endl;
    cout << "10. 查看所有借阅人" << endl;
    cout << "11. 借阅资源" << endl;
    cout << "12. 归还资源" << endl;
    cout << "13. 保存数据" << endl;
    cout << "14. 重新读取数据" << endl;
    cout << "0. 保存并退出" << endl;
    cout << "====================================" << endl;
}

LibraryResource* createResource()
{
    int type;

    do
    {
        cout << "\n1. 纸质图书" << endl;
        cout << "2. 杂志" << endl;
        cout << "3. 电子资源" << endl;

        type = readInt("请选择资源类型：");

        if (type < 1 || type > 3)
        {
            cout << "类型错误，请重新选择。" << endl;
        }
    } while (type < 1 || type > 3);

    string id = readString("资源编号：");
    string name = readString("资源名称：");
    string publisher = readString("出版社或发布单位：");
    int quantity = readPositiveInt("资源数量：");

    if (type == 1)
    {
        string isbn = readString("ISBN：");
        string author = readString("作者：");

        return new PrintedBook(
            id, name, publisher,
            isbn, author, quantity
        );
    }

    if (type == 2)
    {
        string issue = readString("期号：");
        string cycle = readString("出版周期：");

        return new Magazine(
            id, name, publisher,
            issue, cycle, quantity
        );
    }

    string format = readString("文件格式：");
    string address = readString("访问地址：");
    string authorization = readString("授权方式：");

    return new ElectronicResource(
        id, name, publisher,
        format, address,
        authorization, quantity
    );
}

int main()
{
    if (!login())
    {
        return 0;
    }

    Library library;

    library.loadData(DATA_FILE);

    int choice;

    do
    {
        showMenu();
        choice = readInt("请选择功能：");

        string id;
        string name;
        string department;
        int maxCount;
        int amount;

        switch (choice)
        {
        case 1:
        {
            LibraryResource* resource = createResource();
            library.addResource(resource);
            break;
        }

//2. 修改图书或资源数量
        case 2:
            id = readString("资源编号：");
            amount = readPositiveInt("增加数量：");

            if (!library.increaseResourceQuantity(id, amount))
            {
                cout << "修改失败。" << endl;
            }

            break;
//3. 查看某一资源
        case 3:
            id = readString("资源编号：");
            library.showResource(id);
            break;

//4. 查看所有资源
        case 4:
            library.showAllResources();
            break;

        case 5:
            id = readString("要删除的资源编号：");
            library.removeResource(id);
            break;
//6. 添加学生或教师
        case 6:
        {
            int type = readInt(
                "1. 添加学生  2. 添加教师："
            );

            id = readString(
                type == 1 ? "学号：" : "工号："
            );

            name = readString("姓名：");
            department = readString("院系：");
            maxCount = readPositiveInt("最大借阅数量：");

            Borrower* borrower = NULL;

            if (type == 1)
            {
                borrower = new Student(
                    id, name, department, maxCount
                );
            }
            else if (type == 2)
            {
                borrower = new Teacher(
                    id, name, department, maxCount
                );
            }

            if (borrower != NULL)
            {
                library.addBorrower(borrower);
            }

            break;
        }

//"7. 修改借阅人信息"
        case 7:
            id = readString("借阅人编号：");
            name = readString("新的姓名：");
            department = readString("新的院系：");
            maxCount = readPositiveInt("新的最大借阅数量：");

            library.modifyBorrower(
                id, name, department, maxCount
            );

            break;

//8. 删除借阅人
        case 8:
            id = readString("要删除的借阅人编号：");
            library.removeBorrower(id);
            break;

//9. 查看某个借阅人
        case 9:
            id = readString("借阅人编号：");
            library.showBorrower(id);
            break;

//10. 查看所有借阅人
        case 10:
            library.showAllBorrowers();
            break;

//11. 借阅资源
        case 11:
        {
            id = readString("借阅人编号：");
            Borrower* borrower = library.findBorrower(id);

            if (borrower == NULL)
            {
                cout << "没有找到该借阅人。" << endl;
                break;
            }

            string resourceId =
                readString("资源编号：");

            borrower->borrowResource(
                library, resourceId
            );

            break;
        }

//12. 归还资源
        case 12:
        {
            id = readString("借阅人编号：");
            Borrower* borrower = library.findBorrower(id);

            if (borrower == NULL)
            {
                cout << "没有找到该借阅人。" << endl;
                break;
            }

            string resourceId =
                readString("资源编号：");

            borrower->returnResource(resourceId);

            break;
        }

//13. 保存数据
        case 13:
            library.saveData(DATA_FILE);
            break;

//14.重新读取数据 
        case 14:
            library.loadData(DATA_FILE);
            break;

//0. 保存并退出
        case 0:
            library.saveData(DATA_FILE);
            cout << "数据已保存，系统退出。" << endl;
            break;

        default:
            cout << "选项不存在，请重新输入。" << endl;
            break;
        }

    } while (choice != 0);

    return 0;
}
