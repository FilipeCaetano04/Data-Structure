#include <iostream>
#include <string>
using namespace std;

// Dictionary implementation using a linked list
class Dictionary {
    struct Node {
        int key;
        std::string value;
        Node *next;
    };

    Node *head;

public:
    Dictionary() {
        head = nullptr;
    }

    void insert(int key, std::string value) {
        head = new Node{key, value, head};
    }

    struct QueryResult {
        bool found;
        std::string value;
    };

    QueryResult find(int key) {
        QueryResult result;
        Node *current = head;

        while (current != nullptr) {
            if (current->key == key) {
                result.found = true;
                result.value = current->value;
                return result;
            }
            current = current->next;
        }    
        
        result.found = false;
        return result;
    }

    void insertIfNew(int key, std::string value) {
        QueryResult r = find(key);
        if (!r.found) {
            insert(key, value);
        }
    }

    void remove(int key) {
        if (head == nullptr) return;

        if (head->key == key) {
            Node *temp = head;
            head = head->next;
            delete temp;
            return;
        }

        Node *current = head;
        while (current->next != nullptr) {
            if (current->next->key == key) {
                Node *nodeToDelete = current->next;
                current->next = nodeToDelete->next;
                delete nodeToDelete;
                return;
            }
            current = current->next;
        }
    }

    ~Dictionary() {
        while (head != nullptr) {
            Node *temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main() {
    
    return 0;
}