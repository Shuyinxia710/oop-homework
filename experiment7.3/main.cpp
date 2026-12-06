#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>

#include "account.h"
#include "library.h"
#include "printedbook.h"
#include "magazine.h"
#include "electronicresource.h"
#include "student.h"
#include "teacher.h"

using namespace std;

// [答辩3] 资源与借阅记录分两个文件存放
const string RESOURCE_FILE = "resources.txt";
const string LOAN_FILE = "loans.txt";
const string ACCOUNT_FILE = "users.txt";

// 清理输入流：配合 cin >> 与 getline 混用，避免残留换行
void clearInput()
{
    cin.clear();
    cin.ignore(
        numeric_limits<streamsize>::max(),
        '\n'
    );
}

// 读取整数并校验，非法输入不进入业务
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

// 读取正整数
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

// 读取整行字符串，跳过前导空白
string readString(const string& prompt)
{
    string value;

    cout << prompt;
    getline(cin >> ws, value);

    return value;
}

// 权限判断：管理员权限只认账号里显式保存的 ADMIN 角色
bool isAdmin(const Account& account)
{
    return account.role == "ADMIN";
}

// 权限判断：读者权限只认账号里显式保存的 READER 角色
bool isReader(const Account& account)
{
    return account.role == "READER";
}

// 登录：由账号管理器校验密码，登录结果携带角色和关联读者编号
bool doLogin(AccountManager& manager, Account& current)
{
    cout << "\n========== 用户登录 ==========" << endl;

    string username = readString("用户名：");
    string password = readString("密码：");

    // [答辩2] 登录校验：取出账号的角色和关联读者编号
    const Account* found = manager.login(username, password);

    if (found == NULL)
    {
        cout << "登录失败：用户名或密码错误。" << endl;
        return false;
    }

    current = *found;

    cout << "登录成功！当前身份："
         << (isAdmin(current) ? "管理员" : "读者") << endl;

    if (isReader(current))
    {
        cout << "关联读者编号：" << current.readerId << endl;
    }

    return true;
}

// 管理员菜单：只展示图书馆管理和读者管理功能
void showAdminMenu()
{
    cout << "\n====================================" << endl;
    cout << "      图书馆借阅管理系统（管理员）" << endl;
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
    cout << "10. 查看所有借阅人（全体借阅情况）" << endl;
    cout << "11. 账号管理" << endl;
    cout << "12. 修改我的密码" << endl;
    cout << "13. 保存数据" << endl;
    cout << "14. 重新读取数据" << endl;
    cout << "0. 保存并退出" << endl;
    cout << "====================================" << endl;
}

// 读者菜单：只能查看资源、借还自己的书、查看自己的记录、改密码
void showReaderMenu()
{
    cout << "\n====================================" << endl;
    cout << "      图书馆借阅管理系统（读者）" << endl;
    cout << "====================================" << endl;
    cout << "1. 查看某一资源" << endl;
    cout << "2. 查看所有资源" << endl;
    cout << "3. 借阅资源" << endl;
    cout << "4. 归还资源" << endl;
    cout << "5. 查看我的借阅记录" << endl;
    cout << "6. 修改我的密码" << endl;
    cout << "0. 保存并退出" << endl;
    cout << "====================================" << endl;
}

// 账号管理子菜单：管理员创建/查看/删除账号、重置密码
void showAccountMenu()
{
    cout << "\n---------- 账号管理 ----------" << endl;
    cout << "1. 创建账号（ADMIN 或 READER）" << endl;
    cout << "2. 查看所有账号" << endl;
    cout << "3. 删除账号" << endl;
    cout << "4. 重置账号密码" << endl;
    cout << "0. 返回上级菜单" << endl;
}

// 资源子类选择点：按 type new 出对应子类，返回基类指针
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

// 修改本人密码：验证原密码后更新账号文件，并同步当前登录账号
void changeOwnPassword(AccountManager& manager, Account& current)
{
    string oldPassword = readString("原密码：");
    string newPassword = readString("新密码：");

    if (manager.changePassword(
            current.username, oldPassword, newPassword))
    {
        current.password = newPassword;
    }
}

// 账号管理：读者账号必须关联已存在的学生/教师编号，账号资料与读者资料分开保存
void manageAccounts(
    Library& library,
    AccountManager& manager,
    const Account& current)
{
    int choice;

    do
    {
        showAccountMenu();
        choice = readInt("请选择账号管理功能：");

        if (choice == 0)
        {
            break;
        }

        if (choice == 1)
        {
            string username = readString("用户名：");
            string password = readString("密码：");
            string role = readString("角色（ADMIN/READER）：");

            for (size_t i = 0; i < role.size(); i++)
            {
                role[i] = static_cast<char>(toupper(role[i]));
            }

            string readerId;

            if (role == "READER")
            {
                readerId = readString("关联读者编号（学号/工号）：");

                if (library.findBorrower(readerId) == NULL)
                {
                    cout << "创建失败：没有找到该读者，请先添加学生或教师。"
                         << endl;
                    break;
                }
            }

            manager.addAccount(
                username, password, role, readerId
            );
        }
        else if (choice == 2)
        {
            manager.showAllAccounts();
        }
        else if (choice == 3)
        {
            string username = readString("要删除的用户名：");

            if (username == current.username)
            {
                cout << "删除失败：不能删除当前登录的账号。" << endl;
                break;
            }

            manager.removeAccount(username);
        }
        else if (choice == 4)
        {
            string username = readString("要重置的用户名：");
            string newPassword = readString("新密码：");

            manager.setPassword(username, newPassword);
        }
        else
        {
            cout << "选项不存在，请重新输入。" << endl;
        }

    } while (choice != 0);
}

// 管理员功能分发：进入前再次校验 ADMIN 角色，不依赖菜单隐藏
void handleAdminChoice(
    Library& library,
    AccountManager& manager,
    Account& current,
    int choice)
{
    if (!isAdmin(current))
    {
        cout << "权限不足：仅管理员可执行管理操作。" << endl;
        return;
    }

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

    case 2:
        id = readString("资源编号：");
        amount = readPositiveInt("增加数量：");

        if (!library.increaseResourceQuantity(id, amount))
        {
            cout << "修改失败。" << endl;
        }
        break;

    case 3:
        id = readString("资源编号：");
        library.showResource(id);
        break;

    case 4:
        library.showAllResources();
        break;

    case 5:
        id = readString("要删除的资源编号：");
        library.removeResource(id);
        break;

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

    case 7:
        id = readString("借阅人编号：");

        if (library.findBorrower(id) == NULL)
        {
            cout << "修改失败：没有找到该借阅人。" << endl;
            break;
        }

        name = readString("新的姓名：");
        department = readString("新的院系：");
        maxCount = readPositiveInt("新的最大借阅数量：");

        library.modifyBorrower(
            id, name, department, maxCount
        );
        break;

    case 8:
        id = readString("要删除的借阅人编号：");
        library.removeBorrower(id);
        break;

    case 9:
        id = readString("借阅人编号：");
        library.showBorrower(id);
        break;

    case 10:
        library.showAllBorrowers();
        break;

    case 11:
        manageAccounts(library, manager, current);
        break;

    case 12:
        changeOwnPassword(manager, current);
        break;

    case 13:
        // [答辩3] 手动保存：资源文件和借阅文件各存一次
        library.saveResources(RESOURCE_FILE);
        library.saveLoans(LOAN_FILE);
        break;

    case 14:
        // [答辩3] 手动重新读取：必须先读资源再读借阅
        library.loadResources(RESOURCE_FILE);
        library.loadLoans(LOAN_FILE, true, true);
        break;

    default:
        cout << "选项不存在，请重新输入。" << endl;
        break;
    }
}

// [答辩2] 读者功能分发
void handleReaderChoice(
    Library& library,
    AccountManager& manager,
    Account& current,
    int choice)
{
    if (!isReader(current))
    {
        cout << "权限不足：借阅业务请使用读者账号登录。" << endl;
        return;
    }

    string id;
    string resourceId;

    switch (choice)
    {
    case 1:
        id = readString("资源编号：");
        library.showResource(id);
        break;

    case 2:
        // [答辩2] 查看全部资源
        library.showAllResources();
        break;

    case 3:
    {
        // [答辩2] 用账号关联的读者编号找到借阅人对象
        Borrower* borrower =
            library.findBorrower(current.readerId);

        if (borrower == NULL)
        {
            cout << "借阅失败：账号关联的读者资料不存在。"
                 << endl;
            break;
        }

        resourceId = readString("资源编号：");
        // [答辩2] 读入资源编号，随后调用 borrowResource
        borrower->borrowResource(library, resourceId);
        break;
    }

    case 4:
    {
        Borrower* borrower =
            library.findBorrower(current.readerId);

        if (borrower == NULL)
        {
            cout << "归还失败：账号关联的读者资料不存在。"
                 << endl;
            break;
        }

        resourceId = readString("资源编号：");
        borrower->returnResource(resourceId);
        break;
    }

    case 5:
        library.showBorrower(current.readerId);
        break;

    case 6:
        changeOwnPassword(manager, current);
        break;

    default:
        cout << "选项不存在，请重新输入。" << endl;
        break;
    }
}

// [答辩2] 程序主线：加载数据 → 登录 → 按角色分流菜单 → 退出保存
int main()
{
    Library library;
    // [答辩3] 启动加载：先读资源，再读借阅（借记录要按编号找回资源）
    library.loadResources(RESOURCE_FILE);
    library.loadLoans(LOAN_FILE, true, false);

    AccountManager accountManager(ACCOUNT_FILE);

    if (!accountManager.load())
    {
        cout << "账号数据加载失败，系统退出。" << endl;
        return 0;
    }

    Account current;

    if (!doLogin(accountManager, current))
    {
        return 0;
    }

    int choice;

    //管理员读者界面分流
    while (true)
    {
        if (isAdmin(current))
        {
            showAdminMenu();
        }
        else
        {
            showReaderMenu();
        }

        choice = readInt("请选择功能：");

        if (choice == 0)
        {
            library.saveResources(RESOURCE_FILE);
            library.saveLoans(LOAN_FILE);
            cout << "数据已保存，系统退出。" << endl;
            break;
        }
       //再次判断身份，处理菜单操作。
        if (isAdmin(current))
        {
            handleAdminChoice(
                library, accountManager, current, choice
            );
        }
        else
        {
            handleReaderChoice(
                library, accountManager, current, choice
            );
        }
    }

    return 0;
}
