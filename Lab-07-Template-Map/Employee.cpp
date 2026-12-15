#include "Employee.h"
#include <iostream>

Employee::Employee(const std::string& fullName, const std::string& position,
				   int age)
	: fullName(fullName), position(position), age(age)
{
}

std::ostream& operator<<(std::ostream& out, const Employee& employee)
{
	out << employee.fullName << ", " << employee.position << ", "
		<< employee.age;
	return out;
}
