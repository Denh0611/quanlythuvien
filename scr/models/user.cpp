#include "models/user.h"

User::User(string username, string pass, string role)
    : taikhoan(username), matkhau(pass), chucvu(role) {}

bool User::authenticate(string username, string pass) {
    return (taikhoan == username && matkhau == pass);
}

string User::getUsername() const { return taikhoan; }
string User::getPassword() const { return matkhau; }
string User::getRoleStr() const { return chucvu; }