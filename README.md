# MatrixForge - 通用高性能矩阵运算库

MatrixForge 是一个用 C++ 编写的通用高性能矩阵运算库，利用模板编程技术支持不同的数据类型，通过扁平化的一维数组管理内存以提高缓存效率，并提供丰富的运算符重载接口实现类似数学公式的调用语法。

## 功能特性

1. **模板矩阵类**：支持不同的数据类型（如 double、float、int 等）
2. **连续内存存储**：使用标准向量容器连续存储元素数据，提高缓存效率
3. **安全元素访问**：提供带边界检查的元素访问方法，防止越界错误
4. **基础构造函数**：支持动态设定行数与列数，创建零矩阵、单位矩阵以及从数据列表构建矩阵
5. **输入输出流重载**：允许用户将矩阵内容以格式化的文本方式直接打印到控制台或从流中读取数据
6. **矩阵四则运算**：支持同形状矩阵间的加法与减法，支持标量乘法和标准矩阵乘法
7. **线性代数变换**：提供转置函数、行列式计算和逆矩阵计算功能
8. **高斯消元法**：实现高斯消元算法，用于将矩阵处理为行阶梯形式
9. **线性方程组求解器**：基于高斯消元法提供线性方程组求解功能
10. **异常处理机制**：定义专门的异常类来捕获维度不匹配、奇异矩阵等错误

## 安装与编译

### 依赖项

- C++17 或更高版本
- CMake 3.10 或更高版本

### 编译步骤

1. 创建构建目录：
```bash
mkdir build
cd build
```

2. 运行 CMake 配置项目：
```bash
cmake ..
```

3. 编译项目：
```bash
cmake --build .
```

4. 运行示例程序：
```bash
./matrix_example
```

## 使用示例

### 包含头文件

```cpp
#include "matrix.h"
```

### 创建矩阵

```cpp
// 创建一个 2x2 的矩阵
Matrix<double> mat(2, 2);
mat(0, 0) = 1;
mat(0, 1) = 2;
mat(1, 0) = 3;
mat(1, 1) = 4;

// 创建零矩阵
Matrix<double> zero_mat = Matrix<double>::zero(3, 3);

// 创建单位矩阵
Matrix<double> identity_mat = Matrix<double>::identity(3);
```

### 矩阵运算

```cpp
Matrix<double> mat1(2, 2);
Matrix<double> mat2(2, 2);

// 矩阵加法
Matrix<double> sum = mat1 + mat2;

// 矩阵减法
Matrix<double> diff = mat1 - mat2;

// 矩阵乘法
Matrix<double> product = mat1 * mat2;

// 标量乘法
Matrix<double> scalar_product = mat1 * 2.5;
```

### 线性代数变换

```cpp
// 转置矩阵
Matrix<double> transposed = mat.transpose();

// 计算行列式
double det = mat.determinant();

// 计算逆矩阵
Matrix<double> inverse = mat.inverse();
```

### 线性方程组求解

```cpp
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
```

## 异常处理

MatrixForge 定义了以下异常类：

- `MatrixDimensionMismatch`：矩阵维度不匹配时抛出
- `SingularMatrix`：矩阵奇异（不可逆）时抛出
- `NonSquareMatrix`：非方阵进行方阵操作时抛出

使用时应捕获这些异常：

```cpp
try {
    Matrix<double> result = mat1 * mat2;
} catch (const MatrixDimensionMismatch& e) {
    std::cerr << "Error: " << e.what() << std::endl;
} catch (const SingularMatrix& e) {
    std::cerr << "Error: " << e.what() << std::endl;
} catch (const NonSquareMatrix& e) {
    std::cerr << "Error: " << e.what() << std::endl;
}
```

## 许可证

本项目采用 MIT 许可证，详情请见 LICENSE 文件。
