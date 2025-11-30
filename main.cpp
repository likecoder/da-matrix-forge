#include "matrix.hpp"
#include <iostream>

int main() {
    try {
        // 1. 矩阵创建与初始化
        std::cout << "1. 矩阵创建与初始化：" << std::endl;
        
        // 创建3x3零矩阵
        Matrix<double> zero_mat = Matrix<double>::zeros(3, 3);
        std::cout << "零矩阵：" << std::endl << zero_mat << std::endl;
        
        // 创建3x3单位矩阵
        Matrix<double> identity_mat = Matrix<double>::identity(3);
        std::cout << "单位矩阵：" << std::endl << identity_mat << std::endl;
        
        // 从数据列表创建矩阵
        std::vector<double> data = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        Matrix<double> mat1(3, 3, data);
        std::cout << "从数据列表创建的矩阵：" << std::endl << mat1 << std::endl;
        
        // 2. 矩阵元素访问
        std::cout << "2. 矩阵元素访问：" << std::endl;
        std::cout << "mat1(0, 0) = " << mat1(0, 0) << std::endl;
        std::cout << "mat1(1, 2) = " << mat1(1, 2) << std::endl;
        
        // 修改元素
        mat1(2, 2) = 10;
        std::cout << "修改后的mat1：" << std::endl << mat1 << std::endl;
        
        // 3. 矩阵转置
        std::cout << "3. 矩阵转置：" << std::endl;
        Matrix<double> transposed_mat = mat1.transpose();
        std::cout << "mat1的转置：" << std::endl << transposed_mat << std::endl;
        
        // 4. 矩阵四则运算
        std::cout << "4. 矩阵四则运算：" << std::endl;
        
        // 创建第二个矩阵
        std::vector<double> data2 = {9, 8, 7, 6, 5, 4, 3, 2, 1};
        Matrix<double> mat2(3, 3, data2);
        std::cout << "mat2：" << std::endl << mat2 << std::endl;
        
        // 矩阵加法
        Matrix<double> sum_mat = mat1 + mat2;
        std::cout << "mat1 + mat2：" << std::endl << sum_mat << std::endl;
        
        // 矩阵减法
        Matrix<double> diff_mat = mat1 - mat2;
        std::cout << "mat1 - mat2：" << std::endl << diff_mat << std::endl;
        
        // 标量乘法
        Matrix<double> scalar_mat = mat1 * 2.0;
        std::cout << "mat1 * 2.0：" << std::endl << scalar_mat << std::endl;
        
        // 矩阵乘法
        Matrix<double> product_mat = mat1 * mat2;
        std::cout << "mat1 * mat2：" << std::endl << product_mat << std::endl;
        
        // 5. 行列式计算
        std::cout << "5. 行列式计算：" << std::endl;
        
        // 创建一个可逆的方阵
        std::vector<double> data3 = {1, 2, 3, 0, 1, 4, 5, 6, 0};
        Matrix<double> mat3(3, 3, data3);
        std::cout << "mat3：" << std::endl << mat3 << std::endl;
        
        double det = mat3.determinant();
        std::cout << "mat3的行列式：" << det << std::endl << std::endl;
        
        // 6. 逆矩阵计算
        std::cout << "6. 逆矩阵计算：" << std::endl;
        Matrix<double> inv_mat = mat3.inverse();
        std::cout << "mat3的逆矩阵：" << std::endl << inv_mat << std::endl;
        
        // 验证逆矩阵：A * A^{-1} 应该等于单位矩阵
        Matrix<double> verify_mat = mat3 * inv_mat;
        std::cout << "mat3 * inv_mat（验证逆矩阵）：" << std::endl << verify_mat << std::endl;
        
        // 7. 线性方程组求解
        std::cout << "7. 线性方程组求解：" << std::endl;
        
        // 解 Ax = b，其中 A = mat3，b 是右侧向量
        Matrix<double> b(3, 1);
        b(0, 0) = 1;
        b(1, 0) = 2;
        b(2, 0) = 3;
        
        std::cout << "右侧向量 b：" << std::endl << b << std::endl;
        
        Matrix<double> x = mat3.solve(b);
        std::cout << "解向量 x：" << std::endl << x << std::endl;
        
        // 验证解：A * x 应该等于 b
        Matrix<double> verify_solution = mat3 * x;
        std::cout << "mat3 * x（验证解）：" << std::endl << verify_solution << std::endl;
        
        std::cout << "\n所有操作完成！" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "异常：" << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}