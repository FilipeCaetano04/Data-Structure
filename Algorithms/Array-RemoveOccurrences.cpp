#include <iostream>
using namespace std;

// Removes all occurrences of 'valueToRemove' from the array 'arr'.
int removeOccurrences(double *arr, int size, double valueToRemove) {
    // x: valor a ser removido
    int write_index = 0;

    for (int read_index = 0; read_index < size; read_index++) {
        if (arr[read_index] != valueToRemove) {
            arr[write_index] = arr[read_index];
            write_index++;
        }
    }

    return write_index;
}

int main() {
    double array[10] = {10, 2, -7, 4, 2, 2, 9, 2, 3, 2};
    
    int newSize = removeOccurrences(array, 10, 2);

    cout << "Current size: " << newSize << '\n';
    cout << "Array after removal: ";
    for (int i = 0; i < newSize; i++) {
        cout << array[i] << ' ';
    }
    cout << endl;
    
    return 0;
}