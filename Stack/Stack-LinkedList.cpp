#include <iostream>
#include <stdexcept>

class Stack {
private:
    struct Node {
        int value;
        Node *next;
    };
    Node *top;

public:
    Stack() : top(nullptr) {}

    bool isEmpty() {
        return top == nullptr;
    }

    void push(int value) {
        top = new Node{value, top};
    }


    // Pre-condition: stack is not empty
    int peek() {
        if (isEmpty()) {
            throw std::runtime_error("Pilha está vazia.");
        }
        return top->value;
    }

    // Pre-condition: stack is not empty
    void pop() {
        if (isEmpty()) {
            return;
        }
        Node *temp = top;
        top = top->next;
        delete temp;
    }

    ~Stack() {
        while (!isEmpty()) {
            pop();
        }
    }

};

int main() {
    Stack stack;
    std::cout << "Digite um elemento ou 0 para parar.\n";

    while (true) {
        std::cout << "elemento: ";
        int elem;
        std::cin >> elem;

        if (elem == 0) break;

        stack.push(elem);
    }

    while(!stack.isEmpty()) {
        std::cout << stack.peek() << '\n';
        stack.pop();
    }
    return 0;
}