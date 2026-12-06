#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>
#include <fstream>

using namespace std;

// 登录账号：与读者资料分离。role 取值为 ADMIN 或 READER，readerId 为关联的学生/教师编号
struct Account
{
    string username;
    string password;
    string role;
    string readerId;

    Account();
    Account(string u, string p, string r, string id);
};

// 账号管理：负责账号文件读写、登录校验、账号增删与密码维护
class AccountManager
{
private:
    vector<Account> accounts;
    string fileName;

public:
    explicit AccountManager(string file);

    bool load();
    bool save() const;

    const Account* login(const string& username, const string& password) const;
    bool addAccount(const string& username, const string& password,
                    const string& role, const string& readerId);
    // 检查读者编号是否已被账号绑定，一个借阅人只能有一个账号
    bool hasReaderId(const string& readerId) const;
    bool removeAccount(const string& username);
    bool changePassword(const string& username, const string& oldPassword,
                        const string& newPassword);
    bool setPassword(const string& username, const string& newPassword);
    void showAllAccounts() const;
    int adminCount() const;
};

#endif
