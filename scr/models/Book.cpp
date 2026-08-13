#include "models/Book.h"

Book::Book() : year(0), quantity(0), available(0), description("") {}

Book::Book(std::string id, std::string title, std::string author, std::string category,
           std::string publisher, int year, int quantity, std::string description)
    : id(id), title(title), author(author), category(category),
      publisher(publisher), year(year), quantity(quantity), available(quantity), description(description) {}

bool Book::borrowCopy() {
    if (isAvailable()) {
        available--;
        return true;
    }
    return false;
}

void Book::returnCopy() {
    if (available < quantity) {
        available++;
    }
}

bool Book::isAvailable() const {
    return available > 0;
}