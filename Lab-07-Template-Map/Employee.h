#pragma once
#include <iostream>
#include <string>

class Employee
{
public:
    std::string fullName;
    std::string position;
    int age;

    Employee(const std::string &fullName, const std::string &position, int age);
};

std::ostream &operator<<(std::ostream &out, const Employee &employee);
