#include <iostream>
using namespace std;

struct Entry {
    int key;
    string value;
};

constexpr int CAPACITY = 5;
struct Dictionary {
    Entry entries[CAPACITY];
    int size;
};

void initialize(Dictionary &dict) {
    dict.size = 0;
}

void insert(Dictionary &dict, int key, string value) {
    // Check if key already exists to update it
    for (int i = 0; i < dict.size; i++) {
        if (dict.entries[i].key == key) {
            dict.entries[i].value = value;
            return; // Exit after updating
        }
    }

    // If key is new and there is space, insert it
    if (dict.size < CAPACITY) {
        dict.entries[dict.size].key = key;
        dict.entries[dict.size].value = value;
        dict.size++;
    }
}

string find(Dictionary &dict, int key) {
    for (int i = 0; i < dict.size; i++) {
        if (dict.entries[i].key == key) {
            return dict.entries[i].value;
        }
    }
    return "No corresponding key found!";
}

void remove(Dictionary &dict, int key) {
    for (int i = 0; i < dict.size; i++) {
        if (dict.entries[i].key == key) {
            // Replace the found entry with the last one
            dict.entries[i] = dict.entries[dict.size - 1];
            dict.size--;
            return; // Exit after removing
        }
    }
}

int main(){
    Dictionary dictionary;
    initialize(dictionary);

    while (true) {
        cout << "Escolha uma opcao (Inserir(I), Remover(R), Consultar(C), Sair(S)): ";
        char option;
        cin >> option;

        if (option == 'I') {
            cout << "Informe a chave(inteira): ";
            int key;
            cin >> key;

            cout << "Informe o valor(string): ";
            string value;
            cin >> value;
            insert(dictionary, key, value);
        }

        else if (option == 'R') {
            cout << "Informe a chave(inteira) que deseja remover: ";
            int key;
            cin >> key;
            remove(dictionary, key);
        }

        else if (option == 'C') {
            cout << "Informe a chave(inteira) do valor que deseja consultar: ";
            int key;
            cin >> key;
            cout << find(dictionary, key) << "\n";
        }

        else if (option == 'S') break;

        else cout << "Opcao invalida!\n";
    } 

    return 0;
}