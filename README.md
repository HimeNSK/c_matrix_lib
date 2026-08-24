<div align="center">

# 🔢 C Matrix Library

![C](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Standard](https://img.shields.io/badge/Standard-C99-3A8F3D?style=for-the-badge)
![Testing](https://img.shields.io/badge/Testing-Check-8A2BE2?style=for-the-badge&logo=checkmk&logoColor=white)
![Static Analysis](https://img.shields.io/badge/Analysis-Cppcheck-FF5722?style=for-the-badge)

`A dynamic matrix data structure and linear algebra library written in C.`

</div>

---

## 🎯 Overview
A fully functional implementation of a matrix calculator in C. It provides memory-safe creation/removal of matrices, core arithmetic operations, and advanced linear algebra transformations (determinants, inverses, transpositions).

## ✨ Key Features
- **Creation/Removal:** Dynamic memory allocation for matrices of any valid size.
- **Arithmetic:** Addition, subtraction, multiplication by a scalar, and matrix-by-matrix multiplication.
- **Transformations:** Transpose, calculation of minors, algebraic complements, determinants, and inverse matrices.
- **Comparison:** Element-wise matrix equality check.

## 🛠️ Engineering Standards
- **Testing:** Comprehensive unit testing using the `Check` framework.
- **Memory Safety:** Strict memory management, no leaks (verified by `Valgrind`).
- **Analysis:** Static analysis via `Cppcheck`, strict formatting via `Clang-format`.

## 🚀 Quick Start

```bash
# Clone the repository
git clone https://github.com/HimeNSK/c_matrix.git
cd c_matrix

# Build the static library
make all

# Run unit tests
make test
```

## 📂 Project Structure

```text
.
├── Makefile
├── src
│   ├── c_matrix.h      # Main API and s_matrix structure definition
│   ├── c_helpers.h     # Internal utility functions
│   ├── c_create.c      # create_matrix, remove_matrix
│   ├── c_eq.c          # eq_matrix
│   ├── c_arithmetic.c  # sum, sub, mult_number, mult_matrix
│   ├── c_transform.c   # transpose, calc_complements, determinant, inverse_matrix
│   └── c_calc.c        # Internal calculation helpers
└── tests
    ├── test_main.c
    ├── test_create_remove.c
    ├── test_eq.c
    ├── test_arithmetic.c
    └── test_transform.c
```

---
<div align="center">

# 🇷🇺 Библиотека матриц на C (Русский)

</div>

## 🎯 Обзор
Полноценная реализация калькулятора матриц на C. Обеспечивает безопасное создание/удаление матриц, базовые арифметические операции и продвинутые трансформации линейной алгебры.

## ✨ Основные возможности
- **Создание/Удаление:** Динамическое выделение памяти для матриц любого валидного размера.
- **Арифметика:** Сложение, вычитание, умножение на число, умножение матриц.
- **Трансформации:** Транспонирование, миноры, алгебраические дополнения, определители, обратные матрицы.
- **Сравнение:** Поблочное сравнение матриц на равенство.