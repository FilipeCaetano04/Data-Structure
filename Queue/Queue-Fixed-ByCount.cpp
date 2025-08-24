// Implementation of a fixed-size queue
// Using a start index and a size counter
// Queue of int

#include <iostream>
using namespace std;

constexpr int CAPACITY = 5;
struct Queue {
    int start, size;
    int elements[CAPACITY];
};

void initialize(Queue &q) {
    q.size = 0;
    q.start = 0; // Can be initialized to 0, as size is the authority
}

bool isEmpty(Queue &q) {
    return q.size == 0;
}

bool isFull(Queue &q) {
    return q.size == CAPACITY;
}

bool enqueue(Queue &q, int value) {
    if (isFull(q)) {
        return false;
    }
    
    // Calculate the rear index for insertion
    int end_index = (q.start + q.size) % CAPACITY;
    q.elements[end_index] = value;
    q.size++;
    return true;
}

bool dequeue(Queue &q) {
    if (isEmpty(q)) {
        return false;
    }

    q.start = (q.start + 1) % CAPACITY;
    q.size--;
    return true;
}

// Pre-condition: not isEmpty()
int peek(Queue &q) {
    return q.elements[q.start];
}

int main() {
    Queue queue;
    initialize(queue);

    while (true) {
        cout << "Escolha uma opcao (Enfilar(E), Desenfilar(D), Primeiro(P), Sair(S)): ";
        char option;
        cin >> option;

        if (option == 'E') {
            cout << "Elemento a ser enfilado: ";
            int element;
            cin >> element;
            if (enqueue(queue, element)) {
                cout << "Enfilado!...\n";
            } else {
                cout << "Impossivel enfilar, fila cheia!...\n";
            } 
        }

        else if (option == 'D') {
            if (!isEmpty(queue)) {
                cout << "Elemento desenfilado: " << peek(queue) << "\n";
                dequeue(queue);
            } else {
                cout << "Impossivel desenfilar, fila vazia!...\n";
            } 
        }

        else if (option == 'P') {
            if (!isEmpty(queue))
                cout << "Primeiro elemento: " << peek(queue) << "\n";
            else
                cout << "Fila vazia!...\n";
        }
        else if (option == 'S')
            break;

        else 
            cout << "Opcao invalida!...\n";
    } 
    
    return 0;
}