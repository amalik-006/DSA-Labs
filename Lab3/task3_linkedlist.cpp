// ADINA MALIK -- 540739
// LAB 03
// strings, Memory Management, & Linked Lists

#include <iostream>

using namespace std;

// Node structure
struct Node {
    int data;
    Node* next;
    
    Node(int val) {
        data = val;
        next = nullptr;
    }
};

class SinglyLinkedList {
private:
    Node* head;

public:
    SinglyLinkedList() {
        head = nullptr;
    }

    // 1. Insert at head
    void insertAtHead(int value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        cout << "Node inserted at head successfully.\n";
    }

    // 2. Insert at 3rd location
    void insertAtThird(int value) {
        Node* newNode = new Node(value);
        
        // Handle lists with fewer than 2 nodes
        if (head == nullptr) {
            cout << "List is empty. Inserting as the first node instead.\n";
            head = newNode;
            return;
        }
        if (head->next == nullptr) {
            cout << "List has only 1 node. Inserting as the second node instead.\n";
            head->next = newNode;
            return;
        }

        // List has at least 2 nodes; insert at 3rd position
        Node* temp = head->next; // temp is now the 2nd node
        newNode->next = temp->next;
        temp->next = newNode;
        cout << "Node inserted at the 3rd location successfully.\n";
    }

    // 3. Display the list
    void displayList() {
        if (head == nullptr) {
            cout << "The list is currently empty.\n";
            return;
        }
        
        Node* temp = head;
        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }

    // 4. Delete the last node
    void deleteLast() {
        if (head == nullptr) {
            cout << "Cannot delete from an empty list.\n";
            return;
        }
        
        // Single node case
        if (head->next == nullptr) {
            delete head;
            head = nullptr;
            cout << "Last node deleted. The list is now empty.\n";
            return;
        }

        // Multiple nodes case
        Node* temp = head;
        while (temp->next->next != nullptr) {
            temp = temp->next;
        }
        
        delete temp->next;
        temp->next = nullptr;
        cout << "Last node deleted successfully.\n";
    }

    // 5. Count the number of nodes
    int countNodes() {
        int count = 0;
        Node* temp = head;
        while (temp != nullptr) {
            count++;
            temp = temp->next;
        }
        return count;
    }

    // 6. Reverse the list iteratively
    void reverseList() {
        if (head == nullptr || head->next == nullptr) {
            cout << "List reversed successfully.\n";
            return; // Nothing to reverse if 0 or 1 node
        }

        Node* prev = nullptr;
        Node* curr = head;
        Node* next = nullptr;

        while (curr != nullptr) {
            next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        head = prev;
        cout << "List reversed successfully.\n";
    }

    // 7. Search for a given value
    void searchValue(int value) {
        if (head == nullptr) {
            cout << "The list is empty.\n";
            return;
        }

        Node* temp = head;
        int position = 1;
        bool found = false;

        while (temp != nullptr) {
            if (temp->data == value) {
                cout << "Value " << value << " found at position " << position << ".\n";
                found = true;
                break;
            }
            temp = temp->next;
            position++;
        }

        if (!found) {
            cout << "Value " << value << " not found in the list.\n";
        }
    }
    
    // Destructor to free allocated memory
    ~SinglyLinkedList() {
        Node* temp = head;
        while (temp != nullptr) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }
};

int main() {
    SinglyLinkedList list;
    int choice;
    int value;

    do {
        cout << "\n================================\n";
        cout << "   Singly Linked List Menu\n";
        cout << "================================\n";
        cout << "1. Insert node at head\n";
        cout << "2. Insert node at 3rd position\n";
        cout << "3. Display list\n";
        cout << "4. Delete last node\n";
        cout << "5. Count nodes\n";
        cout << "6. Reverse list\n";
        cout << "7. Search for a value\n";
        cout << "8. Exit\n";
        cout << "Enter your choice (1-8): ";
        
        // Basic error handling for non-integer input
        if (!(cin >> choice)) {
            cin.clear(); 
            cin.ignore(10000, '\n'); 
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                cout << "Enter value to insert at head: ";
                cin >> value;
                list.insertAtHead(value);
                list.displayList();
                break;
            case 2:
                cout << "Enter value to insert at 3rd position: ";
                cin >> value;
                list.insertAtThird(value);
                list.displayList();
                break;
            case 3:
                list.displayList();
                break;
            case 4:
                list.deleteLast();
                list.displayList();
                break;
            case 5:
                cout << "Total number of nodes: " << list.countNodes() << "\n";
                break;
            case 6:
                list.reverseList();
                list.displayList();
                break;
            case 7:
                cout << "Enter value to search: ";
                cin >> value;
                list.searchValue(value);
                break;
            case 8:
                cout << "Exiting program. Memory will be deallocated.\n";
                break;
            default:
                cout << "Invalid choice. Please select a valid option from the menu.\n";
        }
    } while (choice != 8);

    return 0;
}