// Small Matrix class: construction, +, -, *, transpose, determinant and printing.
#ifndef MATRIX_H
#define MATRIX_H

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

class Matrix {
public:
    Matrix(std::size_t rows, std::size_t cols, double fill = 0.0)
        : rows_(rows), cols_(cols), data_(rows * cols, fill) {
        if (rows == 0 || cols == 0) throw std::invalid_argument("matrix must be at least 1x1");
    }

    Matrix(std::initializer_list<std::initializer_list<double>> values) {
        rows_ = values.size();
        cols_ = rows_ ? values.begin()->size() : 0;
        if (rows_ == 0 || cols_ == 0) throw std::invalid_argument("matrix must be at least 1x1");
        for (const auto& row : values) {
            if (row.size() != cols_) throw std::invalid_argument("all rows must have the same length");
            data_.insert(data_.end(), row.begin(), row.end());
        }
    }

    static Matrix identity(std::size_t n) {
        Matrix m(n, n);
        for (std::size_t i = 0; i < n; ++i) m(i, i) = 1.0;
        return m;
    }

    std::size_t rows() const { return rows_; }
    std::size_t cols() const { return cols_; }

    double& operator()(std::size_t r, std::size_t c) { return data_.at(r * cols_ + c); }
    double operator()(std::size_t r, std::size_t c) const { return data_.at(r * cols_ + c); }

    Matrix operator+(const Matrix& o) const {
        requireSameShape(o);
        Matrix result(rows_, cols_);
        for (std::size_t i = 0; i < data_.size(); ++i) result.data_[i] = data_[i] + o.data_[i];
        return result;
    }

    Matrix operator-(const Matrix& o) const {
        requireSameShape(o);
        Matrix result(rows_, cols_);
        for (std::size_t i = 0; i < data_.size(); ++i) result.data_[i] = data_[i] - o.data_[i];
        return result;
    }

    Matrix operator*(const Matrix& o) const {
        if (cols_ != o.rows_) throw std::invalid_argument("columns of the left matrix must equal rows of the right");
        Matrix result(rows_, o.cols_);
        for (std::size_t i = 0; i < rows_; ++i)
            for (std::size_t j = 0; j < o.cols_; ++j)
                for (std::size_t k = 0; k < cols_; ++k)
                    result(i, j) += (*this)(i, k) * o(k, j);
        return result;
    }

    Matrix operator*(double scalar) const {
        Matrix result(*this);
        for (double& v : result.data_) v *= scalar;
        return result;
    }

    bool operator==(const Matrix& o) const {
        return rows_ == o.rows_ && cols_ == o.cols_ && data_ == o.data_;
    }

    Matrix transpose() const {
        Matrix result(cols_, rows_);
        for (std::size_t i = 0; i < rows_; ++i)
            for (std::size_t j = 0; j < cols_; ++j) result(j, i) = (*this)(i, j);
        return result;
    }

    // Determinant by cofactor expansion along the first row (fine for small matrices).
    double determinant() const {
        if (rows_ != cols_) throw std::invalid_argument("determinant needs a square matrix");
        if (rows_ == 1) return data_[0];
        if (rows_ == 2) return data_[0] * data_[3] - data_[1] * data_[2];
        double det = 0.0, sign = 1.0;
        for (std::size_t c = 0; c < cols_; ++c) {
            det += sign * (*this)(0, c) * minor(0, c).determinant();
            sign = -sign;
        }
        return det;
    }

    friend std::ostream& operator<<(std::ostream& out, const Matrix& m) {
        for (std::size_t i = 0; i < m.rows_; ++i) {
            for (std::size_t j = 0; j < m.cols_; ++j) out << (j ? " " : "") << m(i, j);
            out << "\n";
        }
        return out;
    }

private:
    std::size_t rows_ = 0, cols_ = 0;
    std::vector<double> data_;

    void requireSameShape(const Matrix& o) const {
        if (rows_ != o.rows_ || cols_ != o.cols_) throw std::invalid_argument("matrices must have the same shape");
    }

    Matrix minor(std::size_t skipRow, std::size_t skipCol) const {
        Matrix result(rows_ - 1, cols_ - 1);
        for (std::size_t i = 0, ri = 0; i < rows_; ++i) {
            if (i == skipRow) continue;
            for (std::size_t j = 0, rj = 0; j < cols_; ++j) {
                if (j == skipCol) continue;
                result(ri, rj++) = (*this)(i, j);
            }
            ++ri;
        }
        return result;
    }
};

#endif
