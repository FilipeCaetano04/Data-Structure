// Implementação de deque via lista duplamente encadeada

#include <iostream>

using namespace std;

class Deque {
    struct Node {
        Node *previous;
        int value;
        Node *next; 
    };
    
    Node *left, *right;

public:
    
    Deque() {
        left = right = nullptr;
    }

    bool isEmpty() {
        return (left == nullptr and right == nullptr);
    }

    void pushLeft(int value) {
        Node *newNode = new Node {nullptr, value, left};

        if (isEmpty()) {
            right = newNode;
        } else {
            left->previous = newNode;
        }

        left = newNode;
    }

    void pushRight(int value) {
        Node *newNode = new Node {right, value, nullptr};

        if (isEmpty()) {
            left = newNode;
        } else {
            right->next = newNode;
        }

        right = newNode;
    }

    void popLeft() {
        if (isEmpty()) return;
        Node *temp = left;
        left = left->next;

        if (left == nullptr) {
            right = nullptr;
        } else {
            left->previous = nullptr;
        }

        delete temp; 
    }

    void popRight() {
        if (isEmpty()) return;
        Node *temp = right;
        right = right->previous;

        if (right == nullptr) {
            left = nullptr;
        } else {
            right->next = nullptr;
        }

        delete temp;
    }

    int peekLeft() {
        if (!isEmpty()) {
            return left->value;
        }
        return -1; // Or throw an exception
    }

    int peekRight() {
        if (!isEmpty()) {
            return right->value;
        }
        return -1; // Or throw an exception
    }

    void display() {
        cout << "[ ";
        if (!isEmpty()) {
            Node *current = left;
            while (current != nullptr) {
                cout << current->value << ' ';
                current = current->next;
            }
        }
        cout << "]\n";
    }

    ~Deque() {
        while (!isEmpty()) {
            popLeft();
        }
    }
};

int main() {
    Deque deque;
    char oper;

    while(oper != 'Z'){
        cout << "Type the operation (Print(I), Push Rigth(R), Push Left(L), Pop Right(P), Pop Left(O), Show Rigth(S), Show Left(D), Empty?(E), Terminate Executation(Z)): ";
        cin >> oper;
        int val;
        switch(oper){
            case 'I':
                deque.display();
                break;

            case 'R':
                cout << "Type an integer to Push Rigth: ";
                cin >> val;
                deque.pushRight(val);
                break;

            case 'L':
                cout << "Type an integer to Push Front: ";
                cin >> val;
                deque.pushLeft(val);
                break;

            case 'P':
                deque.popRight();
                break;

            case 'O':
                deque.popLeft();
                break;

            case 'S':
                if (!deque.isEmpty()) cout << "Right: " << deque.peekRight() << "\n";
                else cout << "The deque is empty\n";
                break;

            case 'D':
                if (!deque.isEmpty()) cout << "Left: " << deque.peekLeft() << "\n";
                else cout << "The deque is empty\n";
                break;

            case 'E':   
                if (deque.isEmpty()) cout << "It's empty\n";
                else cout << "It's not empty\n";
                break;

            case 'Z':
                break;

            default:
                cout << "Invalid Operation\n"; 
                break;
        }
    }
    return 0;
}