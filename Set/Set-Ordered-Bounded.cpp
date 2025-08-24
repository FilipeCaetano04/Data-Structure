#include <iostream>
using namespace std;

constexpr int MAX_SIZE = 5; // Tamanho máximo

// Implementação de conjunto limitado; // Conjunto ordenado
struct Set {                
    int count;
    char elements[MAX_SIZE];
};

void initialize(Set &s) {
    s.count = 0;
}

bool isEmpty(Set &s) {
    return s.count == 0;
}

bool isFull(Set &s) {
    return s.count == MAX_SIZE;
}

int binarySearch(Set &s, char value) {
    int low = 0;
    int high = s.count - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2; // Equivale a (low + high) / 2
        if (value == s.elements[mid])
            return mid;
        else if (value < s.elements[mid])
            high = mid - 1;
        else
            low = mid + 1;
    }
    return -1;
}

int recursiveBinarySearch(Set &s, char value, int low, int high) {
    if (low <= high) {
        int mid = low + (high - low) / 2;
        if (value == s.elements[mid])
            return mid;
        else if (value < s.elements[mid])
            high = mid - 1;
        else
            low = mid + 1;
        return recursiveBinarySearch(s, value, low, high);
    }
    return -1;
}

bool contains(Set &s, char value) {
    int pos = binarySearch(s, value);
    return pos != -1;
}

bool insert(Set &s, char value) {
    if (!isFull(s)) {
        if (s.count == 0) {
            s.elements[s.count] = value;
            s.count++;
            return true;
        }

        int low = 0;
        int high = s.count - 1;
        int mid;

        while (low <= high) {
            mid = low + (high - low) / 2; // Equivale a (i + f) / 2
            if (value < s.elements[mid]) {
                high = mid - 1;
            } else if (value > s.elements[mid]) {
                low = mid + 1;
            }
        }

        int index = low;
        for (int j = s.count; j > index; j--) {
            s.elements[j] = s.elements[j - 1];
        }
        s.elements[index] = value;
        s.count++;
        return true;
    }
    return false;
}

bool removeElement(Set &s, char value) {
    if (isEmpty(s)) return false;

    int pos = binarySearch(s, value);
    for (int i = pos; i < s.count - 1; i++) {
        s.elements[i] = s.elements[i + 1];
    }
    s.count--;
    return true;
}

void display(Set &s) {
    for (int i = 0; i < s.count; i++) {
        if (i == 0)
            cout << "{ ";
        cout << s.elements[i] << " ";
        if (i == s.count - 1)
            cout << "}\n";
    }
}

int main() {
    Set mySet;
    initialize(mySet);

    while (true) {
        cout << "Escolha uma opcao (Inserir(I), Remover(R), Vazio(V), Cheio(C), Pertence(P), Mostrar(M), Sair(S)): ";
        char option;
        cin >> option;

        if (option == 'I') {
            cout << "Elemento a ser inserido: ";
            char element;
            cin >> element;
            if (!contains(mySet, element))
                insert(mySet, element);
        }

        else if (option == 'R') {
            cout << "Elemento a ser removido: ";
            char element;
            cin >> element;

            if (contains(mySet, element)) {
                removeElement(mySet, element);
            } else
                cout << "Elemento nao pertence!\n";
        }

        else if (option == 'V') {
            if (isEmpty(mySet))
                cout << "Conjunto vazio!\n";
            else
                cout << "Conjunto nao esta vazio!\n";
        }

        else if (option == 'C') {
            if (isFull(mySet))
                cout << "Conjunto cheio!\n";
            else
                cout << "Conjunto nao esta cheio\n";
        }

        else if (option == 'P') {
            char element;
            cin >> element;
            if (contains(mySet, element))
                cout << "Elemento encontrado!\n";
            else
                cout << "Elemento nao pertence!\n";
        }

        else if (option == 'M') {
            display(mySet);
        }

        else if (option == 'S')
            break;

        else
            cout << "Opcao invalida!\n";
        
    }

    return 0;
}