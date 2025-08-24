#include <iostream>
#include <exception>
#include <stdexcept>

class Matrix {
private:
    int rows;
    int columns;
    double **M;

    public:
    // Constructor
    Matrix(int num_rows, int num_columns) : rows(num_rows), columns(num_columns), M(nullptr) {
        if (num_rows <= 0 || num_columns <= 0) {
            throw std::invalid_argument("Matrix dimensions must be positive.");
        }

        M = new double* [this->rows];
        for (int i = 0; i < this->rows; ++i) {
            M[i] = nullptr; // Initialize to null before allocation
        }

        // Note: Production code should handle allocation failures more robustly.
        // If a 'new' fails, all previously successful allocations should be deallocated.
        for (int i = 0; i < this->rows; ++i) {
            M[i] = new double[this->columns];
        }
    }

    double &operator()(int r, int c) {
        if (r < 0 || r >= rows || c < 0 || c >= columns) {
            throw std::out_of_range("Matrix index is out of range.");
        }
        return M[r][c];
    }

    ~Matrix() {
        if (M != nullptr) {
            for (int i = 0; i < this->rows; ++i) {
                delete[] M[i];
            }
            delete[] M;
        }
    }
};

int main() {
    try {
        int r, c;
        std::cout << "#rows: ";
        std::cin >> r;
        std::cout << "#columns: ";
        std::cin >> c;

        Matrix M(r, c);

        int i = 0, j = 0;
        double value = 3.14;
        M(0, 0) = value;
        
        std::cout << "M[" << i << "][" << j << "]: " << M(i, j) << '\n';

    } catch (const std::exception& e) {
        std::cerr << "EXCEPTION: " << e.what() << '\n';
    }
    
    return 0;
}