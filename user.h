#ifndef USER_H
#define USER_H
#include <string>
using namespace std;

class User{
    private:
    string taikhoan;
    string matkhau;
    string chucvu;
    public:
    User();
    User(string username, string pass, string role){
        taikhoan=username;
        matkhau=pass;
        chucvu=role;
    }
    virtual string getRole()=0;
    string getUser() const;
    string getPassWord() const;
    virtual ~User(){}
};

#endif