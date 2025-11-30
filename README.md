# MatrixForge - 高性能C++矩阵运算库

MatrixForge是一个用C++实现的通用高性能矩阵运算库，利用模板编程技术支持不同的数据类型，并通过扁平化的一维数组来管理内存以提高缓存效率。

## 核心特性

- **模板编程**：支持各种数值类型（int, float, double等）
- **高效内存管理**：使用扁平化一维数组存储，优化缓存命中率
- **丰富的运算符重载**：提供直观的数学公式风格语法
- **安全访问**：带边界检查的元素访问方法
- **完整的线性代数功能**：四则运算、转置、行列式、逆矩阵、高斯消元等
- **健壮的异常处理**：专门的异常类处理各种边界情况和错误
- **线性方程组求解器**：支持Ax=b形式方程组求解

## 文件结构

```
matrix-forge/
├── matrix_exception.h   # 异常类定义
├── matrix.h             # 核心矩阵类实现
├── main.cpp             # 演示程序
├── CMakeLists.txt       # CMake构建配置
└── README.md            # 项目文档
```

## 基本使用方法

### 1. 包含头文件

```cpp
#include "matrix.h"
```

### 2. 创建矩阵

```cpp
// 创建2x3的零矩阵
Matrix<double> A(2, 3);

// 手动设置元素值
A(0, 0) = 1.0;
A(0, 1) = 2.0;
A(0, 2) = 3.0;
A(1, 0) = 4.0;
A(1, 1) = 5.0;
A(1, 2) = 6.0;

// 从数据向量创建矩阵
std::vector<double> data = {7.0, 8.0, 9.0, 10.0, 11.0, 12.0};
Matrix<double> B(2, 3, data);

// 创建零矩阵
Matrix<double> Z = Matrix<double>::zeros(2, 3);

// 创建单位矩阵
Matrix<double> I = Matrix<double>::identity(3);
```

### 3. 矩阵运算

```cpp
// 矩阵加法
Matrix<double> C = A + B;

// 矩阵减法
Matrix<double> D = A - B;

// 标量乘法
Matrix<double> E = A * 2.0;
Matrix<double> F = 3.0 * A;  // 标量在左侧

// 矩阵乘法
Matrix<double> G = A * B.transpose();  // 确保维度匹配

// 矩阵转置
Matrix<double> AT = A.transpose();
```

### 4. 线性代数操作

```cpp
// 计算行列式（仅适用于方阵）
double det = A_square.determinant();

// 计算逆矩阵（仅适用于非奇异方阵）
try {
    Matrix<double> invA = A_square.inverse();
} catch (const SingularMatrixException& e) {
    std::cout << "矩阵奇异，无法求逆：" << e.what() << std::endl;
}

// 高斯消元
Matrix<double> upper = A.gaussElimination();

// 解线性方程组 Ax = b
std::vector<double> b = {1.0, 2.0, 3.0};
try {
    std::vector<double> x = A_square.solve(b);
} catch (const std::exception& e) {
    std::cout << "求解失败：" << e.what() << std::endl;
}
```

### 5. 输入输出

```cpp
// 输出矩阵到控制台
std::cout << "矩阵A：" << std::endl << A << std::endl;

// 从标准输入读取矩阵
std::cin >> A;
```

## 异常处理

库提供了以下异常类来处理各种错误情况：

- **MatrixDimensionMismatchException**：矩阵维度不匹配（加法、乘法等）
- **MatrixOutOfBoundsException**：矩阵元素访问越界
- **SingularMatrixException**：矩阵奇异（不可逆）
- **NonSquareMatrixException**：需要方阵的操作应用于非方阵

## 构建和使用

### 使用CMake构建

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### 编译示例

编译示例程序将生成一个名为`matrix_demo`的可执行文件，展示库的所有功能。

## 性能考虑

- 使用扁平化一维数组存储元素，提高缓存效率
- 运算符重载提供了直观的语法，同时保持了良好的性能
- 对于大规模矩阵运算，可以考虑进一步优化算法

## 限制

- 当前实现的一些算法（如行列式计算、矩阵求逆）在处理非常大的矩阵时可能不够高效
- 没有实现并行计算，对于超大规模矩阵运算性能可能受限
- 不支持复杂的矩阵分解（如SVD、QR等）

## 许可证

本项目采用MIT许可证。