#include <iostream>
using namespace std;

const int MAX_SIZE = 64;

class Matrix {
private:
    int n;
    long long a[MAX_SIZE][MAX_SIZE];

public:
    Matrix(int size = 1) {
        n = size;
        for (int i = 0; i < MAX_SIZE; i++)
            for (int j = 0; j < MAX_SIZE; j++)
                a[i][j] = 0;
    }

    int size() const { return n; }
    long long get(int i, int j) const { return a[i][j]; }
    void set(int i, int j, long long value) { a[i][j] = value; }

    void read(int originalSize) {
        for (int i = 0; i < originalSize; i++)
            for (int j = 0; j < originalSize; j++)
                cin >> a[i][j];
    }

    void display(int originalSize) const {
        for (int i = 0; i < originalSize; i++) {
            for (int j = 0; j < originalSize; j++)
                cout << a[i][j] << " ";
            cout << '\n';
        }
    }

    static Matrix add(const Matrix &A, const Matrix &B, int sign) {
        Matrix C(A.n);
        for (int i = 0; i < A.n; i++)
            for (int j = 0; j < A.n; j++)
                C.a[i][j] = A.a[i][j] + sign * B.a[i][j];
        return C;
    }

    static Matrix quadrant(const Matrix &A, int row, int col) {
        int half = A.n / 2;
        Matrix Q(half);
        for (int i = 0; i < half; i++)
            for (int j = 0; j < half; j++)
                Q.a[i][j] = A.a[row + i][col + j];
        return Q;
    }

    static Matrix classical(const Matrix &A, const Matrix &B) {
        Matrix C(A.n);
        for (int i = 0; i < A.n; i++)
            for (int k = 0; k < A.n; k++)
                for (int j = 0; j < A.n; j++)
                    C.a[i][j] += A.a[i][k] * B.a[k][j];
        return C;
    }

    static Matrix multiply(const Matrix &A, const Matrix &B) {
        if (A.n == 1)
            return classical(A, B);

        int h = A.n / 2;
        Matrix a = quadrant(A, 0, 0);
        Matrix b = quadrant(A, 0, h);
        Matrix c = quadrant(A, h, 0);
        Matrix d = quadrant(A, h, h);
        Matrix e = quadrant(B, 0, 0);
        Matrix f = quadrant(B, 0, h);
        Matrix g = quadrant(B, h, 0);
        Matrix k = quadrant(B, h, h);

        Matrix p1 = multiply(add(a, d, 1), add(e, k, 1));
        Matrix p2 = multiply(add(c, d, 1), e);
        Matrix p3 = multiply(a, add(f, k, -1));
        Matrix p4 = multiply(d, add(g, e, -1));
        Matrix p5 = multiply(add(a, b, 1), k);
        Matrix p6 = multiply(add(c, a, -1), add(e, f, 1));
        Matrix p7 = multiply(add(b, d, -1), add(g, k, 1));

        Matrix c11 = add(add(add(p1, p4, 1), p5, -1), p7, 1);
        Matrix c12 = add(p3, p5, 1);
        Matrix c21 = add(p2, p4, 1);
        Matrix c22 = add(add(add(p1, p2, -1), p3, 1), p6, 1);

        Matrix C(A.n);
        for (int i = 0; i < h; i++)
            for (int j = 0; j < h; j++) {
                C.a[i][j] = c11.a[i][j];
                C.a[i][j + h] = c12.a[i][j];
                C.a[i + h][j] = c21.a[i][j];
                C.a[i + h][j + h] = c22.a[i][j];
            }
        return C;
    }
};

int main() {
    int n;
    cout << "Enter order of square matrices (maximum 64): ";
    cin >> n;
    if (n < 1 || n > MAX_SIZE) {
        cout << "Invalid matrix size.\n";
        return 0;
    }

    int padded = 1;
    while (padded < n) padded *= 2;
    if (padded > MAX_SIZE) {
        cout << "Required padded size is too large.\n";
        return 0;
    }

    Matrix A(padded), B(padded);
    cout << "Enter matrix A:\n";
    A.read(n);
    cout << "Enter matrix B:\n";
    B.read(n);

    Matrix C = Matrix::multiply(A, B);
    cout << "Product using Strassen's algorithm:\n";
    C.display(n);
    return 0;
}
