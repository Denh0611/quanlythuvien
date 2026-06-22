#include "user.h"
#include "admin.h"
#include <iostream>
using namespace std;

Admin::Admin(string username, string pass):User(username, pass, "admin"){}

string Admin::getRole(){
    return "admin";
}