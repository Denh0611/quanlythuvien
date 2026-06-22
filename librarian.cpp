#include "user.h"
#include "librarian.h"
#include <iostream>
using namespace std;

Librarian::Librarian(string username,string pass):User(username,pass,"librarian"){}

string Librarian::getRole(){
    return "librarian";
}