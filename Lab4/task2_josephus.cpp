#include <iostream>

using namespace std;

// Node for the circular linked list
struct Person
{
    int id;
    Person* next;
};

// Circular Linked List class
class CircularList
{
private:
    Person* head;
    Person* tail;

public:
    // Constructor
    CircularList()
    {
        head = nullptr;
        tail = nullptr;
    }

    // Destructor
    ~CircularList()
    {
        clear();
    }

    // 1. Create Circle
    void createCircle(int n)
    {
        // Make sure the list is empty before creating
        clear();

        if (n <= 0)
        {
            cout << "Number of people must be greater than 0.\n";
            return;
        }

        for (int i = 1; i <= n; i++)
        {
            Person* newPerson = new Person;

            newPerson->id = i;
            newPerson->next = nullptr;

            // First person
            if (head == nullptr)
            {
                head = newPerson;
                tail = newPerson;
                newPerson->next = head;
            }
            else
            {
                // Add person at the end
                newPerson->next = head;
                tail->next = newPerson;
                tail = newPerson;
            }
        }

        cout << "Circular list created with "
             << n << " people.\n";
    }

    // 2. Elimination Process
    void josephus(int k)
    {
        if (head == nullptr)
        {
            cout << "Circle is empty.\n";
            return;
        }

        if (k <= 0)
        {
            cout << "Step count must be greater than 0.\n";
            return;
        }

        Person* current = head;
        Person* previous = tail;

        cout << "\n--- Eliminated Order ---\n";

        // Continue until only one person remains
        while (current->next != current)
        {
            // Move k - 1 positions
            for (int count = 1; count < k; count++)
            {
                previous = current;
                current = current->next;
            }

            // Current person is eliminated
            cout << "Person " << current->id << " eliminated.\n";

            // Remove current from the circle
            previous->next = current->next;

            // Move to the next person
            Person* personToDelete = current;
            current = current->next;

            delete personToDelete;
        }

        // The remaining person is the survivor
        head = current;
        tail = current;

        cout << "\nSurvivor: Person "
             << current->id << endl;
    }

    // 3. Display the circular list
    void displayCircle()
    {
        if (head == nullptr)
        {
            cout << "Circle is empty.\n";
            return;
        }

        cout << "\n--- Current Circle ---\n";

        Person* temp = head;

        do
        {
            cout << "Person " << temp->id << " -> ";
            temp = temp->next;

        } while (temp != head);

        cout << "Person " << head->id << " (back to start)\n";
    }

    // 4. Display Survivor
    void displaySurvivor()
    {
        if (head == nullptr)
        {
            cout << "No survivor. Circle is empty.\n";
            return;
        }

        // If only one person remains
        if (head->next == head)
        {
            cout << "Survivor: Person "
                 << head->id << endl;
        }
        else
        {
            cout << "Elimination has not been completed yet.\n";
        }
    }

private:

    // Delete all nodes and reset the list
    void clear()
    {
        if (head == nullptr)
        {
            return;
        }

        // If there is only one node
        if (head->next == head)
        {
            delete head;
            head = nullptr;
            tail = nullptr;
            return;
        }

        Person* current = head->next;

        while (current != head)
        {
            Person* nextPerson = current->next;
            delete current;
            current = nextPerson;
        }

        delete head;

        head = nullptr;
        tail = nullptr;
    }
};


// Main function
int main()
{
    CircularList circle;

    int choice;

    do
    {
        cout << "\n=================================\n";
        cout << "       JOSEPHUS PROBLEM\n";
        cout << "=================================\n";
        cout << "1. Create Circle\n";
        cout << "2. Display Circle\n";
        cout << "3. Start Elimination\n";
        cout << "4. Display Survivor\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice)
        {
            case 1:
            {
                int n;

                cout << "Enter number of people (N): ";
                cin >> n;

                circle.createCircle(n);

                break;
            }

            case 2:
            {
                circle.displayCircle();

                break;
            }

            case 3:
            {
                int k;

                cout << "Enter step count (k): ";
                cin >> k;

                circle.josephus(k);

                break;
            }

            case 4:
            {
                circle.displaySurvivor();

                break;
            }

            case 0:
            {
                cout << "Exiting program...\n";

                break;
            }

            default:
            {
                cout << "Invalid choice. Please try again.\n";
            }
        }

    } while (choice != 0);

    return 0;
}