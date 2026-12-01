#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>

#include "Matrix.h"

Matrix makeSquare(double a, double b, double c, double d)
{
    Matrix matrix(2, 2);
    matrix(0, 0) = a;
    matrix(0, 1) = b;
    matrix(1, 0) = c;
    matrix(1, 1) = d;
    return matrix;
}

Matrix makeMatrix(int rows, int columns, const double *values)
{
    Matrix matrix(rows, columns);
    for (int row = 0; row < rows; ++row)
    {
        for (int column = 0; column < columns; ++column)
        {
            matrix(row, column) = values[row * columns + column];
        }
    }
    return matrix;
}

void testConstruction()
{
    Matrix matrix(2, 3);
    assert(matrix.rowCount() == 2);
    assert(matrix.columnCount() == 3);
    assert(matrix(1, 2) == 0);
    assert(matrix.referenceCount() == 1);
    std::cout << "testConstruction: passed\n";
}

void testElementAccess()
{
    Matrix matrix(2, 3);
    matrix(0, 1) = 1.5;
    matrix(1, 2) = matrix(0, 1);
    matrix(0, 0) = matrix(0, 2) = -2;
    const Matrix &constMatrix = matrix;
    assert(constMatrix(0, 1) == 1.5);
    assert(matrix(1, 2) == 1.5);
    assert(matrix(0, 0) == -2);
    assert(matrix(0, 2) == -2);
    std::cout << "testElementAccess: passed\n";
}

void testCopyAndAssignment()
{
    Matrix first = makeSquare(1, 2, 3, 4);
    Matrix second = first;
    Matrix third(3, 3);
    third = first;
    assert(first.referenceCount() == 3);
    assert(third == first);
    assert(second == makeSquare(1, 2, 3, 4));
    std::cout << "testCopyAndAssignment: passed\n";
}

void testReferencesAreReleased()
{
    Matrix original = makeSquare(1, 2, 3, 4);
    {
        Matrix copy = original;
        assert(original.referenceCount() == 2);
    }
    assert(original.referenceCount() == 1);
    Matrix other = original;
    other = makeSquare(5, 6, 7, 8);
    assert(original.referenceCount() == 1);
    assert(other.referenceCount() == 1);
    std::cout << "testReferencesAreReleased: passed\n";
}

void testReadingDoesNotCopyData()
{
    Matrix original = makeSquare(1, 2, 3, 4);
    Matrix copy = original;
    const Matrix &constCopy = copy;
    double value = copy(0, 0);
    assert(value == 1);
    assert(constCopy(1, 1) == 4);
    assert(original.referenceCount() == 2);
    std::cout << "testReadingDoesNotCopyData: passed\n";
}

void testWritingCopiesData()
{
    Matrix original = makeSquare(1, 2, 3, 4);
    Matrix copy = original;
    copy(0, 0) = 9;
    assert(copy(0, 0) == 9);
    assert(original(0, 0) == 1);
    assert(original.referenceCount() == 1);
    assert(copy.referenceCount() == 1);
    std::cout << "testWritingCopiesData: passed\n";
}

void testArithmetic()
{
    Matrix a = makeSquare(1, 2, 3, 4);
    Matrix b = makeSquare(5, 6, 7, 8);
    assert(a + b == makeSquare(6, 8, 10, 12));
    assert(b - a == makeSquare(4, 4, 4, 4));
    assert(a * b == makeSquare(19, 22, 43, 50));
    assert(a == makeSquare(1, 2, 3, 4));
    assert(a.referenceCount() == 1);
    std::cout << "testArithmetic: passed\n";
}

void testRectangularMultiplication()
{
    const double matrixOneValues[] = {1, 2, 3, 4, 5, 6};
    const double matrixTwoValues[] = {7, 8, 9, 10, 11, 12};
    const double expectedValues[] = {58, 64, 139, 154};
    Matrix matrixOne = makeMatrix(2, 3, matrixOneValues);
    Matrix matrixTwo = makeMatrix(3, 2, matrixTwoValues);
    assert(matrixOne * matrixTwo == makeMatrix(2, 2, expectedValues));
    assert((matrixTwo * matrixOne).rowCount() == 3);
    assert((matrixTwo * matrixOne).columnCount() == 3);
    std::cout << "testRectangularMultiplication: passed\n";
}

void testCompoundOperators()
{
    Matrix a = makeSquare(1, 2, 3, 4);
    Matrix b = makeSquare(5, 6, 7, 8);
    a += b;
    assert(a == makeSquare(6, 8, 10, 12));
    a -= b;
    assert(a == makeSquare(1, 2, 3, 4));
    a *= b;
    assert(a == makeSquare(19, 22, 43, 50));
    std::cout << "testCompoundOperators: passed\n";
}

void testCompoundOperatorOnSharedMatrix()
{
    Matrix original = makeSquare(1, 2, 3, 4);
    Matrix copy = original;
    copy += makeSquare(1, 1, 1, 1);
    assert(original == makeSquare(1, 2, 3, 4));
    assert(copy == makeSquare(2, 3, 4, 5));
    assert(original.referenceCount() == 1);
    assert(copy.referenceCount() == 1);
    std::cout << "testCompoundOperatorOnSharedMatrix: passed\n";
}

void testOperationsOnItself()
{
    Matrix matrix = makeSquare(1, 2, 3, 4);
    matrix += matrix;
    assert(matrix == makeSquare(2, 4, 6, 8));
    matrix = makeSquare(1, 2, 3, 4);
    matrix -= matrix;
    assert(matrix == makeSquare(0, 0, 0, 0));
    matrix = makeSquare(1, 2, 3, 4);
    matrix *= matrix;
    assert(matrix == makeSquare(7, 10, 15, 22));
    std::cout << "testOperationsOnItself: passed\n";
}

void testComparison()
{
    Matrix matrix = makeSquare(1, 2, 3, 4);
    Matrix copy = matrix;
    assert(matrix == copy);
    assert(matrix == makeSquare(1, 2, 3, 4));
    assert(matrix != makeSquare(1, 2, 3, 5));
    assert(matrix != Matrix(2, 3));
    std::cout << "testComparison: passed\n";
}

void testOutput()
{
    std::ostringstream output;
    output << makeSquare(1, 2, 3, 4);
    assert(output.str() == "1 2\n3 4\n");
    std::cout << "testOutput: passed\n";
}

void testReadingFromFile()
{
    std::ofstream out("matrix.txt");
    out << "2 3\n1 2 3\n4 5 6\n";
    out.close();
    std::ifstream file("matrix.txt");
    Matrix matrix(1, 1);
    file >> matrix;
    file.close();
    std::remove("matrix.txt");
    assert(matrix.rowCount() == 2);
    assert(matrix.columnCount() == 3);
    assert(matrix(1, 2) == 6);
    std::cout << "testReadingFromFile: passed\n";
}

void testInvalidDimensions()
{
    bool caught = false;
    try
    {
        Matrix matrix(0, 3);
    }
    catch (const InvalidDimensionsException &exception)
    {
        std::cout << exception.what() << '\n';
        caught = true;
    }
    assert(caught);
    std::cout << "testInvalidDimensions: passed\n";
}

void testReadIndexOutOfRange()
{
    Matrix matrix(2, 2);
    const Matrix &constMatrix = matrix;
    bool caught = false;
    try
    {
        constMatrix(2, 0);
    }
    catch (const IndexOutOfRangeException &exception)
    {
        std::cout << exception.what() << '\n';
        caught = true;
    }
    assert(caught);
    std::cout << "testReadIndexOutOfRange: passed\n";
}

void testWriteIndexOutOfRange()
{
    Matrix matrix(2, 2);
    bool caught = false;
    try
    {
        matrix(0, -1) = 5;
    }
    catch (const IndexOutOfRangeException &exception)
    {
        std::cout << exception.what() << '\n';
        caught = true;
    }
    assert(caught);
    std::cout << "testWriteIndexOutOfRange: passed\n";
}

void testSizeMismatch()
{
    Matrix matrix = makeSquare(1, 2, 3, 4);
    Matrix copy = matrix;
    bool caught = false;
    try
    {
        matrix += Matrix(2, 3);
    }
    catch (const SizeMismatchException &exception)
    {
        std::cout << exception.what() << '\n';
        caught = true;
    }
    assert(caught);
    assert(matrix == makeSquare(1, 2, 3, 4));
    assert(matrix.referenceCount() == 2);
    std::cout << "testSizeMismatch: passed\n";
}

void testMultiplicationMismatch()
{
    bool caught = false;
    try
    {
        Matrix product = Matrix(2, 3) * Matrix(2, 3);
    }
    catch (const MultiplicationMismatchException &exception)
    {
        std::cout << exception.what() << '\n';
        caught = true;
    }
    assert(caught);
    std::cout << "testMultiplicationMismatch: passed\n";
}

void testReadingMissingFile()
{
    Matrix matrix = makeSquare(1, 2, 3, 4);
    std::ifstream missingFile("no_such_file.txt");
    bool caught = false;
    try
    {
        missingFile >> matrix;
    }
    catch (const ReadFailureException &exception)
    {
        std::cout << exception.what() << '\n';
        caught = true;
    }
    assert(caught);
    std::cout << "testReadingMissingFile: passed\n";
}

void testReadingBadData()
{
    Matrix matrix = makeSquare(1, 2, 3, 4);
    std::istringstream badData("2 2\n1 2\n3 x\n");
    bool caught = false;
    try
    {
        badData >> matrix;
    }
    catch (const ReadFailureException &exception)
    {
        std::cout << exception.what() << '\n';
        caught = true;
    }
    assert(caught);
    assert(matrix == makeSquare(1, 2, 3, 4));
    std::cout << "testReadingBadData: passed\n";
}

int main()
{
    testConstruction();
    testElementAccess();
    testComparison();
    testOutput();
    testCopyAndAssignment();
    testReferencesAreReleased();
    testReadingDoesNotCopyData();
    testWritingCopiesData();
    testArithmetic();
    testRectangularMultiplication();
    testCompoundOperators();
    testCompoundOperatorOnSharedMatrix();
    testOperationsOnItself();
    testReadingFromFile();
    testInvalidDimensions();
    testReadIndexOutOfRange();
    testWriteIndexOutOfRange();
    testSizeMismatch();
    testMultiplicationMismatch();
    testReadingMissingFile();
    testReadingBadData();
    std::cout << "All tests passed" << std::endl;
}