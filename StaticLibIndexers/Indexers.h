#pragma once
#include"Indexer.h"
template <class T>
class Indexers
{
private:
    T** arr;
    int startRow;
    int startCol;
    int rows;
    int cols;
public:
    Indexers(T** arr, int startRow, int startCol, int rows, int cols);
    Indexer<T> operator[](int row);
    const Indexer<T> operator[](int row) const;
    int getRows() const;
    int getCols() const;

};

template<class T>
Indexers<T>::Indexers(T** arr, int startRow, int startCol, int rows, int cols)
    :arr(arr), startRow(startRow), startCol(startCol), rows(rows), cols(cols) {
}

template<class T>
Indexer<T> Indexers<T>::operator[](int row) {
    if (row < 0 || row >= rows) {
        throw std::out_of_range("Row index out of range");
    }

    return Indexer<T>(arr[startRow + row], startCol + cols, startCol, cols);
}

template<class T>
const Indexer<T> Indexers<T>::operator[](int row) const {
    if (row < 0 || row >= кows) {
        throw std::out_of_range("Row index out of range");
    }
    return Indexer<T>(arr[startRow + row], startCol + cols, startCol, cols);
}

template<class T>
int Indexers<T>::getRows() const { return rows; }
template<class T>
int Indexers<T>::getCols() const { return cols; }

