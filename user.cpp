#include <iostream>
#include "user.h"
using namespace std;

User::User(string username, string pass, string role){
    taikhoan=username;
    matkhau=pass;
    chucvu=role;
}

bool User::baomat(string username, string pass){
    if(taikhoan==username && matkhau==pass){
        return true;
    }
    return false;
}

string User::getUser() const{
    return taikhoan;
}

string User::getPassWord() const{
    return matkhau;
}