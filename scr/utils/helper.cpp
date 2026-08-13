#include "utils/helper.h"
#include <algorithm>
#include <QString>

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
    QString qstr = QString::fromStdString(s).toLower();
    return qstr.toStdString();
}

string Helpers::removeSpaces(const string& s) {
    string result;
    for (char c : s) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            result += c;
        }
    }
    return result;
}

string Helpers::removeVietnameseAccents(const string& s) {
    QString qstr = QString::fromStdString(s);
    static const struct { const char* accented; const char* plain; } map[] = {
        {"à", "a"}, {"á", "a"}, {"ả", "a"}, {"ã", "a"}, {"ạ", "a"},
        {"ă", "a"}, {"ằ", "a"}, {"ắ", "a"}, {"ẳ", "a"}, {"ẵ", "a"}, {"ặ", "a"},
        {"â", "a"}, {"ầ", "a"}, {"ấ", "a"}, {"ẩ", "a"}, {"ẫ", "a"}, {"ậ", "a"},
        {"À", "a"}, {"Á", "a"}, {"Ả", "a"}, {"Ã", "a"}, {"Ạ", "a"},
        {"Ă", "a"}, {"Ằ", "a"}, {"Ắ", "a"}, {"Ẳ", "a"}, {"Ẵ", "a"}, {"Ặ", "a"},
        {"Â", "a"}, {"Ầ", "a"}, {"Ấ", "a"}, {"Ẩ", "a"}, {"Ẫ", "a"}, {"Ậ", "a"},
        {"è", "e"}, {"é", "e"}, {"ẻ", "e"}, {"ẽ", "e"}, {"ẹ", "e"},
        {"ê", "e"}, {"ề", "e"}, {"ế", "e"}, {"ể", "e"}, {"ễ", "e"}, {"ệ", "e"},
        {"È", "e"}, {"É", "e"}, {"Ẻ", "e"}, {"Ẽ", "e"}, {"Ẹ", "e"},
        {"Ê", "e"}, {"Ề", "e"}, {"Ế", "e"}, {"Ể", "e"}, {"Ễ", "e"}, {"Ệ", "e"},
        {"ì", "i"}, {"í", "i"}, {"ỉ", "i"}, {"ĩ", "i"}, {"ị", "i"},
        {"Ì", "i"}, {"Í", "i"}, {"Ỉ", "i"}, {"Ĩ", "i"}, {"Ị", "i"},
        {"ò", "o"}, {"ó", "o"}, {"ỏ", "o"}, {"õ", "o"}, {"ọ", "o"},
        {"ô", "o"}, {"ồ", "o"}, {"ố", "o"}, {"ổ", "o"}, {"ỗ", "o"}, {"ộ", "o"},
        {"ơ", "o"}, {"ờ", "o"}, {"ớ", "o"}, {"ở", "o"}, {"ỡ", "o"}, {"ợ", "o"},
        {"Ò", "o"}, {"Ó", "o"}, {"Ỏ", "o"}, {"Õ", "o"}, {"Ọ", "o"},
        {"Ô", "o"}, {"Ồ", "o"}, {"Ố", "o"}, {"Ổ", "o"}, {"Ỗ", "o"}, {"Ộ", "o"},
        {"Ơ", "o"}, {"Ờ", "o"}, {"Ớ", "o"}, {"Ở", "o"}, {"Ỡ", "o"}, {"Ợ", "o"},
        {"ù", "u"}, {"ú", "u"}, {"ủ", "u"}, {"ũ", "u"}, {"ụ", "u"},
        {"ư", "u"}, {"ừ", "u"}, {"ứ", "u"}, {"ử", "u"}, {"ữ", "u"}, {"ự", "u"},
        {"Ù", "u"}, {"Ú", "u"}, {"Ủ", "u"}, {"Ũ", "u"}, {"Ụ", "u"},
        {"Ư", "u"}, {"Ừ", "u"}, {"Ứ", "u"}, {"Ử", "u"}, {"Ữ", "u"}, {"Ự", "u"},
        {"ỳ", "y"}, {"ý", "y"}, {"ỷ", "y"}, {"ỹ", "y"}, {"ỵ", "y"},
        {"Ỳ", "y"}, {"Ý", "y"}, {"Ỷ", "y"}, {"Ỹ", "y"}, {"Ỵ", "y"},
        {"đ", "d"}, {"Đ", "d"}
    };
    for (const auto& item : map) {
        qstr.replace(QString::fromUtf8(item.accented), QString::fromUtf8(item.plain));
    }
    return qstr.toStdString();
}

bool Helpers::containsIgnoreCase(const string& haystack, const string& needle) {
    string h = toLower(haystack);
    string n = toLower(needle);
    return h.find(n) != string::npos;
}

bool Helpers::containsNormalized(const string& haystack, const string& needle) {
    if (needle.empty()) return true;
    string h = removeSpaces(toLower(removeVietnameseAccents(haystack)));
    string n = removeSpaces(toLower(removeVietnameseAccents(needle)));
    if (n.empty()) return true;
    return h.find(n) != string::npos;
}