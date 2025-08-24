// Reverses the elements of an array using pointers/indices
#include <iostream>
#include <utility> 
using namespace std;

void reverse(double *arr, int size) {
    for (int i = 0, j = size - 1; i < size/2; i++) {
        swap(arr[i], arr[j - i]);
    }
}

int main() {
    const int MAX_SIZE = 10;
    double array[MAX_SIZE];
    int size;

    cout << "Forneca o tamanho do vetor (tamanho <= 10): ";
    cin >> size;

    // Input validation to prevent buffer overflow
    if (size < 0 || size > MAX_SIZE) {
        cout << "Error: Invalid size." << endl;
        return 1; // Exit with an error code
    }

    cout << "Forneca os elementos do vetor:" << '\n';
    for (int i = 0; i < size; i++) {
        cin >> array[i];
    }

    reverse(array, size);    

    for (int i = 0; i < size; i++) {
        cout << array[i] << " ";
    }

    return 0;
}