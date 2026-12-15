#include "Book.h"
#include "Employee.h"
#include "Map.h"
#include <iostream>

typedef unsigned int ID;
typedef Map<ID, Employee> Database;
typedef Map<std::string, Book> Library;

using namespace std;

void addEmployees(Database &database);
void modifyEmployees(Database &database);
void printTestResult(const string &testName, bool passed);
void testDuplicateKeyIsRejected();
void testMissingKeyReturnsNull();
void demonstrateLibrary();

int main()
{
	Database database;
	addEmployees(database);

	Database newDatabase = database;
	newDatabase.add(830505432, Employee("Ewa Nowak", "charwoman", 43));
	modifyEmployees(newDatabase);

	cout << "Original database:" << endl
		 << database << endl;
	cout << "Modified database:" << endl
		 << newDatabase << endl;

	database = newDatabase;

	cout << "Database after the assignment:" << endl
		 << database << endl;

	testDuplicateKeyIsRejected();
	testMissingKeyReturnsNull();
	demonstrateLibrary();
}

void addEmployees(Database &database)
{
	database.add(761028073, Employee("Jan Kowalski", "salesman", 28));
	database.add(510212881, Employee("Adam Nowak", "storekeeper", 54));
	database.add(730505129, Employee("Anna Zaradna", "secretary", 32));
}

void modifyEmployees(Database &database)
{
	Employee *employeePtr;

	employeePtr = database.find(510212881);
	employeePtr->position = "salesman";

	employeePtr = database.find(761028073);
	employeePtr->age = 29;
}

void printTestResult(const string &testName, bool passed)
{
	cout << testName << ": " << (passed ? "PASSED" : "FAILED") << endl;
}

void testDuplicateKeyIsRejected()
{
	Database database;
	bool addedFirst = database.add(761028073, Employee("Jan Kowalski", "salesman", 28));
	bool addedSecond = database.add(761028073, Employee("Adam Nowak", "storekeeper", 54));
	Employee *found = database.find(761028073);
	bool originalKept = found != nullptr && found->fullName == "Jan Kowalski";
	printTestResult("duplicate key is rejected", addedFirst && !addedSecond && originalKept);
}

void testMissingKeyReturnsNull()
{
	Database emptyDatabase;
	Database database;
	addEmployees(database);
	printTestResult("missing key in empty database", emptyDatabase.find(999999999) == nullptr);
	printTestResult("missing key in filled database", database.find(999999999) == nullptr);
}

void demonstrateLibrary()
{
	Library library;
	library.add("A Tale of Two Cities", Book("Charles Dickens", "historical novel", 612, Book::Status::onBookshelf));
	library.add("Animal Farm", Book("George Orwell", "dystopia", 412, Book::Status::onBookshelf));
	library.add("The Hobbit", Book("J.R.R. Tolkien", "fantasy", 310, Book::Status::onBookshelf));

	library.find("The Hobbit")->status = Book::Status::borrowed;

	cout << "Library:" << endl
		 << library << endl;
}
