#include <iostream>
using namespace std;

// Set implemented via Binary Search Tree
class SetBST {
    struct Node {
        Node *left;
        double value;
        Node *right;
    };

    public:

    Node *root;

    SetBST() {
        root = nullptr;
    }

    bool isEmpty() {
        return root == nullptr;
    }

    // Pre-condition: The value is not already in the set.
    void insert(double value) {
        Node *newNode = new Node{nullptr, value, nullptr};

        if (isEmpty()) {
            root = newNode;
            return;
        }

        Node *current = root;
        
        while (current != nullptr) {
            if (value < current->value) {
                if (current->left == nullptr) {
                    current->left = newNode;
                    return;
                }
                current = current->left;
            } else { // Value is greater (duplicates are ignored by pre-condition)
                if (current->right == nullptr) {
                    current->right = newNode;
                    return;
                }
                current = current->right;
            }
        }
    }

    bool contains(double value) {
        Node *current = root;
        while (current != nullptr) {
            if (value < current->value) {
                current = current->left;
            } else if (value > current->value) {
                current = current->right;
            } else { // value == current->value
                return true;
            }
        }
        return false;
    }

    void insertIfNew(double value) {
        if (!contains(value)) {
            insert(value);
        }
    }

    void remove(double value) {
        Node *current = root;
        Node **parentLink = &root; // Pointer to the pointer that points to 'current'

        // Find the node to remove
        while (current != nullptr) {
            if (value < current->value) {
                parentLink = &current->left;
                current = current->left;
            } else if (value > current->value) {
                parentLink = &current->right;
                current = current->right;
            } else {
                break; // Node found
            }
        }

        // If value is not in the tree, do nothing
        if (current == nullptr) {
            return;
        }

        // Case 1: Node has no right child (covers 0 children and only left child)
        if (current->right == nullptr) {
            *parentLink = current->left;
        }
        // Case 2: Node has no left child
        else if (current->left == nullptr) {
            *parentLink = current->right;
        }
        // Case 3: Node has two children
        else {
            // Find the successor (the leftmost node in the right subtree)
            Node *successor = current->right;
            Node **parentLinkOfSuccessor = &current->right;

            while (successor != nullptr) {
                parentLinkOfSuccessor = &successor->left;
                successor = successor->left;
            }

            // Unlink successor from its original position
            *parentLinkOfSuccessor = successor->right;

            // Replace the 'current' node with the 'successor'
            *parentLink = successor;
            successor->left = current->left;
            successor->right = current->right;
        }

        delete current;
    }

    // Recursive helper to calculate the height of a subtree
    int height(Node *node) {
        if (node == nullptr) {
            return 0;
        }

        int leftHeight = height(node->left);
        int rightHeight = height(node->right);

        return 1 + max(leftHeight, rightHeight);
    }

    int getTreeHeight() {
        return height(root);
    }

    int printNodeHeight(Node *node) {
        if (node == nullptr) {
            return 0;
        }

        // Note: This assumes you have a translated 'height' function.
        int leftHeight = height(node->left);
        int rightHeight = height(node->right);

        // This logic can be simplified, but here is the direct translation:
        int nodeHeight = (rightHeight > leftHeight) ? rightHeight + 1 : leftHeight + 1;
        
        cout << "Altura(" << node->value << "): " << nodeHeight << '\n';

        return nodeHeight;
    }

    // Recursive helper to destroy the tree and free memory
    void destroyTree(Node *node) {
        if (node != nullptr) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }

    ~SetBST() {
        destroyTree(root);
    }
};

int main() {
    SetBST mySet;
    mySet.insertIfNew(10.5);
    mySet.insertIfNew(5.2);
    mySet.insertIfNew(15.8);
    mySet.insertIfNew(7.1);

    cout << "Contains 7.1? " << (mySet.contains(7.1) ? "Yes" : "No") << endl;
    cout << "Contains 5.2? " << (mySet.contains(5.2) ? "Yes" : "No") << endl;
    mySet.remove(5.2);
    cout << "Contains 5.2 after removal? " << (mySet.contains(5.2) ? "Yes" : "No") << endl;
    cout << "Tree height: " << mySet.getTreeHeight() << endl;

    mySet.printNodeHeight(mySet.root);
    return 0;
}