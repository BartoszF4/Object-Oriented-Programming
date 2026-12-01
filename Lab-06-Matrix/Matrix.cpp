#include "Matrix.h"

#include <cstddef>

static void writeRow(std::ostream &output, const Matrix &matrix, int row)
{
    output << matrix(row, 0);
    for (int column = 1; column < matrix.columnCount(); ++column)
    {
        output << ' ' << matrix(row, column);
    }
    output << '\n';
}

static void readElements(std::istream &input, Matrix &matrix)
{
    for (int row = 0; row < matrix.rowCount(); ++row)
    {
        for (int column = 0; column < matrix.columnCount(); ++column)
        {
            double value = 0.0;
            if (!(input >> value))
            {
                throw ReadFailureException();
            }
            matrix(row, column) = value;
        }
    }
}

struct Matrix::SharedData
{
    double **elements;
    int rowCount;
    int columnCount;
    int referenceCount;

    SharedData(int rows, int columns);
    ~SharedData();
    SharedData *detach();

private:
    void allocateElements();
    void copyElementsFrom(const SharedData &other);
    SharedData(const SharedData &);
    SharedData &operator=(const SharedData &);
};

Matrix::SharedData::SharedData(int rows, int columns)
    : elements(NULL), rowCount(rows), columnCount(columns), referenceCount(1)
{
    if (rows <= 0 || columns <= 0)
    {
        throw InvalidDimensionsException();
    }
    allocateElements();
}

Matrix::SharedData::~SharedData()
{
    delete[] elements[0];
    delete[] elements;
}

void Matrix::SharedData::allocateElements()
{
    elements = new double *[rowCount];
    try
    {
        elements[0] = new double[rowCount * columnCount]();
    }
    catch (...)
    {
        delete[] elements;
        throw;
    }
    for (int row = 1; row < rowCount; ++row)
    {
        elements[row] = elements[row - 1] + columnCount;
    }
}

void Matrix::SharedData::copyElementsFrom(const SharedData &other)
{
    for (int row = 0; row < rowCount; ++row)
    {
        for (int column = 0; column < columnCount; ++column)
        {
            elements[row][column] = other.elements[row][column];
        }
    }
}

Matrix::SharedData *Matrix::SharedData::detach()
{
    if (referenceCount == 1)
    {
        return this;
    }
    SharedData *copy = new SharedData(rowCount, columnCount);
    copy->copyElementsFrom(*this);
    --referenceCount;
    return copy;
}

Matrix::Matrix(int rows, int columns) : data(new SharedData(rows, columns))
{
}

Matrix::Matrix(const Matrix &other) : data(other.data)
{
    ++data->referenceCount;
}

Matrix::~Matrix()
{
    release();
}

Matrix &Matrix::operator=(const Matrix &other)
{
    ++other.data->referenceCount;
    release();
    data = other.data;
    return *this;
}

void Matrix::release()
{
    if (--data->referenceCount == 0)
    {
        delete data;
    }
}

void Matrix::detach()
{
    data = data->detach();
}

int Matrix::rowCount() const
{
    return data->rowCount;
}

int Matrix::columnCount() const
{
    return data->columnCount;
}

int Matrix::referenceCount() const
{
    return data->referenceCount;
}

void Matrix::checkIndex(int row, int column) const
{
    if (row < 0 || row >= rowCount() || column < 0 || column >= columnCount())
    {
        throw IndexOutOfRangeException(row, column);
    }
}

double Matrix::read(int row, int column) const
{
    return data->elements[row][column];
}

void Matrix::write(int row, int column, double value)
{
    detach();
    data->elements[row][column] = value;
}

double Matrix::operator()(int row, int column) const
{
    checkIndex(row, column);
    return read(row, column);
}

Matrix::ElementReference Matrix::operator()(int row, int column)
{
    checkIndex(row, column);
    return ElementReference(*this, row, column);
}

Matrix::ElementReference::ElementReference(Matrix &matrix, int row, int column)
    : owner(matrix), rowIndex(row), columnIndex(column)
{
}

Matrix::ElementReference::operator double() const
{
    return owner.read(rowIndex, columnIndex);
}

Matrix::ElementReference &Matrix::ElementReference::operator=(double value)
{
    owner.write(rowIndex, columnIndex, value);
    return *this;
}

Matrix::ElementReference &Matrix::ElementReference::operator=(const ElementReference &other)
{
    double value = other;
    return *this = value;
}

bool Matrix::hasSameSizeAs(const Matrix &other) const
{
    return rowCount() == other.rowCount() && columnCount() == other.columnCount();
}

void Matrix::checkSameSizeAs(const Matrix &other) const
{
    if (!hasSameSizeAs(other))
    {
        throw SizeMismatchException();
    }
}

double Matrix::multiplyRowByColumn(const Matrix &other, int row, int column) const
{
    double total = 0.0;
    for (int index = 0; index < columnCount(); ++index)
    {
        total += read(row, index) * other.read(index, column);
    }
    return total;
}

Matrix Matrix::operator+(const Matrix &other) const
{
    Matrix result(*this);
    result += other;
    return result;
}

Matrix Matrix::operator-(const Matrix &other) const
{
    Matrix result(*this);
    result -= other;
    return result;
}

Matrix Matrix::operator*(const Matrix &other) const
{
    if (columnCount() != other.rowCount())
    {
        throw MultiplicationMismatchException();
    }
    Matrix product(rowCount(), other.columnCount());
    for (int row = 0; row < product.rowCount(); ++row)
    {
        for (int column = 0; column < product.columnCount(); ++column)
        {
            product.write(row, column, multiplyRowByColumn(other, row, column));
        }
    }
    return product;
}

Matrix &Matrix::operator+=(const Matrix &other)
{
    checkSameSizeAs(other);
    detach();
    for (int row = 0; row < rowCount(); ++row)
    {
        for (int column = 0; column < columnCount(); ++column)
        {
            data->elements[row][column] += other.read(row, column);
        }
    }
    return *this;
}

Matrix &Matrix::operator-=(const Matrix &other)
{
    checkSameSizeAs(other);
    detach();
    for (int row = 0; row < rowCount(); ++row)
    {
        for (int column = 0; column < columnCount(); ++column)
        {
            data->elements[row][column] -= other.read(row, column);
        }
    }
    return *this;
}

Matrix &Matrix::operator*=(const Matrix &other)
{
    *this = *this * other;
    return *this;
}

bool Matrix::hasSameElementsAs(const Matrix &other) const
{
    for (int row = 0; row < rowCount(); ++row)
    {
        for (int column = 0; column < columnCount(); ++column)
        {
            if (read(row, column) != other.read(row, column))
            {
                return false;
            }
        }
    }
    return true;
}

bool Matrix::operator==(const Matrix &other) const
{
    if (!hasSameSizeAs(other))
    {
        return false;
    }
    if (data == other.data)
    {
        return true;
    }
    return hasSameElementsAs(other);
}

bool Matrix::operator!=(const Matrix &other) const
{
    return !(*this == other);
}

std::ostream &operator<<(std::ostream &output, const Matrix &matrix)
{
    for (int row = 0; row < matrix.rowCount(); ++row)
    {
        writeRow(output, matrix, row);
    }
    return output;
}

std::istream &operator>>(std::istream &input, Matrix &matrix)
{
    int rows = 0;
    int columns = 0;
    if (!(input >> rows >> columns))
    {
        throw ReadFailureException();
    }
    Matrix loaded(rows, columns);
    readElements(input, loaded);
    matrix = loaded;
    return input;
}