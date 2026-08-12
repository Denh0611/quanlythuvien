#ifndef HELPER_H
#define HELPER_H
#include <string>
using namespace std;

class Helpers {
private:
    static int bookCounter;
    static int borrowerCounter;
public:
    static string generateBookId();
    static string generateBorrowerId();
    static string toLower(const string& s);
    static string removeSpaces(const string& s);
    static string removeVietnameseAccents(const string& s);
    static bool containsIgnoreCase(const string& haystack, const string& needle);
    static bool containsNormalized(const string& haystack, const string& needle);
};

#endif