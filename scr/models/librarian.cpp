#include "models/librarian.h"

Librarian::Librarian(string username,string pass): User(username,pass,"librarian") {}

string Librarian::getRole(){
    return "librarian";
}