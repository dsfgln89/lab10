#pragma once
#include<vector>
#include <type_traits>
#include<concepts>
#include<stdexcept>
template <typename T>
concept is_number = std::is_arithmetic_v<T>;

template<is_number T>
class Matrix
{
private:
	size_t rows;
	size_t cols;
	std::vector<std::vector<T>> matrix;
public:
	Matrix(size_t rows, size_t cols);
	size_t getRows() const;
	size_t getCols() const;
	std::vector<T>& operator[](size_t row);
	const std::vector<T>& operator[](size_t row) const;
	Matrix<T> transpose() const;
	Matrix<T>& operator+=(const Matrix<T>&);
	Matrix<T>& operator*=(const T& scalar);
	Matrix<T> operator*(const T& scalar) const;
	Matrix<T> operator-() const;
	Matrix<T>& operator-=(const Matrix<T>& other);
	Matrix<T> operator*(const Matrix<T>& other) const;
	bool operator==(const Matrix<T>& other) const;
	bool operator!=(const Matrix<T>& other) const;

};

template<is_number T>
Matrix<T> operator+(Matrix<T> m1, const Matrix<T>& m2);

template<is_number T>
Matrix<T> operator*(const T& scalar, const Matrix<T>& m);

template<is_number T>
Matrix<T> operator-(Matrix<T> m1, const Matrix<T>& m2);

template<is_number T>
Matrix<T>::Matrix(size_t rows, size_t cols) :rows(rows), cols(cols), matrix(rows, std::vector<T>(cols, 0)) {}


template<is_number T>
size_t Matrix<T>::getRows() const
{
	return rows;
}

template<is_number T>
size_t Matrix<T>::getCols() const
{
	return cols;
}

template<is_number T>
std::vector<T>& Matrix<T>::operator[](size_t row)
{
	if (row >= rows)
		throw std::out_of_range("Index out of range");
	return matrix[row];
}

template<is_number T>
const std::vector<T>& Matrix<T>::operator[](size_t row) const
{
	if (row >= rows)
		throw std::out_of_range("Index out of range");
	return matrix[row];
}

template<is_number T>
Matrix<T> Matrix<T>::transpose() const
{
	Matrix matrix_t(cols, rows);
	for (size_t i = 0; i < rows; i++) {
		for (size_t j = 0; j < cols; j++) {
			matrix_t[j][i] = matrix[i][j];
		}
	}
	return matrix_t;
}


template<is_number T>
Matrix<T>& Matrix<T>::operator+=(const Matrix<T>& other)
{
	if (rows != other.rows || cols != other.cols)
		throw std::invalid_argument("Размеры матриц должны совпадать для сложения");
	for (size_t i = 0; i < rows; i++) {
		for (size_t j = 0; j < cols; j++) {
			matrix[i][j] += other.matrix[i][j];
		}
	}
	return *this;
}

template<is_number T>
Matrix<T> operator+(Matrix<T> m1, const Matrix<T>& m2)
{
	m1 += m2;
	return m1;

}

template<is_number T>
Matrix<T>& Matrix<T>::operator*=(const T& scalar)
{
	for (size_t i = 0; i < rows; i++) {
		for (size_t j = 0; j < cols; j++) {
			matrix[i][j] *= scalar;
		}
	}
	return *this;
}

template<is_number T>
Matrix<T> Matrix<T>::operator*(const T& scalar) const {
	Matrix<T> result = *this;
	result *= scalar;
	return result;
}

template<is_number T>
Matrix<T> operator*(const T& scalar, const Matrix<T>& m)
{
	return m * scalar;
}

template<is_number T>
Matrix<T> Matrix<T>::operator-() const
{
	Matrix<T> result(rows, cols);
	for (size_t i = 0; i < rows; i++) {
		for (size_t j = 0; j < cols; j++) {
			result[i][j] = -matrix[i][j];
		}
	}
	return result;
}


template<is_number T>
Matrix<T>& Matrix<T>::operator-=(const Matrix<T>& other)
{
	return *this += (-other);
}



template<is_number T>
Matrix<T> operator-(Matrix<T> m1, const Matrix<T>& m2)
{
	m1 -= m2;
	return m1;
}

template<is_number T>
Matrix<T> Matrix<T>::operator*(const Matrix<T>& other) const {
	if (cols != other.rows)
		throw std::invalid_argument("Количество столбцов первой матрицы должно быть равно количеству строк второй");

	Matrix<T> result(rows, other.cols);
	for (size_t i = 0; i < rows; i++) {
		for (size_t j = 0; j < other.cols; j++) {
			for (size_t k = 0; k < cols; k++) {
				result[i][j] += matrix[i][k] * other.matrix[k][j];
			}
		}
	}
	return result;
}

template<is_number T>
bool Matrix<T>::operator==(const Matrix<T>& other) const
{
	if (rows != other.rows || cols != other.cols)
		return false;
	return matrix == other.matrix;
}

template<is_number T>
bool Matrix<T>::operator!=(const Matrix<T>& other) const
{
	return !(*this == other);
}
