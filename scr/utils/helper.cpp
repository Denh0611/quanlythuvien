#include "utils/helper.h"
#include <algorithm>

int Helpers::bookCounter = 0;
int Helpers::borrowerCounter = 0;

string Helpers::generateBookId() {
    bookCounter++;
    return "BK-" + to_string(bookCounter);
}

string Helpers::generateBorrowerId() {
    borrowerCounter++;
    return "BR-" + to_string(borrowerCounter);
}

string Helpers::toLower(const string& s) {
    string result = s;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

bool Helpers::containsIgnoreCase(const string& haystack, const string& needle) {
    string h = toLower(haystack);
    string n = toLower(needle);
    return h.find(n) != string::npos;
}