#include <iostream>
using namespace std;

// BST Node
struct Node {
    int serviceID;
    int cost;
    Node* left;
    Node* right;

    Node(int id, int c) {
        serviceID = id;
        cost = c;
        left = nullptr;
        right = nullptr;
    }
};

// BST Implementation
class BST {

private:
    Node* root;

    Node* insertNode(Node* current, int id, int cost) {
        if (current == nullptr)
            return new Node(id, cost);

        if (cost < current->cost)
            current->left = insertNode(current->left, id, cost);
        else
            current->right = insertNode(current->right, id, cost);

        return current;
    }

    // Count BST Nodes
    int countNodes(Node* current) {
        if (current == nullptr)
            return 0;

        return 1 + countNodes(current->left)
                 + countNodes(current->right);
    }

    // Part A: Path Backtracking
    void findPaths(Node* current, int target, Node* path[], int depth) {
        if (current == nullptr)
            return;

        // Push current node into path
        path[depth] = current;
        depth++;

        // Check all paths ending at current node
        int sum = 0;

        for (int i = depth - 1; i >= 0; i--) {
            sum += path[i]->cost;

            if (sum == target) {
                cout << "Path: ";

                for (int j = i; j < depth; j++)
                    cout << path[j]->serviceID  << "(" << path[j]->cost << ") ";

                cout << endl;
            }
        }

        // Explore left and right subtrees
        findPaths(current->left, target, path, depth);
        findPaths(current->right, target, path, depth);

        // Backtracking: Remove current node
        depth--;
    }

    // Store BST nodes in sorted order
    void storeInorder(Node* current, Node* nodes[], int& index)
    {
        if (current == nullptr)
            return;

        storeInorder(current->left, nodes, index);

        nodes[index++] = current;

        storeInorder(current->right, nodes, index);
    }

    // Part B: Subset Backtracking
    void findSubsets(Node* nodes[], int n, int index, int target,
                     int currentSum, Node* selected[], int count)
    {
        // Target reached
        if (currentSum == target) {
            cout << "Subset: ";

            for (int i = 0; i < count; i++)
                cout << selected[i]->serviceID
                     << "(" << selected[i]->cost << ") ";

            cout << endl;
            return;
        }

        if (index == n)
            return;

        // BST ordering-based pruning
        if (currentSum + nodes[index]->cost > target)
            return;

        // Include current node
        selected[count] = nodes[index];

        findSubsets(nodes, n, index + 1, target,
                    currentSum + nodes[index]->cost,
                    selected, count + 1);

        // Backtracking: Exclude current node
        findSubsets(nodes, n, index + 1, target,
                    currentSum, selected, count);
    }

public:
    BST() { root = nullptr; }

    void insert(int id, int cost) {
        root = insertNode(root, id, cost);
    }

    void partA(int target) {

        int n = countNodes(root);
        Node** path = new Node*[n];

        cout << "\nPart A: Hierarchical Paths\n";

        findPaths(root, target, path, 0);

        delete[] path;
    }

    void partB(int target) {
        int n = countNodes(root);

        Node** nodes = new Node*[n];
        Node** selected = new Node*[n];

        int index = 0;

        storeInorder(root, nodes, index);

        cout << "\nPart B: Bounded Subsets\n";

        findSubsets(nodes, n, 0, target, 0, selected, 0);

        delete[] nodes;
        delete[] selected;
    }
};

int main() {

    BST tree;
    int n, target;

    cout << "Enter number of microservices: ";
    cin >> n;

    cout << "\nEnter Service ID and Monthly Cost:\n";

    for (int i = 0; i < n; i++) {
        int id, cost;

        cin >> id >> cost;

        tree.insert(id, cost);
    }

    cout << "\nEnter target budget: ";
    cin >> target;

    tree.partA(target);
    tree.partB(target);

    return 0;
}