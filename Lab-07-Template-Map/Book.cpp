#include "Book.h"

Book::Book(const std::string& author, const std::string& category,
		   int numberOfPages, Status status)
	: author(author), category(category), numberOfPages(numberOfPages),
	  status(status)
{
}

std::string Book::statusToString(Status status)
{
	return status == Status::onBookshelf ? "on the bookshelf" : "borrowed";
}

std::ostream &operator<<(std::ostream &out, const Book &book)
{
    out << book.author << ", " << book.category << ", " << book.numberOfPages
        << " pages, " << Book::statusToString(book.status);
    return out;
}
