#include <iostream>

#include "account.h"

using namespace std;

Account::Account()
{
}

Account::Account(string u, string p, string r, string id)
{
    username = u;
    password = p;
    role = r;
    readerId = id;
}

AccountManager::AccountManager(string file)
{
    fileName = file;
}

// [答辩3]读取账号文件：文件不存在时创建默认管理员；旧格式整体迁移为显式角色，不按用户名判断权限
bool AccountManager::load()
{
    ifstream in(fileName.c_str());

    if (!in)
    {
        accounts.clear();
        accounts.push_back(Account("admin", "123456", "ADMIN", ""));

        cout << "首次运行，已创建默认管理员账号。" << endl;
        cout << "用户名：admin，密码：123456" << endl;

        return save();
    }

    string version;
    getline(in, version);

    accounts.clear();

    if (version == "ACCOUNTS_V1")
    {
        while (true)
        {
            string role;
            string username;
            string password;
            string readerId;

            if (!getline(in, role))
            {
                break;
            }

            if (!getline(in, username) ||
                !getline(in, password) ||
                !getline(in, readerId))
            {
                break;
            }

            accounts.push_back(
                Account(username, password, role, readerId)
            );
        }
    }
    else
    {
        in.close();
        in.open(fileName.c_str());// 重开文件，把读位置重置到开头

        string username;
        string password;

        while (getline(in, username))
        {
            if (!getline(in, password))
            {
                break;
            }

            accounts.push_back(
                Account(username, password, "ADMIN", "")
            );
        }

        in.close();

        if (save())
        {
            cout << "账号文件已升级为带角色的新格式。" << endl;
        }

        return true;
    }

    in.close();
    return true;
}

// [答辩3] 账号文件写入：ACCOUNTS_V1 + 角色/用户名/密码/读者编号
bool AccountManager::save() const
{
    ofstream out(fileName.c_str());

    if (!out)
    {
        cout << "账号文件保存失败。" << endl;
        return false;
    }

    out << "ACCOUNTS_V1" << endl;

    for (size_t i = 0; i < accounts.size(); i++)
    {
        out << accounts[i].role << endl;
        out << accounts[i].username << endl;
        out << accounts[i].password << endl;
        out << accounts[i].readerId << endl;
    }

    out.close();
    return true;
}

// 登录校验：返回匹配账号的副本，未知角色一律拒绝
const Account* AccountManager::login(
    const string& username,
    const string& password) const
{
    for (size_t i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].username == username &&
            accounts[i].password == password &&
            (accounts[i].role == "ADMIN" ||
             accounts[i].role == "READER"))
        {
            return &accounts[i];
        }
    }

    return NULL;
}

// 检查读者编号是否已被账号绑定，用于保证一个借阅人只能有一个账号
bool AccountManager::hasReaderId(const string& readerId) const
{
    if (readerId.empty())
    {
        return false;
    }

    for (size_t i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].readerId == readerId)
        {
            return true;
        }
    }

    return false;
}

// 新增账号：管理员或读者；读者账号必须关联已存在的读者编号（存在性由调用方校验），且不能被其他账号绑定
bool AccountManager::addAccount(
    const string& username,
    const string& password,
    const string& role,
    const string& readerId)
{
    if (username.empty() || password.empty())
    {
        cout << "添加失败：用户名和密码不能为空。" << endl;
        return false;
    }

    if (role != "ADMIN" && role != "READER")
    {
        cout << "添加失败：角色只能是 ADMIN 或 READER。" << endl;
        return false;
    }

    if (role == "READER" && readerId.empty())
    {
        cout << "添加失败：读者账号必须关联读者编号。" << endl;
        return false;
    }

    for (size_t i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].username == username)
        {
            cout << "添加失败：用户名已存在。" << endl;
            return false;
        }
    }

    if (hasReaderId(readerId))
    {
        cout << "添加失败：该读者编号已被其他账号绑定。" << endl;
        return false;
    }

    accounts.push_back(
        Account(username, password, role, readerId)
    );

    save();
    cout << "账号添加成功。" << endl;
    return true;
}

// 删除账号：不允许删除当前账号，也不允许删除最后一个管理员
bool AccountManager::removeAccount(const string& username)
{
    for (size_t i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].username == username)
        {
            if (accounts[i].role == "ADMIN" && adminCount() <= 1)
            {
                cout << "删除失败：不能删除最后一个管理员账号。" << endl;
                return false;
            }

            accounts.erase(accounts.begin() + i);
            save();
            cout << "账号删除成功。" << endl;
            return true;
        }
    }

    cout << "删除失败：没有找到该账号。" << endl;
    return false;
}

// 修改密码：需要验证原密码
bool AccountManager::changePassword(
    const string& username,
    const string& oldPassword,
    const string& newPassword)
{
    for (size_t i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].username == username)
        {
            if (accounts[i].password != oldPassword)
            {
                cout << "修改失败：原密码错误。" << endl;
                return false;
            }

            if (newPassword.empty())
            {
                cout << "修改失败：新密码不能为空。" << endl;
                return false;
            }

            accounts[i].password = newPassword;
            save();
            cout << "密码修改成功。" << endl;
            return true;
        }
    }

    cout << "修改失败：没有找到该账号。" << endl;
    return false;
}

// 管理员重置指定账号密码：不需要原密码
bool AccountManager::setPassword(
    const string& username,
    const string& newPassword)
{
    if (newPassword.empty())
    {
        cout << "重置失败：新密码不能为空。" << endl;
        return false;
    }

    for (size_t i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].username == username)
        {
            accounts[i].password = newPassword;
            save();
            cout << "密码重置成功。" << endl;
            return true;
        }
    }

    cout << "重置失败：没有找到该账号。" << endl;
    return false;
}

// 查看账号列表：不显示密码
void AccountManager::showAllAccounts() const
{
    if (accounts.empty())
    {
        cout << "当前没有账号。" << endl;
        return;
    }

    for (size_t i = 0; i < accounts.size(); i++)
    {
        cout << "用户名：" << accounts[i].username
             << "，角色：" << accounts[i].role
             << "，关联读者编号：" << accounts[i].readerId
             << endl;
    }
}

// 统计管理员数量，用于保护最后一个管理员账号
int AccountManager::adminCount() const
{
    int count = 0;

    for (size_t i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].role == "ADMIN")
        {
            count++;
        }
    }

    return count;
}
