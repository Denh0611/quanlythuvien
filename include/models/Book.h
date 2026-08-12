#ifndef BOOK_H
#define BOOK_H

#include <string>

class Book {
private:
    std::string id;
    std::string title;
    std::string author;
    std::string category;
    std::string publisher;
    int year;
    int quantity;
    int available;
    std::string description;

public:
    Book();
    Book(std::string id, std::string title, std::string author, std::string category,
         std::string publisher, int year, int quantity, std::string description = "");

    bool borrowCopy();
    void returnCopy();
    bool isAvailable() const;

    std::string getId() const { return id; }
    void setId(const std::string& newId) { id = newId; }

    std::string getTitle() const { return title; }
    void setTitle(const std::string& t) { title = t; }

    std::string getAuthor() const { return author; }
    void setAuthor(const std::string& a) { author = a; }

    std::string getCategory() const { return category; }
    void setCategory(const std::string& c) { category = c; }

    std::string getPublisher() const { return publisher; }
    void setPublisher(const std::string& p) { publisher = p; }

    int getYear() const { return year; }
    void setYear(int y) { year = y; }

    int getQuantity() const { return quantity; }
    void setQuantity(int q) { quantity = q; }

    int getAvailable() const { return available; }
    void setAvailable(int a) { available = a; }

    std::string getDescription() const { return description; }
    void setDescription(const std::string& d) { description = d; }
};

#endif