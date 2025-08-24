#include <iostream>
using namespace std;

constexpr int MAX_SIZE = 5; // Maximum size

// Implementation of a limited, unordered set
struct Set {
    int count;           // Current number of elements in the array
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

int linearSearch(Set &s, char value) {
    for (int i = 0; i < s.count; i++) {
        if (value == s.elements[i]) {
            return i; // Returns the index if found
        }
    }
    return -1; // Returns -1 if not found
}

bool contains(Set &s, char value) {
    int pos = linearSearch(s, value);
    return pos != -1;
}

// Necessita de uma pré-condição(pertence(x))
void insertNew(Set &s, char value) {
    if (!isFull(s)) {
        s.elements[s.count] = value;
        s.count++;
    }
}

bool remove(Set &s, char value) {
    int pos = linearSearch(s, value);
    if (pos != -1) {
        // Replace the element to be removed with the last element
        s.elements[pos] = s.elements[s.count - 1];
        s.count--;
        return true;
    }
    return false; // Element was not in the set
}

void display(Set &s) {
    if (isEmpty(s)) {
        cout << "{ }\n";
        return;
    }

    cout << "{ ";
    for (int i = 0; i < s.count; i++) {
        cout << s.elements[i] << (i == s.count - 1 ? "" : ", ");
    }
    cout << " }\n";
}

int main() {
    Set mySet;
    initialize(mySet);

    while (true) {
        cout << "Escolha a opcao (Inserir(I), Remover(R), Vazio(V), Cheio(C), Pertence(P), Mostrar(M), Sair(S)): ";
        
        char option;
        cin >> option;

        if (option == 'I') {
            cout << "Elemento a ser inserido: ";
            char element;
            cin >> element;

            if (isFull(mySet)) {
                cout << "Conjunto está cheio. Não pode ser inserido.\n";

            } else if (contains(mySet, element)) {
                cout << "Elemento já existe no conjunto.\n";

            } else {
                insertNew(mySet, element);
                cout << "Elemento inserido!\n";
            }
        }

        else if (option == 'R') {
            cout << "Elemento a ser removido: ";
            char element;
            cin >> element;

            if (remove(mySet, element))
                cout << "Elemento removido!\n";
            else 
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
            cout << "Elemento desejado: ";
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

        else if (option == 'S') {
            break;
        }

        else
            cout << "Opcao invalida!\n";
   }

    return 0;
}