// Implementation of an unlimited queue via linked list
#include <iostream>
#include <stdexcept>

class Queue {
private:
    struct Node {
        int value;
        Node *next;
    };

    Node *start, *end;

    public:
    Queue() : start(nullptr), end(nullptr) {}

    bool isEmpty() {
        return start == nullptr;
    }

    void enqueue(int value) {
        Node *newNode = new Node{value, nullptr};
        
        if (isEmpty()) {
            start = newNode;
        } else {
            end->next = newNode;
        }
        
        end = newNode;
    }

    // Pre-condition: queue is not empty
    void dequeue() {
        if (isEmpty()) {
            return;
        }

        Node *temp = start;
        start = start->next;
        delete temp;
        
        if (start == nullptr) {
            end = nullptr;
        }
    }

    // Pre-condition: queue is not empty
    int peek() {
        if (isEmpty()) {
            throw std::runtime_error("Cannot peek into an empty queue.");
        }
        return start->value;
    }

    ~Queue() {
        while (!isEmpty()) {
            dequeue();
        }
    }
};

int main() {

    Queue queue;
    std::cout << "Digite um elemento ou 0 para parar.\n";
    while (true) {
        std::cout << "elemento: ";
        int elem;
        std::cin >> elem;

        if (elem == 0) break;

        queue.enqueue(elem);
    }

    std::cout << "Elementos desenfilados: ";
    while (!queue.isEmpty()) {
        std::cout << queue.peek() << ' ';
        queue.dequeue();
    }
    std::cout << '\n';
    
    return 0;
}