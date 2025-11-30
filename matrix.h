#ifndef MATRIX_H
#define MATRIX_H

#include <vector>
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <iomanip>

// 异常类定义
class MatrixDimensionMismatch : public std::runtime_error {
public:
    MatrixDimensionMismatch(const std::string& msg) : std::runtime_error(msg) {}
};

class SingularMatrix : public std::runtime_error {
public:
    SingularMatrix(const std::string& msg) : std::runtime_error(msg) {}
};

class NonSquareMatrix : public std::runtime_error {
public:
    NonSquareMatrix(const std::string& msg) : std::runtime_error(msg) {}
};

// 模板矩阵类
template <typename T>
class Matrix {
private:
    size_t rows_;
    size_t cols_;
    std::vector<T> data_;

public:
    // 构造函数
    Matrix() : rows_(0), cols_(0) {}
    Matrix(size_t rows, size_t cols) : rows_(rows), cols_(cols), data_(rows * cols, T()) {}
    Matrix(size_t rows, size_t cols, const std::vector<T>& data) : rows_(rows), cols_(cols) {
        if (data.size() != rows * cols) {
            throw MatrixDimensionMismatch("Data size does not match matrix dimensions");
        }
        data_ = data;
    }

    // 静态工厂方法
    static Matrix<T> zero(size_t rows, size_t cols) {
        return Matrix<T>(rows, cols);
    }

    static Matrix<T> identity(size_t size) {
        Matrix<T> mat(size, size);
        for (size_t i = 0; i < size; ++i) {
            mat(i, i) = T(1);
        }
        return mat;
    }

    // 访问方法
    T& operator()(size_t row, size_t col) {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range("Matrix index out of range");
        }
        return data_[row * cols_ + col];
    }

    const T& operator()(size_t row, size_t col) const {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range("Matrix index out of range");
        }
        return data_[row * cols_ + col];
    }

    // 获取维度
    size_t rows() const { return rows_; }
    size_t cols() const { return cols_; }

    // 转置
    Matrix<T> transpose() const {
        Matrix<T> trans(cols_, rows_);
        for (size_t i = 0; i < rows_; ++i) {
            for (size_t j = 0; j < cols_; ++j) {
                trans(j, i) = (*this)(i, j);
            }
        }
        return trans;
    }

    // 行列式计算（仅适用于方阵）
    T determinant() const {
        if (rows_ != cols_) {
            throw NonSquareMatrix("Determinant can only be calculated for square matrices");
        }
        if (rows_ == 1) {
            return (*this)(0, 0);
        }
        if (rows_ == 2) {
            return (*this)(0, 0) * (*this)(1, 1) - (*this)(0, 1) * (*this)(1, 0);
        }

        // 高斯消元法计算行列式
        Matrix<T> mat = *this;
        T det = T(1);
        size_t n = rows_;

        for (size_t i = 0; i < n; ++i) {
            // 寻找主元
            size_t pivot = i;
            for (size_t j = i + 1; j < n; ++j) {
                if (std::abs(mat(j, i)) > std::abs(mat(pivot, i))) {
                    pivot = j;
                }
            }

            if (std::abs(mat(pivot, i)) < 1e-9) {
                return T(0);
            }

            // 交换行
            if (pivot != i) {
                for (size_t j = i; j < n; ++j) {
                    std::swap(mat(i, j), mat(pivot, j));
                }
                det *= T(-1);
            }

            // 消元
            for (size_t j = i + 1; j < n; ++j) {
                T factor = mat(j, i) / mat(i, i);
                for (size_t k = i; k < n; ++k) {
                    mat(j, k) -= factor * mat(i, k);
                }
            }

            det *= mat(i, i);
        }

        return det;
    }

    // 逆矩阵计算（仅适用于方阵）
    Matrix<T> inverse() const {
        if (rows_ != cols_) {
            throw NonSquareMatrix("Inverse can only be calculated for square matrices");
        }

        T det = determinant();
        if (std::abs(det) < 1e-9) {
            throw SingularMatrix("Matrix is singular and cannot be inverted");
        }

        size_t n = rows_;
        Matrix<T> mat(n, 2 * n);

        // 构造增广矩阵
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                mat(i, j) = (*this)(i, j);
            }
            mat(i, i + n) = T(1);
        }

        // 高斯-约当消元
        for (size_t i = 0; i < n; ++i) {
            // 寻找主元
            size_t pivot = i;
            for (size_t j = i + 1; j < n; ++j) {
                if (std::abs(mat(j, i)) > std::abs(mat(pivot, i))) {
                    pivot = j;
                }
            }

            if (pivot != i) {
                for (size_t j = i; j < 2 * n; ++j) {
                    std::swap(mat(i, j), mat(pivot, j));
                }
            }

            // 归一化主元行
            T pivot_val = mat(i, i);
            for (size_t j = i; j < 2 * n; ++j) {
                mat(i, j) /= pivot_val;
            }

            // 消去其他行
            for (size_t j = 0; j < n; ++j) {
                if (j != i && std::abs(mat(j, i)) > 1e-9) {
                    T factor = mat(j, i);
                    for (size_t k = i; k < 2 * n; ++k) {
                        mat(j, k) -= factor * mat(i, k);
                    }
                }
            }
        }

        // 提取逆矩阵
        Matrix<T> inv(n, n);
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                inv(i, j) = mat(i, j + n);
            }
        }

        return inv;
    }

    // 高斯消元法求行阶梯形式
    Matrix<T> rowEchelonForm() const {
        Matrix<T> mat = *this;
        size_t n = rows_;
        size_t m = cols_;
        size_t lead = 0;

        for (size_t r = 0; r < n && lead < m; ++r) {
            // 寻找主元
            size_t i = r;
            while (i < n && std::abs(mat(i, lead)) < 1e-9) {
                ++i;
            }

            if (i == n) {
                ++lead;
                continue;
            }

            // 交换行
            if (i != r) {
                for (size_t j = lead; j < m; ++j) {
                    std::swap(mat(r, j), mat(i, j));
                }
            }

            // 归一化主元行
            T pivot = mat(r, lead);
            for (size_t j = lead; j < m; ++j) {
                mat(r, j) /= pivot;
            }

            // 消去其他行
            for (size_t i = 0; i < n; ++i) {
                if (i != r && std::abs(mat(i, lead)) > 1e-9) {
                    T factor = mat(i, lead);
                    for (size_t j = lead; j < m; ++j) {
                        mat(i, j) -= factor * mat(r, j);
                    }
                }
            }

            ++lead;
        }

        return mat;
    }

    // 线性方程组求解器 Ax = b
    std::vector<T> solve(const std::vector<T>& b) const {
        if (rows_ != cols_) {
            throw NonSquareMatrix("System matrix must be square for solving linear equations");
        }
        if (b.size() != rows_) {
            throw MatrixDimensionMismatch("Vector size does not match matrix dimensions");
        }

        size_t n = rows_;
        Matrix<T> mat(n, n + 1);

        // 构造增广矩阵
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                mat(i, j) = (*this)(i, j);
            }
            mat(i, n) = b[i];
        }

        // 高斯消元
        for (size_t i = 0; i < n; ++i) {
            // 寻找主元
            size_t pivot = i;
            for (size_t j = i + 1; j < n; ++j) {
                if (std::abs(mat(j, i)) > std::abs(mat(pivot, i))) {
                    pivot = j;
                }
            }

            if (std::abs(mat(pivot, i)) < 1e-9) {
                throw SingularMatrix("System matrix is singular and cannot be solved");
            }

            // 交换行
            if (pivot != i) {
                for (size_t j = i; j < n + 1; ++j) {
                    std::swap(mat(i, j), mat(pivot, j));
                }
            }

            // 消元
            for (size_t j = i + 1; j < n; ++j) {
                T factor = mat(j, i) / mat(i, i);
                for (size_t k = i; k < n + 1; ++k) {
                    mat(j, k) -= factor * mat(i, k);
                }
            }
        }

        // 回代求解
        std::vector<T> x(n);
        for (int i = n - 1; i >= 0; --i) {
            T sum = T(0);
            for (size_t j = i + 1; j < n; ++j) {
                sum += mat(i, j) * x[j];
            }
            x[i] = (mat(i, n) - sum) / mat(i, i);
        }

        return x;
    }

    // 运算符重载
    Matrix<T> operator+(const Matrix<T>& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw MatrixDimensionMismatch("Matrix dimensions must match for addition");
        }

        Matrix<T> result(rows_, cols_);
        for (size_t i = 0; i < data_.size(); ++i) {
            result.data_[i] = data_[i] + other.data_[i];
        }
        return result;
    }

    Matrix<T> operator-(const Matrix<T>& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw MatrixDimensionMismatch("Matrix dimensions must match for subtraction");
        }

        Matrix<T> result(rows_, cols_);
        for (size_t i = 0; i < data_.size(); ++i) {
            result.data_[i] = data_[i] - other.data_[i];
        }
        return result;
    }

    Matrix<T> operator*(const Matrix<T>& other) const {
        if (cols_ != other.rows_) {
            throw MatrixDimensionMismatch("Matrix dimensions do not match for multiplication");
        }

        Matrix<T> result(rows_, other.cols_);
        for (size_t i = 0; i < rows_; ++i) {
            for (size_t k = 0; k < cols_; ++k) {
                if (data_[i * cols_ + k] != T(0)) {
                    for (size_t j = 0; j < other.cols_; ++j) {
                        result(i, j) += data_[i * cols_ + k] * other(k, j);
                    }
                }
            }
        }
        return result;
    }

    Matrix<T> operator*(const T& scalar) const {
        Matrix<T> result(rows_, cols_);
        for (size_t i = 0; i < data_.size(); ++i) {
            result.data_[i] = data_[i] * scalar;
        }
        return result;
    }

    friend Matrix<T> operator*(const T& scalar, const Matrix<T>& mat) {
        return mat * scalar;
    }

    Matrix<T>& operator+=(const Matrix<T>& other) {
        *this = *this + other;
        return *this;
    }

    Matrix<T>& operator-=(const Matrix<T>& other) {
        *this = *this - other;
        return *this;
    }

    Matrix<T>& operator*=(const Matrix<T>& other) {
        *this = *this * other;
        return *this;
    }

    Matrix<T>& operator*=(const T& scalar) {
        *this = *this * scalar;
        return *this;
    }

    // 输入输出运算符
    friend std::ostream& operator<<(std::ostream& os, const Matrix<T>& mat) {
        for (size_t i = 0; i < mat.rows_; ++i) {
            for (size_t j = 0; j < mat.cols_; ++j) {
                os << std::setw(10) << std::setprecision(4) << mat(i, j) << " ";
            }
            os << std::endl;
        }
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Matrix<T>& mat) {
        for (size_t i = 0; i < mat.data_.size(); ++i) {
            is >> mat.data_[i];
        }
        return is;
    }
};

#endif // MATRIX_H
