#ifndef MATRIX_EXCEPTIONS_H
#define MATRIX_EXCEPTIONS_H

#include <stdexcept>
#include <string>
#include <sstream>

class MatrixException : public std::runtime_error
{
public:
    explicit MatrixException(const std::string &message) : std::runtime_error(message) {}
};

class InvalidDimensionsException : public MatrixException
{
public:
    InvalidDimensionsException() : MatrixException("Matrix dimensions must be positive") {}
};

class IndexOutOfRangeException : public MatrixException
{
    static std::string buildMessage(int row, int column)
    {
        std::ostringstream output;
        output << "Matrix index is out of range: (" << row << ", " << column << ")";
        return output.str();
    }

public:
    IndexOutOfRangeException(int row, int column) : MatrixException(buildMessage(row, column)) {}
};

class SizeMismatchException : public MatrixException
{
public:
    SizeMismatchException() : MatrixException("Matrices must have the same size") {}
};

class MultiplicationMismatchException : public MatrixException
{
public:
    MultiplicationMismatchException()
        : MatrixException("Left column count must equal right row count") {}
};

class ReadFailureException : public MatrixException
{
public:
    ReadFailureException() : MatrixException("Matrix could not be read from the stream") {}
};

#endif