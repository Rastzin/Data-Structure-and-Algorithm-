#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

Node* addNode(Node* root, int value) {
    if (root == nullptr)
        return new Node(value);

    if (value < root->data)
        root->left = addNode(root->left, value);
    else if (value > root->data)
        root->right = addNode(root->right, value);

    return root;
}

bool findValue(Node* root, int value) {
    if (root == nullptr)
        return false;

    if (root->data == value)
        return true;

    if (value < root->data)
        return findValue(root->left, value);

    // FIXED: Added the missing 'value' parameter to the recursive call
    return findValue(root->right, value);
}

void displayInorder(Node* root) {
    if (root == nullptr)
        return;

    displayInorder(root->left);
    cout << root->data << " ";
    displayInorder(root->right);
}

void displayPreorder(Node* root) {
    if (root == nullptr)
        return;

    cout << root->data << " ";
    displayPreorder(root->left);
    displayPreorder(root->right);
}

void displayPostorder(Node* root) {
    if (root == nullptr)
        return;

    displayPostorder(root->left);
    displayPostorder(root->right);
    cout << root->data << " ";
}

Node* smallest(Node* root) {
    while (root && root->left)
        root = root->left;

    return root;
}

Node* largest(Node* root) {
    while (root && root->right)
        root = root->right;

    return root;
}

Node* removeNode(Node* root, int value) {
    if (root == nullptr)
        return nullptr;

    if (value < root->data) {
        root->left = removeNode(root->left, value);
    }
    else if (value > root->data) {
        root->right = removeNode(root->right, value);
    }
    else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = smallest(root->right);
        root->data = temp->data;
        root->right = removeNode(root->right, temp->data);
    }

    return root;
}

int main() {
    Node* root = nullptr;

    int values[] = {50, 30, 70, 20, 40, 60, 80};

    for (int i = 0; i < 7; i++)
        root = addNode(root, values[i]);

    cout << "Inorder: ";
    displayInorder(root);

    cout << "\nPreorder: ";
    displayPreorder(root);

    cout << "\nPostorder: ";
    displayPostorder(root);

    int searchNumber = 40;

    if (findValue(root, searchNumber))
        cout << "\n" << searchNumber << " found in the tree.";
    else
        cout << "\nValue not found.";

    cout << "\nMinimum value: " << smallest(root)->data;
    cout << "\nMaximum value: " << largest(root)->data;

    root = removeNode(root, 30);

    cout << "\nInorder after deletion: ";
    displayInorder(root);

    return 0;
}
