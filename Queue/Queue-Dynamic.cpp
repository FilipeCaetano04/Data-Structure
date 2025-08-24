#include <iostream>
#include <exception>
using namespace std;

template <typename T>
struct Queue {
    int first;
    int size;
    int capacity;
    T *elements;
};

template <typename T>
void initialize(Queue<T> &q) {
    q.size = 0;
    q.first = 0;
    q.capacity = 1;
    q.elements = new T[q.capacity]{};
}

template <typename T>
bool isEmpty(Queue<T> &q) {
    return q.size == 0;
}

template <typename T>
bool isFull(Queue<T> &q) {
    return q.size == q.capacity;
}

template <typename T>
void resize(Queue<T> &q, int newCapacity) {
    T *temp = new T[newCapacity]{};

    for (int i = 0; i < q.size; ++i) {
        temp[i] = q.elements[(q.size + i) % q.capacity];
    }

    delete[] q.elements;
    q.elements = temp;
    q.capacity = newCapacity;
    q.front = 0;
}

template <typename T>
void enqueue(Queue<T> &q, T element) {
    if (isFull(q)) {
        resize(q, q.capacity * 2);
    }
    
    // Calculate rear index using circular logic
    int rear_index = (q.front + q.size) % q.capacity;
    q.elements[rear_index] = element;
    q.size++;
}

template <typename T>
void dequeue(Queue<T> &q) {
    if (isEmpty(q)) {
        return;
    }

    q.front = (q.front + 1) % q.capacity;
    q.size--;

    // Shrink the array if it's mostly empty, but don't let capacity be 0.
    if (q.size > 0 && q.size <= q.capacity / 4) {
        resize(q, q.capacity / 2);
    }
}

template <typename T>
T peek(Queue<T> &q) {
    if (isEmpty(q)) {
        throw runtime_error("Cannot peek an empty queue.");
    }
    return q.elements[q.front];
}

template <typename T>
void display(Queue<T> &q) {
    cout << "Queue (front to back): ";
    for (int i = 0; i < q.size; i++) {
        cout << q.elements[(q.front + i) % q.capacity] << " ";
    }
    cout << endl;
}

template <typename T>
void destroy(Queue<T> &q) {
    delete[] q.elements;
}

int main() {
    
    try {

        Queue<int> queue;
        initialize(queue);

        char option = -1;
        while (option != 'S') {
            cout << "Escolha uma opcao (Enfilar(E), Desenfilar(D), Primeiro(P), Vazia(V), Mostrar(M)), Sair(S): ";
            cin >> option;

            switch (option) {
                case 'E':
                    cout << "Elemento a ser enfilada: ";
                    int element;
                    cin >> element;
                    enqueue(queue, element);
                    break;
                
                case 'D':
                    if (!isEmpty(queue)) {
                        cout << "Desenfilado: " << peek(queue) << endl;
                        dequeue(queue);
                    } else {
                        cout << "Fila está vazia!\n";
                    }
                    break;

                case 'P':
                    try {
                        cout << "Primeiro elemento: " << peek(queue) << '\n';
                    } catch (const exception &e) {
                        cout << e.what() << '\n';
                    }
                    break;

                case 'V':
                    if (isEmpty(queue)) cout << "Fila está vazia!\n";
                    else cout << "Fila não está vazia.\n";
                    break;

                case 'M':
                    display(queue);
                    break;

                case 'S':
                    break;

                default:
                    cout << "Opcao invalida!...\nTente novamente!...\n";
                    break;
            }
        }
        
        destroy(queue);
        return 0;
        
    } catch (const exception &e) {
        cerr << "EXCECAO: " << e.what() << '\n';
        return 1;
    }

}