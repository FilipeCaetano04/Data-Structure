#include <iostream>
using namespace std;

#include <iostream>
#include <stdexcept>

using namespace std;

class Matrix {
private:
    int rows;
    int cols;
    double **M;


    public:
    Matrix(int num_rows, int num_columns) : rows(num_rows), cols(num_columns) {
        M = new double* [rows];
        for (int i = 0; i < rows; ++i) {
            M[i] = new double[cols];
        }
    }

    // Copy Constructor
    Matrix(const Matrix &other) : rows(other.rows), cols(other.cols) {
        M = new double* [rows];
        for (int i = 0; i < rows; ++i) {
            M[i] = new double[cols];
            for (int j = 0; j < cols; ++j) {
                M[i][j] = other.M[i][j];
            }
        }
    }

    // Copy Assignment Operator
    Matrix& operator=(const Matrix& other) {
        if (this == &other) return *this; // Prevent self-assignment

        // Free existing memory
        for (int i = 0; i < rows; ++i) {
            delete[] M[i];
        }
        delete[] M;

        // Allocate new memory and copy
        rows = other.rows;
        cols = other.cols;
        M = new double* [rows];
        for (int i = 0; i < rows; ++i) {
            M[i] = new double[cols];
            for (int j = 0; j < cols; ++j) {
                M[i][j] = other.M[i][j];
            }
        }
        return *this;
    }

     // Element access via operator()
    double& operator()(int r, int c) {
        return M[r][c];
    }

    // Const version for read-only access
    const double& operator()(int r, int c) const {
        return M[r][c];
    }

    int getRows() const { return rows; }
    int getCols() const { return cols; }

    // void atribuir(int indiceLinha, int indiceColuna, double valor) {
    //     M[indiceLinha][indiceColuna] = valor;
    // }

    // double acessar(int indiceLinha, int indiceColuna) {
    //     return M[indiceLinha][indiceColuna];
    // }

    void read() {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                cin >> M[i][j];
            }
        }
    }

    void print() const {
        for (int i = 0; i < rows; ++i) {
            cout << '\n';
            for (int j = 0; j < cols; ++j) {
                cout << M[i][j] << ' ';
            }
        }
        cout << '\n';
    }

    ~Matrix() {
        for (int i = 0; i < rows; ++i) {
            delete[] M[i];
        }
        delete[] M;
    }
};

Matrix add(const Matrix& A, const Matrix& B) {
    if (A.getRows() != B.getRows() || A.getCols() != B.getCols()) {
        throw std::invalid_argument("Matrices must have the same dimensions to be added.");
    }
    
    Matrix C(A.getRows(), A.getCols());
    for (int i = 0; i < A.getRows(); ++i) {
        for (int j = 0; j < A.getCols(); ++j) {
            C(i, j) = A(i, j) + B(i, j);    
        }
    }
    return C;
}

int main() {
    cout << "Enter 2x2 Matrix A:\n";
    Matrix A(2, 2);
    A.read();

    cout << "Enter 2x2 Matrix B:\n";
    Matrix B(2, 2);
    B.read();

    cout << "\nResult of A + B:";
    Matrix C = add(A, B);
    C.print();
    
    return 0;
}