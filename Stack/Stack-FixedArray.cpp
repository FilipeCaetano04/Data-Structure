// Implementation of a limited-size stack
// Stack of integers

#include <iostream>
using namespace std;

constexpr int CAPACITY = 5;
struct Stack {
    int size;
    int elements[CAPACITY];
};

void initialize(Stack &s) {
    s.size = 0;
}

bool isEmpty(Stack &s) {
    return s.size == 0;
}

bool isFull(Stack &s) {
    return s.size == CAPACITY;
}

// Returns true on success, false on failure (stack full)
bool push(Stack &s, int value) {
    if (isFull(s)) {
        return false;
    }
    s.elements[s.size] = value;
    s.size++;
    return true;
}

// Returns true on success, false on failure (stack empty)
bool pop(Stack &s) {
    if (isEmpty(s)) {
        return false;
    }
    s.size--;
    return true;
}

// Pre-condition: Stack should not be empty.
int peek(Stack &s) {
    if (isEmpty(s)) {
        cout << "Error: Stack is empty.\n";
        return -1;
    }
    return s.elements[s.size - 1];
}

int main() {
    Stack stack;
    initialize(stack);

    while (true) {
        cout << "Escolha uma opcao (Empilhar(E), Desempilhar(D), Topo(T), Vazia(V), Cheia(C), Sair(S)): ";
        char option;
        cin >> option;

        if (option == 'E') {
            cout << "Elemento a ser empilhado: ";
            int element;
            cin >> element;

            if (!push(stack, element)) {
                cout << "Pilha está cheia! Não é possível empilhar.\n";
            }
        }

        else if (option == 'D') {
            if (!pop(stack)) {
                cout << "Pilha está vazia! Não é possível desempilhar.\n";
            }
        }

        else if (option == 'T') {
            if (!isEmpty(stack)) {
                cout << "Elemento do topo: " << peek(stack) << "\n";
            } else {
                cout << "Pilha está vazia.\n";
            }
        }

        else if (option == 'V') {
            if (isEmpty(stack)) cout << "Pilha está vazia!\n";
            else cout << "Pilha não está vazia.\n";
        }

        else if (option == 'C') {
            if (isFull(stack)) cout << "Pilha está cheia!\n";
            else cout << "Pilha não está cheia!\n";
        }

        else if (option == 'S') break;

        else cout << "Opcao invalida!\n";
    }

    return 0;
}