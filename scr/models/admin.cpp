#include "models/admin.h"

Admin::Admin(string username, string pass): User(username, pass, "admin") {}

string Admin::getRole(){
    return "admin";
}