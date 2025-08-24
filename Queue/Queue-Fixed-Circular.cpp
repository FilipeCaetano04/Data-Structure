// Implementation of a fixed-size circular queue
// Using start and end indices
// Queue of char

#include <iostream>
using namespace std;

constexpr int CAPACITY = 5;
struct Queue {
    int start, end;
    char elements[CAPACITY];
};

void initialize(Queue &q) {
    q.start = -1; // -1 indicates that the queue is empty
}

bool isEmpty(Queue &q) {
    return q.start == -1;
}

bool isFull(Queue &q) {
    if (isEmpty(q)) return false;
    return (q.end + 1) % CAPACITY == q.start;
}

bool enqueue(Queue &q, char value) {
    if (isFull(q)) {
        return false;
    }

    if (isEmpty(q)) {
        q.start = 0;
    } 
    
    q.end = (q.end + 1) % CAPACITY;   
    q.elements[q.end] = value;
    return true;
}

bool dequeue(Queue &q) {
    if (isEmpty(q)) {
        return false;
    }

    // If this was the last element, reset the queue to empty state
    if (q.start == q.end) {
        initialize(q);
    } else {
        q.start = (q.start + 1) % CAPACITY;
    }

    return true;
}

// Pre-condition: not isEmpty()
char peek(Queue &q) { 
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
            char element;
            cin >> element;

            if (enqueue(queue, element)) {
                cout << "Enfilado!...\n";
            }
            else{
                cout << "Impossivel enfilar, fila cheia!...\n";
            }
        }

        else if (option == 'D') {
            if (isEmpty(queue)) cout << "Impossivel desenfilar, fila vazia!...\n";

            else {
                cout << "Elemento desenfilado: " << peek(queue) << "\n";
                dequeue(queue);
            }
        }

        else if (option == 'P') {
            if (!isEmpty(queue)) cout << "Primeiro: " << peek(queue) << "\n";
            else cout << "Fila vazia!...\n";
        }

        else if (option == 'S') break;

        else cout << "Opcao invalida!...\n";
    }

    return 0;
}