#include <iostream>
#include <stdexcept>
using namespace std;

// Part 4 - Set up the nodes for the tree
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

class BinarySearchTree {
private:
    Node* root;

    // Part 5 - Add a number to the tree
    Node* insert(Node* node, int value) {
        if (node == nullptr) {
            return new Node(value);
        }

        if (value < node->data) {
            node->left = insert(node->left, value);
        }
        else if (value > node->data) {
            node->right = insert(node->right, value);
        }
        // If the number is already there, don't add it again
        return node;
    }

    // Part 6 - Check if a number is in the tree
    bool search(Node* node, int value) const {
        if (node == nullptr) {
            return false;
        }
        if (node->data == value) {
            return true;
        }
        if (value < node->data) {
            return search(node->left, value);
        }
        else {
            return search(node->right, value);
        }
    }

    // Part 7 - Print the numbers in different orders
    void inorder(Node* node) const {
        if (node == nullptr) {
            return;
        }
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void preorder(Node* node) const {
        if (node == nullptr) {
            return;
        }
        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(Node* node) const {
        if (node == nullptr) {
            return;
        }
        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

    // Part 8 - Find the smallest and biggest numbers
    Node* findMin(Node* node) const {
        if (node == nullptr) {
            return nullptr;
        }
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    Node* findMax(Node* node) const {
        if (node == nullptr) {
            return nullptr;
        }
        while (node->right != nullptr) {
            node = node->right;
        }
        return node;
    }

    // Part 9 - Remove a number from the tree
    Node* remove(Node* node, int value) {
        if (node == nullptr) {
            return nullptr;
        }

        if (value < node->data) {
            node->left = remove(node->left, value);
        }
        else if (value > node->data) {
            node->right = remove(node->right, value);
        }
        else {
            // No children
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                return nullptr;
            }
            // Only has a right child
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            }
            // Only has a left child
            if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            // Two children: replace it with the next smallest number
            Node* next = findMin(node->right);
            node->data = next->data;
            node->right = remove(node->right, next->data);
        }
        return node;
    }

    // Part 14 - Clean up all the nodes when done
    void deleteTree(Node* node) {
        if (node == nullptr) {
            return;
        }
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    BinarySearchTree() {
        root = nullptr;
    }

    ~BinarySearchTree() {
        deleteTree(root);
    }

    // Don't copy a tree because both copies would point to the same nodes
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    bool empty() const {
        return root == nullptr;
    }

    void insert(int value) {
        root = insert(root, value);
    }

    bool search(int value) const {
        return search(root, value);
    }

    bool remove(int value) {
        if (search(value) == false) {
            return false;
        }
        root = remove(root, value);
        return true;
    }

    void inorder() const {
        inorder(root);
        cout << endl;
    }

    void preorder() const {
        preorder(root);
        cout << endl;
    }

    void postorder() const {
        postorder(root);
        cout << endl;
    }

    int minimum() const {
        if (empty()) {
            throw runtime_error("Tree is empty");
        }
        return findMin(root)->data;
    }

    int maximum() const {
        if (empty()) {
            throw runtime_error("Tree is empty");
        }
        return findMax(root)->data;
    }
};

// Part 15 - Test everything in main
int main() {
    cout << boolalpha;
    BinarySearchTree tree;

    cout << "Initially empty: " << tree.empty() << endl;

    int values[] = {50, 30, 70, 20, 40, 60, 80};
    for (int value : values) {
        tree.insert(value);
    }
    cout << "After inserting values, empty: " << tree.empty() << endl;

    // Try adding a duplicate
    tree.insert(30);

    // Test searching
    cout << "Search root (50): " << tree.search(50) << endl;
    cout << "Search leaf (20): " << tree.search(20) << endl;
    cout << "Search internal node (30): " << tree.search(30) << endl;
    cout << "Search missing value (75): " << tree.search(75) << endl;

    // Test all three traversals
    cout << "Inorder: ";
    tree.inorder();
    cout << "Preorder: ";
    tree.preorder();
    cout << "Postorder: ";
    tree.postorder();

    cout << "Minimum: " << tree.minimum() << endl;
    cout << "Maximum: " << tree.maximum() << endl;

    // Part 10 - Test removing different types of nodes
    cout << "Remove leaf (20): " << tree.remove(20) << endl;
    cout << "Inorder: ";
    tree.inorder();
    cout << "20 still exists: " << tree.search(20) << endl;

    cout << "Remove one-child node (30): " << tree.remove(30) << endl;
    cout << "Inorder: ";
    tree.inorder();
    cout << "30 still exists: " << tree.search(30) << endl;

    cout << "Remove two-child node (50): " << tree.remove(50) << endl;
    cout << "Inorder: ";
    tree.inorder();
    cout << "50 still exists: " << tree.search(50) << endl;

    cout << "Other values still exist: "
         << (tree.search(40) && tree.search(60) && tree.search(70) && tree.search(80)) << endl;
    cout << "Remove missing value (99): " << tree.remove(99) << endl;

    // Check what happens if the tree is empty
    BinarySearchTree emptyTree;
    try {
        cout << emptyTree.minimum() << endl;
    }
    catch (const runtime_error& error) {
        cout << "Empty minimum: " << error.what() << endl;
    }

    try {
        cout << emptyTree.maximum() << endl;
    }
    catch (const runtime_error& error) {
        cout << "Empty maximum: " << error.what() << endl;
    }

    return 0;
}
