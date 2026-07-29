#ifndef LIBRARIAN_H
#define LIBRARIAN_H
#include "models/user.h"

class Librarian: public User{
    public:
    Librarian(string username, string pass);
    string getRole() override;
};
#endif