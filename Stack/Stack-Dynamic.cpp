#include <iostream>
#include <exception>
#include <algorithm> // For std::copy
#include <string>

using namespace std;

template <typename T>
struct Stack {
    int capacity;
    int size;
    T *elements;
};

template <typename T>
void initialize(Stack<T> &s) {
    s.size = 0;
    s.capacity = 3; // Initial capacity
    s.elements = new T[s.capacity]{};
}

template <typename T>
bool isEmpty(Stack<T> &s) {
    return s.size == 0;
}

template <typename T>
bool isFull(Stack<T> &s) {
    return s.size == s.capacity;
}

// Dynamic resizing
template <typename T>
void push(Stack<T> &s, T element) {
    if (isFull(s)) {
        int newCapacity = 2 * s.capacity;
        T *temp = new T[newCapacity]{};
        copy(s.elements, s.elements + s.size, temp);
        
        delete[] s.elements;
        s.capacity = newCapacity;
        s.elements = temp;
    }
    s.elements[s.size] = element;
    s.size++;
}

template <typename T>
void pop(Stack<T> &s) {
    if (isEmpty(s)) return;
    s.size--;
}

template <typename T>
T peek(Stack<T> &s) {
    if (isEmpty(s)) {
        throw std::runtime_error("Pilha está vazia.");
    }
    return s.elements[s.size - 1];
}

template <typename T>
void display(Stack<T> &s) {
    cout << "Stack (top to bottom):\n";
    for (int i = s.size; i > 0; i--) {
        cout << "Position " << i << ": " << s.elements[i - 1] << '\n';
    }
}

template <typename T>
void destroy(Stack<T> &s) {
    delete[] s.elements;
}

template <typename T>
void runStackMenu(Stack<T>& stack, const string& typeName) {
    char option = 0;
    while (toupper(option) != 'S') {
        cout << "\nEscolha uma opcao para pilha de " << typeName << " (Empilhar(E), Desempilhar(D), Topo(T), Mostrar(M), Vazia(V), Sair(S)): ";
        cin >> option;
        switch (toupper(option)) {
            case 'E': {
                cout << "Elemento a ser empilhado: ";
                T element;
                cin >> element;
                push(stack, element);
                break;
            }

            case 'D':
                if (isEmpty(stack)) cout << "Pilha está vazia!\n";
                else pop(stack);
                break;

            case 'T':
                try {
                    cout << "Elemento do topo: " << peek(stack) << '\n';
                } catch (const std::exception& e) {
                    cout << e.what() << '\n';
                }
                break;

            case 'M':
                display(stack);
                break;

            case 'V':
                if (isEmpty(stack)) cout << "Pilha está vazia!\n";
                else cout << "Pilha não está vazia!\n";
                break;

            case 'S':
                break;

            default:
                cout << "Opção inválida!\n";
                break;
        }
    }
}

int main() {

    try {

        Stack<int> int_stack;
        Stack<char> char_stack;
        initialize(int_stack);
        initialize(char_stack);

        cout << "Escolha um tipo de pilha (int/char): ";
        string type;
        cin >> type;
        
        if (type == "int") {
            runStackMenu(int_stack, "int");
        } else if (type == "char") {
            runStackMenu(char_stack, "char");
        }

        destroy(int_stack);
        destroy(char_stack);
        
        return 0;
        
    } catch (const exception &e) {
        cerr << "EXCECAO: " << e.what() << '\n';
        return 1;
    }

}