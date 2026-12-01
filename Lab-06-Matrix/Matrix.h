#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include "MatrixExceptions.h"

class Matrix
{
  struct SharedData;

  SharedData *data;

  void release();
  void detach();
  double read(int row, int column) const;
  void write(int row, int column, double value);
  void checkIndex(int row, int column) const;
  bool hasSameSizeAs(const Matrix &other) const;
  void checkSameSizeAs(const Matrix &other) const;
  bool hasSameElementsAs(const Matrix &other) const;
  double multiplyRowByColumn(const Matrix &other, int row, int column) const;

public:
  class ElementReference;

  Matrix(int rows, int columns);
  Matrix(const Matrix &other);
  ~Matrix();
  Matrix &operator=(const Matrix &other);

  int rowCount() const;
  int columnCount() const;
  int referenceCount() const;

  double operator()(int row, int column) const;
  ElementReference operator()(int row, int column);

  Matrix operator+(const Matrix &other) const;
  Matrix operator-(const Matrix &other) const;
  Matrix operator*(const Matrix &other) const;
  Matrix &operator+=(const Matrix &other);
  Matrix &operator-=(const Matrix &other);
  Matrix &operator*=(const Matrix &other);

  bool operator==(const Matrix &other) const;
  bool operator!=(const Matrix &other) const;
};

class Matrix::ElementReference
{
  friend class Matrix;
  Matrix &owner;
  int rowIndex;
  int columnIndex;
  ElementReference(Matrix &matrix, int row, int column);

public:
  operator double() const;
  ElementReference &operator=(double value);
  ElementReference &operator=(const ElementReference &other);
};

std::ostream &operator<<(std::ostream &output, const Matrix &matrix);
std::istream &operator>>(std::istream &input, Matrix &matrix);

#endif