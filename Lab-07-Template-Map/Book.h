#pragma once
#include <iostream>
#include <string>

class Book
{
public:
    enum class Status
    {
        onBookshelf,
        borrowed
    };

    std::string author;
    std::string category;
    int numberOfPages;
    Status status;

    Book(const std::string &author, const std::string &category, int numberOfPages, Status status);

    static std::string statusToString(Status status);
};

std::ostream &operator<<(std::ostream &out, const Book &book);
