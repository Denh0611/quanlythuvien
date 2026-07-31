#ifndef ADMIN_H
#define ADMIN_H
#include "models/user.h"

class Admin: public User{
    public:
    Admin(string username, string pass);
    string getRole() override;
};
#endif