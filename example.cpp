#include "matrix.h"
#include <iostream>
#include <vector>

int main() {
    try {
        // 创建矩阵
        Matrix<double> mat1(2, 2);
        mat1(0, 0) = 1;
        mat1(0, 1) = 2;
        mat1(1, 0) = 3;
        mat1(1, 1) = 4;

        Matrix<double> mat2(2, 2);
        mat2(0, 0) = 5;
        mat2(0, 1) = 6;
        mat2(1, 0) = 7;
        mat2(1, 1) = 8;

        // 打印矩阵
        std::cout << "Matrix 1:" << std::endl;
        std::cout << mat1 << std::endl;

        std::cout << "Matrix 2:" << std::endl;
        std::cout << mat2 << std::endl;

        // 矩阵加法
        Matrix<double> sum = mat1 + mat2;
        std::cout << "Matrix Sum:" << std::endl;
        std::cout << sum << std::endl;

        // 矩阵减法
        Matrix<double> diff = mat1 - mat2;
        std::cout << "Matrix Difference:" << std::endl;
        std::cout << diff << std::endl;

        // 矩阵乘法
        Matrix<double> product = mat1 * mat2;
        std::cout << "Matrix Product:" << std::endl;
        std::cout << product << std::endl;

        // 标量乘法
        Matrix<double> scalar_product = mat1 * 2.5;
        std::cout << "Matrix Scalar Product (2.5):" << std::endl;
        std::cout << scalar_product << std::endl;

        // 转置矩阵
        Matrix<double> transposed = mat1.transpose();
        std::cout << "Matrix 1 Transposed:" << std::endl;
        std::cout << transposed << std::endl;

        // 行列式计算
        double det = mat1.determinant();
        std::cout << "Matrix 1 Determinant: " << det << std::endl;

        // 逆矩阵计算
        Matrix<double> inverse = mat1.inverse();
        std::cout << "Matrix 1 Inverse:" << std::endl;
        std::cout << inverse << std::endl;

        // 验证逆矩阵
        Matrix<double> identity = mat1 * inverse;
        std::cout << "Matrix 1 * Inverse (should be identity):" << std::endl;
        std::cout << identity << std::endl;

        // 线性方程组求解
        Matrix<double> A(3, 3);
        A(0, 0) = 1;
        A(0, 1) = 2;
        A(0, 2) = 3;
        A(1, 0) = 4;
        A(1, 1) = 5;
        A(1, 2) = 6;
        A(2, 0) = 7;
        A(2, 1) = 8;
        A(2, 2) = 10;

        std::vector<double> b = {6, 15, 27};

        std::vector<double> x = A.solve(b);
        std::cout << "Solution to Ax = b:" << std::endl;
        for (size_t i = 0; i < x.size(); ++i) {
            std::cout << "x[" << i << "] = " << x[i] << std::endl;
        }

        // 零矩阵和单位矩阵
        Matrix<double> zero_mat = Matrix<double>::zero(3, 3);
        std::cout << "Zero Matrix (3x3):" << std::endl;
        std::cout << zero_mat << std::endl;

        Matrix<double> identity_mat = Matrix<double>::identity(3);
        std::cout << "Identity Matrix (3x3):" << std::endl;
        std::cout << identity_mat << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
