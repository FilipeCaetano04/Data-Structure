#include <iostream>
#include <string>
using namespace std;

// Dictionary implementation using a Hash Table with separate chaining
class DictionaryHashTable {
private:
    struct Node {
        int key;
        string value;
        Node *next;
    };
    
    Node **table;   // The hash table
    Node sentinel;  // Sentinel node to simplify search/delete
    int capacity, size;

    int hashFunction(int key, int capacity) {
        return key % capacity;
    }

    void resize(int newCapacity) {
        if (newCapacity < 1) newCapacity = 1; // Prevent resizing to zero
        Node **newTable = new Node* [newCapacity];

        for (int i = 0; i < newCapacity; ++i) newTable[i] = &sentinel;

        for (int i = 0; i < capacity; ++i) {
            Node *current = table[i];

            while (current != &sentinel) {
                Node *next = current->next;
                int index = hashFunction(current->key, newCapacity);
                current->next = newTable[index];
                newTable[index] = current;
                current = next;
            }
        }

        delete[] table;
        table = newTable;
        capacity = newCapacity;
    }

public:
    
    DictionaryHashTable() {
        capacity = 1;
        size = 0;
        table = new Node* [capacity];
        table[0] = &sentinel;
    }

    // Pre-condition: key is not already in the dictionary
    void insert(int key, std::string value) {
        if (size >= capacity) {
            resize(2 * capacity);
        }
        
        int index = hashFunction(key, capacity);
        table[index] = new Node {key, value, table[index]};
        ++size;
    }

    void remove(int key) {
        int index = hashFunction(key, capacity);
        Node *current = table[index];
        Node **previous_link = &table[index];
        
        while (current != &sentinel && current->key != key) {
            previous_link = &(current->next);
            current = current->next;
        }

        if (current != &sentinel) {
            *previous_link = current->next;
            delete current;
            --size;
        }

        if (capacity > 1 && size <= capacity / 4) {
            resize(capacity / 2);
        }
    }

    string find(int key) {
        int index = hashFunction(key, capacity);
        Node *current = table[index];

        while (current != &sentinel) {
            if (current->key == key) {
                return current->value;
            }
            current = current->next;
        }
        throw std::runtime_error("Key not found in dictionary.");
    }

    void display() {
        for (int i = 0; i < capacity; ++i) {
            cout << "T[" << i << "]: ";
            Node *current = table[i];
            if (current == &sentinel) {
                cout << "<empty>\n";
                continue;
            }
            
            while (current != &sentinel) {
                cout << current->key << ':' << current->value << " -> ";
                current = current->next;
            }
            cout << "SENTINEL\n";
        }
    }

    int getCapacity() {
        return capacity;
    }

    int getSize() {
        return size;
    }

    ~DictionaryHashTable() {
         for (int i = 0; i < capacity; ++i) {
            Node *current = table[i];
            while (current != &sentinel) {
                Node *temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
    }
    
};

int main() {
    try {
        DictionaryHashTable dict;

        dict.insert(10, "f");
        dict.insert(15, "l");
        dict.insert(18, "h");
        dict.insert(21, "g");
        dict.insert(25, "i");

        cout << "Tamanho: " << dict.getCapacity() << '\n';
        cout << "Quantidade: " << dict.getSize() << '\n';
        dict.display();

        dict.remove(18);
        cout << "Tamanho: " << dict.getCapacity() << '\n';
        cout << "Quantidade: " << dict.getSize() << '\n';
        dict.display();

        dict.remove(21);
        cout << "Tamanho: " << dict.getCapacity() << '\n';
        cout << "Quantidade: " << dict.getSize() << '\n';
        dict.display();

        dict.remove(25);
        cout << "Tamanho: " << dict.getCapacity() << '\n';
        cout << "Quantidade: " << dict.getSize() << '\n';
        dict.display();

        dict.remove(15);
        cout << "Tamanho: " << dict.getCapacity() << '\n';
        cout << "Quantidade: " << dict.getSize() << '\n';
        dict.display();


    } catch (const bad_alloc &e) {
        cerr << "falha na alocacao de memoria: " << e.what() << '\n';
        return 1;
    }

    return 0;
}