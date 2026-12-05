#include <iostream>
using namespace std;

// AVL tree node
struct Node {
    int data;
    int height;
    int count;
    Node* left;
    Node* right;

    // Constructor
    Node(int value) {
        data = value;
        height = 1;
        count = 1;
        left = right = nullptr;
    }
};

// Return the height of a node
int getHeight(Node* root) {
    return root ? root->height : 0;
}

// Calculate balance factor
int getBalance(Node* root) {
    return root ? getHeight(root->left) - getHeight(root->right) : 0;
}

// Update node height without using algorithm library
void updateHeight(Node* root) {
    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);

    root->height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

// Perform right rotation for left-heavy subtree
Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* temp = x->right;

    x->right = y;
    y->left = temp;

    updateHeight(y);
    updateHeight(x);

    return x;
}

// Perform left rotation for right-heavy subtree
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* temp = y->left;

    y->left = x;
    x->right = temp;

    updateHeight(x);
    updateHeight(y);

    return y;
}

// Restore AVL balance after an operation
Node* rebalance(Node* root) {
    if (!root)
        return root;

    updateHeight(root);

    int balance = getBalance(root);

    // Left Left case
    if (balance > 1 && getBalance(root->left) >= 0)
        return rotateRight(root);

    // Left Right case
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    // Right Right case
    if (balance < -1 && getBalance(root->right) <= 0)
        return rotateLeft(root);

    // Right Left case
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

// Insert an element and automatically rebalance the tree
Node* insert(Node* root, int value) {
    if (!root)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    else {
        root->count++;
        return root;
    }

    return rebalance(root);
}

// Find smallest element in a subtree
Node* findMinimum(Node* root) {
    while (root && root->left)
        root = root->left;

    return root;
}

// Find largest element in a subtree
Node* findMaximum(Node* root) {
    while (root && root->right)
        root = root->right;

    return root;
}

// Delete an element and restore AVL balance
Node* deleteNode(Node* root, int value) {
    if (!root)
        return nullptr;

    if (value < root->data)
        root->left = deleteNode(root->left, value);
    else if (value > root->data)
        root->right = deleteNode(root->right, value);
    else {
        // Decrease frequency if duplicate values exist
        if (root->count > 1) {
            root->count--;
            return root;
        }

        // Handle nodes with zero or one child
        if (!root->left || !root->right) {
            Node* child = root->left ? root->left : root->right;
            delete root;
            return child;
        }

        // Replace node with its inorder successor
        Node* successor = findMinimum(root->right);

        root->data = successor->data;
        root->count = successor->count;
        successor->count = 1;

        root->right = deleteNode(root->right, successor->data);
    }

    return rebalance(root);
}

// Display tree sideways with the root between subtrees
void printTree(Node* root, int space = 0) {
    if (!root)
        return;

    space += 6;

    printTree(root->right, space);

    for (int i = 6; i < space; i++)
        cout << " ";

    cout << root->data << "(" << root->count << ")" << '\n';

    printTree(root->left, space);
}

// Display k largest elements using reverse inorder traversal
void displayTopMaximum(Node* root, int k, int& printed, long long& sum) {
    if (!root || printed >= k)
        return;

    displayTopMaximum(root->right, k, printed, sum);

    for (int i = 0; i < root->count && printed < k; i++) {
        cout << root->data << " ";
        sum += root->data;
        printed++;
    }

    displayTopMaximum(root->left, k, printed, sum);
}

// Display k smallest elements using inorder traversal
void displayTopMinimum(Node* root, int k, int& printed, long long& sum) {
    if (!root || printed >= k)
        return;

    displayTopMinimum(root->left, k, printed, sum);

    for (int i = 0; i < root->count && printed < k; i++) {
        cout << root->data << " ";
        sum += root->data;
        printed++;
    }

    displayTopMinimum(root->right, k, printed, sum);
}

// Delete the selected k largest or smallest elements
void deleteTopK(Node*& root, int k, bool maximum) {
    for (int i = 0; i < k && root; i++) {
        Node* target = maximum ? findMaximum(root) : findMinimum(root);

        int value = target->data;

        cout << "\nDeleting: " << value << endl;

        root = deleteNode(root, value);

        cout << "Tree after deletion and rebalancing:\n";

        if (!root)
            cout << "Empty\n";
        else
            printTree(root);

        cout << "------------------------\n";
    }
}

// Release dynamically allocated memory
void destroyTree(Node* root) {
    if (!root)
        return;

    destroyTree(root->left);
    destroyTree(root->right);

    delete root;
}

// Main
int main() {
    Node* root = nullptr;

    int n, value;

    cout << "Enter number of elements: ";
    cin >> n;

    if (n <= 0) {
        cout << "No elements to insert\n";
        return 0;
    }

    cout << "Enter elements:\n";

    // Insert elements one by one
    for (int i = 0; i < n; i++) {
        cin >> value;

        root = insert(root, value);

        cout << "Tree after inserting " << value << ":\n";
        printTree(root);

        cout << "------------------------\n";
    }

    // Select the required query criterion
    cout << "Select criterion:\n";
    cout << "1. Maximum (largest first)\n";
    cout << "2. Minimum (smallest first)\n";
    cout << "3. Sum (sum of k largest elements)\n";

    int choice;

    cout << "Enter choice: ";
    cin >> choice;

    if (choice < 1 || choice > 3) {
        cout << "Invalid criterion\n";
        destroyTree(root);
        return 0;
    }

    int k;

    cout << "Enter k: ";
    cin >> k;

    if (k <= 0) {
        cout << "Invalid value of k\n";
        destroyTree(root);
        return 0;
    }

    int printed = 0;
    long long sum = 0;

    cout << "Top " << k << " elements: ";

    // Execute query according to selected criterion
    if (choice == 2)
        displayTopMinimum(root, k, printed, sum);
    else
        displayTopMaximum(root, k, printed, sum);

    if (printed == 0)
        cout << "None";

    cout << "\nTotal elements returned: " << printed << endl;

    if (choice == 3)
        cout << "Sum of top " << printed << " elements: " << sum << endl;

    // Delete selected elements and rebalance after each deletion
    cout << "Deleting top " << k << " elements:\n";
    deleteTopK(root, k, choice != 2);

    cout << "Final AVL Tree:\n";

    if (!root)
        cout << "Tree is empty\n";
    else
        printTree(root);

    destroyTree(root);

    return 0;
}
