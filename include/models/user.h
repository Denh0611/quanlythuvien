#ifndef USER_H
#define USER_H
#include <string>
using namespace std;

class User {
private:
    string taikhoan;
    string matkhau;
    string chucvu;
public:
    User(string username, string pass, string role);
    bool authenticate(string username, string pass);
    virtual string getRole() = 0;
    string getUsername() const;
    string getPassword() const;
    string getRoleStr() const;
    virtual ~User() {}
};

#endif