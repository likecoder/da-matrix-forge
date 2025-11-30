#include "matrix.h"
#include <iostream>

void demonstrateBasicOperations() {
    std::cout << "===== 基本矩阵操作演示 =====" << std::endl;
    
    // 创建矩阵
    Matrix<double> A(2, 3);
    A(0, 0) = 1.0; A(0, 1) = 2.0; A(0, 2) = 3.0;
    A(1, 0) = 4.0; A(1, 1) = 5.0; A(1, 2) = 6.0;
    
    std::cout << "矩阵A：" << std::endl << A << std::endl;
    
    // 从向量创建矩阵
    std::vector<double> data = {7.0, 8.0, 9.0, 10.0, 11.0, 12.0};
    Matrix<double> B(2, 3, data);
    std::cout << "矩阵B：" << std::endl << B << std::endl;
    
    // 矩阵加法
    Matrix<double> C = A + B;
    std::cout << "矩阵加法 A + B：" << std::endl << C << std::endl;
    
    // 矩阵减法
    Matrix<double> D = B - A;
    std::cout << "矩阵减法 B - A：" << std::endl << D << std::endl;
    
    // 标量乘法
    Matrix<double> E = A * 2.0;
    std::cout << "标量乘法 A * 2：" << std::endl << E << std::endl;
    
    // 标量在左的乘法
    Matrix<double> F = 3.0 * A;
    std::cout << "标量在左的乘法 3 * A：" << std::endl << F << std::endl;
    
    // 创建零矩阵
    Matrix<double> Z = Matrix<double>::zeros(2, 3);
    std::cout << "零矩阵：" << std::endl << Z << std::endl;
    
    // 矩阵转置
    Matrix<double> AT = A.transpose();
    std::cout << "矩阵A的转置：" << std::endl << AT << std::endl;
    
    std::cout << "============================\n" << std::endl;
}

void demonstrateMatrixMultiplication() {
    std::cout << "===== 矩阵乘法演示 =====" << std::endl;
    
    // 创建适合乘法的矩阵
    Matrix<double> A(2, 3);
    A(0, 0) = 1.0; A(0, 1) = 2.0; A(0, 2) = 3.0;
    A(1, 0) = 4.0; A(1, 1) = 5.0; A(1, 2) = 6.0;
    
    Matrix<double> B(3, 2);
    B(0, 0) = 7.0; B(0, 1) = 8.0;
    B(1, 0) = 9.0; B(1, 1) = 10.0;
    B(2, 0) = 11.0; B(2, 1) = 12.0;
    
    std::cout << "矩阵A (2x3)：" << std::endl << A << std::endl;
    std::cout << "矩阵B (3x2)：" << std::endl << B << std::endl;
    
    // 矩阵乘法
    Matrix<double> C = A * B;
    std::cout << "矩阵乘法 A * B (2x2)：" << std::endl << C << std::endl;
    
    std::cout << "============================\n" << std::endl;
}

void demonstrateLinearAlgebra() {
    std::cout << "===== 线性代数操作演示 =====" << std::endl;
    
    // 创建方阵
    Matrix<double> A(3, 3);
    A(0, 0) = 1.0; A(0, 1) = 2.0; A(0, 2) = 3.0;
    A(1, 0) = 0.0; A(1, 1) = 1.0; A(1, 2) = 4.0;
    A(2, 0) = 5.0; A(2, 1) = 6.0; A(2, 2) = 0.0;
    
    std::cout << "矩阵A：" << std::endl << A << std::endl;
    
    // 计算行列式
    double det = A.determinant();
    std::cout << "矩阵A的行列式：" << det << std::endl << std::endl;
    
    // 计算逆矩阵
    try {
        Matrix<double> invA = A.inverse();
        std::cout << "矩阵A的逆矩阵：" << std::endl << invA << std::endl;
        
        // 验证逆矩阵：A * inv(A) 应该接近单位矩阵
        Matrix<double> I = A * invA;
        std::cout << "A * inv(A) 应该接近单位矩阵：" << std::endl << I << std::endl;
    } catch (const SingularMatrixException& e) {
        std::cout << "无法计算逆矩阵：" << e.what() << std::endl;
    }
    
    // 创建单位矩阵
    Matrix<double> identity = Matrix<double>::identity(3);
    std::cout << "3x3单位矩阵：" << std::endl << identity << std::endl;
    
    std::cout << "============================\n" << std::endl;
}

void demonstrateLinearEquations() {
    std::cout << "===== 线性方程组求解演示 =====" << std::endl;
    
    // 创建系数矩阵
    Matrix<double> A(3, 3);
    A(0, 0) = 2.0; A(0, 1) = -1.0; A(0, 2) = 0.0;
    A(1, 0) = -1.0; A(1, 1) = 2.0; A(1, 2) = -1.0;
    A(2, 0) = 0.0; A(2, 1) = -1.0; A(2, 2) = 2.0;
    
    // 创建右侧向量
    std::vector<double> b = {1.0, 2.0, 3.0};
    
    std::cout << "系数矩阵A：" << std::endl << A << std::endl;
    std::cout << "右侧向量b：[";
    for (size_t i = 0; i < b.size(); ++i) {
        std::cout << b[i];
        if (i < b.size() - 1) std::cout << ", ";
    }
    std::cout << "]" << std::endl << std::endl;
    
    // 求解线性方程组 Ax = b
    try {
        std::vector<double> x = A.solve(b);
        std::cout << "解向量x：[";
        for (size_t i = 0; i < x.size(); ++i) {
            std::cout << x[i];
            if (i < x.size() - 1) std::cout << ", ";
        }
        std::cout << "]" << std::endl << std::endl;
        
        // 验证解：计算 Ax 应该接近 b
        std::cout << "验证解：计算 A * x" << std::endl;
        Matrix<double> x_mat(x.size(), 1);
        for (size_t i = 0; i < x.size(); ++i) {
            x_mat(i, 0) = x[i];
        }
        
        Matrix<double> b_mat = A * x_mat;
        std::cout << "A * x = " << std::endl << b_mat << std::endl;
        std::cout << "这应该接近原始向量b" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "求解失败：" << e.what() << std::endl;
    }
    
    std::cout << "============================\n" << std::endl;
}

void demonstrateGaussElimination() {
    std::cout << "===== 高斯消元演示 =====" << std::endl;
    
    // 创建矩阵
    Matrix<double> A(3, 4);
    A(0, 0) = 1.0; A(0, 1) = 2.0; A(0, 2) = 3.0; A(0, 3) = 4.0;
    A(1, 0) = 0.0; A(1, 1) = 1.0; A(1, 2) = 2.0; A(1, 3) = 3.0;
    A(2, 0) = 3.0; A(2, 1) = 4.0; A(2, 2) = 5.0; A(2, 3) = 6.0;
    
    std::cout << "原始矩阵：" << std::endl << A << std::endl;
    
    // 执行高斯消元
    Matrix<double> upper = A.gaussElimination();
    std::cout << "高斯消元后的行阶梯矩阵：" << std::endl << upper << std::endl;
    
    std::cout << "============================\n" << std::endl;
}

void demonstrateExceptionHandling() {
    std::cout << "===== 异常处理演示 =====" << std::endl;
    
    // 1. 维度不匹配异常 (加法)
    try {
        Matrix<double> A(2, 3);
        Matrix<double> B(3, 2);
        Matrix<double> C = A + B;
    } catch (const MatrixDimensionMismatchException& e) {
        std::cout << "捕获到预期的异常（加法维度不匹配）：" << e.what() << std::endl;
    }
    
    // 2. 维度不匹配异常 (乘法)
    try {
        Matrix<double> A(2, 3);
        Matrix<double> B(2, 3);
        Matrix<double> C = A * B;
    } catch (const MatrixDimensionMismatchException& e) {
        std::cout << "捕获到预期的异常（乘法维度不匹配）：" << e.what() << std::endl;
    }
    
    // 3. 越界访问异常
    try {
        Matrix<double> A(2, 2);
        double val = A.at(5, 5);
    } catch (const MatrixOutOfBoundsException& e) {
        std::cout << "捕获到预期的异常（越界访问）：" << e.what() << std::endl;
    }
    
    // 4. 奇异矩阵异常
    try {
        // 创建奇异矩阵（行列式为0）
        Matrix<double> A(2, 2);
        A(0, 0) = 1.0; A(0, 1) = 2.0;
        A(1, 0) = 2.0; A(1, 1) = 4.0;
        Matrix<double> invA = A.inverse();
    } catch (const SingularMatrixException& e) {
        std::cout << "捕获到预期的异常（奇异矩阵）：" << e.what() << std::endl;
    }
    
    // 5. 非方阵异常
    try {
        Matrix<double> A(2, 3);
        double det = A.determinant();
    } catch (const NonSquareMatrixException& e) {
        std::cout << "捕获到预期的异常（非方阵）：" << e.what() << std::endl;
    }
    
    std::cout << "============================\n" << std::endl;
}

void demonstrateDifferentTypes() {
    std::cout << "===== 不同数据类型演示 =====" << std::endl;
    
    // 整数矩阵
    Matrix<int> A(2, 2);
    A(0, 0) = 1; A(0, 1) = 2;
    A(1, 0) = 3; A(1, 1) = 4;
    
    std::cout << "整数矩阵A：" << std::endl << A << std::endl;
    
    // 浮点数矩阵
    Matrix<float> B(2, 2);
    B(0, 0) = 1.1f; B(0, 1) = 2.2f;
    B(1, 0) = 3.3f; B(1, 1) = 4.4f;
    
    std::cout << "浮点数矩阵B：" << std::endl << B << std::endl;
    
    std::cout << "============================\n" << std::endl;
}

int main() {
    std::cout << "===== 矩阵运算库演示程序 =====" << std::endl << std::endl;
    
    // 演示各种功能
    demonstrateBasicOperations();
    demonstrateMatrixMultiplication();
    demonstrateLinearAlgebra();
    demonstrateLinearEquations();
    demonstrateGaussElimination();
    demonstrateExceptionHandling();
    demonstrateDifferentTypes();
    
    std::cout << "演示完成！" << std::endl;
    return 0;
}