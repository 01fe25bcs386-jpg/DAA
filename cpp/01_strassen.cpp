// Lab 1.a: Strassen's Matrix Multiplication vs. Conventional Multiplication (C++17)
// Author: Ankit Kumar | Roll No. 631 | USN: 01FE25BCS386 | 3rd Semester

#include <algorithm>
#include <cassert>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

using Matrix = std::vector<long long>;

inline long long& at(Matrix& m, int stride, int r, int c) {
    return m[static_cast<size_t>(r) * stride + c];
}
inline long long at(const Matrix& m, int stride, int r, int c) {
    return m[static_cast<size_t>(r) * stride + c];
}

Matrix conventionalMultiply(const Matrix& A, const Matrix& B, int n) {
    Matrix C(static_cast<size_t>(n) * n, 0);
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            long long aik = at(A, n, i, k);
            for (int j = 0; j < n; ++j) {
                at(C, n, i, j) += aik * at(B, n, k, j);
            }
        }
    }
    return C;
}

Matrix addMat(const Matrix& A, const Matrix& B, int n) {
    Matrix R(A.size());
    for (size_t i = 0; i < A.size(); ++i) R[i] = A[i] + B[i];
    return R;
}

Matrix subMat(const Matrix& A, const Matrix& B, int n) {
    Matrix R(A.size());
    for (size_t i = 0; i < A.size(); ++i) R[i] = A[i] - B[i];
    return R;
}

Matrix strassenRec(const Matrix& A, const Matrix& B, int n, int cutoff) {
    if (n <= cutoff) {
        return conventionalMultiply(A, B, n);
    }

    int h = n / 2;
    size_t subSize = static_cast<size_t>(h) * h;
    Matrix A11(subSize), A12(subSize), A21(subSize), A22(subSize);
    Matrix B11(subSize), B12(subSize), B21(subSize), B22(subSize);

    for (int i = 0; i < h; ++i) {
        for (int j = 0; j < h; ++j) {
            at(A11, h, i, j) = at(A, n, i, j);
            at(A12, h, i, j) = at(A, n, i, j + h);
            at(A21, h, i, j) = at(A, n, i + h, j);
            at(A22, h, i, j) = at(A, n, i + h, j + h);

            at(B11, h, i, j) = at(B, n, i, j);
            at(B12, h, i, j) = at(B, n, i, j + h);
            at(B21, h, i, j) = at(B, n, i + h, j);
            at(B22, h, i, j) = at(B, n, i + h, j + h);
        }
    }

    // 7 Strassen recursive products
    Matrix M1 = strassenRec(addMat(A11, A22, h), addMat(B11, B22, h), h, cutoff);
    Matrix M2 = strassenRec(addMat(A21, A22, h), B11, h, cutoff);
    Matrix M3 = strassenRec(A11, subMat(B12, B22, h), h, cutoff);
    Matrix M4 = strassenRec(A22, subMat(B21, B11, h), h, cutoff);
    Matrix M5 = strassenRec(addMat(A11, A12, h), B22, h, cutoff);
    Matrix M6 = strassenRec(subMat(A21, A11, h), addMat(B11, B12, h), h, cutoff);
    Matrix M7 = strassenRec(subMat(A12, A22, h), addMat(B21, B22, h), h, cutoff);

    Matrix C(static_cast<size_t>(n) * n, 0);
    for (int i = 0; i < h; ++i) {
        for (int j = 0; j < h; ++j) {
            size_t idx = static_cast<size_t>(i) * h + j;
            at(C, n, i, j)         = M1[idx] + M4[idx] - M5[idx] + M7[idx];
            at(C, n, i, j + h)     = M3[idx] + M5[idx];
            at(C, n, i + h, j)     = M2[idx] + M4[idx];
            at(C, n, i + h, j + h) = M1[idx] - M2[idx] + M3[idx] + M6[idx];
        }
    }
    return C;
}

Matrix strassenMultiply(const Matrix& A, const Matrix& B, int n, int cutoff = 32) {
    if (n == 0) return {};
    int p = 1;
    while (p < n) p <<= 1;
    if (p == n) return strassenRec(A, B, n, cutoff);

    Matrix Ap(static_cast<size_t>(p) * p, 0), Bp(static_cast<size_t>(p) * p, 0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            at(Ap, p, i, j) = at(A, n, i, j);
            at(Bp, p, i, j) = at(B, n, i, j);
        }
    }
    Matrix Cp = strassenRec(Ap, Bp, p, cutoff);
    Matrix C(static_cast<size_t>(n) * n, 0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            at(C, n, i, j) = at(Cp, p, i, j);
    return C;
}

int main() {
    // Test 1 (Normal): 2x2 known product
    Matrix A2 = {2, 3, 1, 4}, B2 = {5, 1, 2, 6};
    Matrix C2 = strassenMultiply(A2, B2, 2, 1);
    assert((C2 == Matrix{16, 20, 13, 25}));

    // Test 2 (Boundary): 1x1 matrix
    Matrix A1 = {7}, B1 = {-3};
    assert((strassenMultiply(A1, B1, 1, 1) == Matrix{-21}));

    // Test 3 (Special): 3x3 non-power-of-two padded matrix
    Matrix A3 = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    Matrix B3 = {9, 8, 7, 6, 5, 4, 3, 2, 1};
    assert(strassenMultiply(A3, B3, 3, 2) == conventionalMultiply(A3, B3, 3));

    std::cout << "All 3 test cases (Normal, Boundary, Special) PASSED.\n";
    std::cout << "Sample 2x2 output: [" << C2[0] << ", " << C2[1] << "; " << C2[2] << ", " << C2[3] << "]\n\n";

    std::mt19937_64 rng(42);
    std::uniform_int_distribution<int> dist(-9, 9);

    std::cout << "Size,Conventional_ms,Strassen_ms\n";
    for (int n : {64, 128, 256, 512}) {
        Matrix A(static_cast<size_t>(n) * n), B(static_cast<size_t>(n) * n);
        for (auto& x : A) x = dist(rng);
        for (auto& x : B) x = dist(rng);

        auto t1 = std::chrono::steady_clock::now();
        Matrix cConv = conventionalMultiply(A, B, n);
        auto t2 = std::chrono::steady_clock::now();
        Matrix cStra = strassenMultiply(A, B, n, 32);
        auto t3 = std::chrono::steady_clock::now();

        assert(cConv == cStra);
        double msConv = std::chrono::duration<double, std::milli>(t2 - t1).count();
        double msStra = std::chrono::duration<double, std::milli>(t3 - t2).count();
        std::cout << n << "," << std::fixed << std::setprecision(3) << msConv << "," << msStra << "\n";
    }
    return 0;
}
