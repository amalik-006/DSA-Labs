#include <iostream>
using namespace std;

// Singly Linked List Node
struct Container
{
    int id;
    double weight;
    Container* next;

    Container(int i, double w)
    {
        id = i;
        weight = w;
        next = nullptr;
    }
};

// Singly Linked List
class ContainerList
{
private:
    Container* head;
    Container* tail;

public:
    ContainerList()
    {
        head = nullptr;
        tail = nullptr;
    }

    void insert(int id, double weight)
    {
        Container* newNode = new Container(id, weight);

        if (head == nullptr)
            head = tail = newNode;
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
    }

    Container* getHead()
    {
        return head;
    }

    ~ContainerList()
    {
        Container* current = head;

        while (current != nullptr)
        {
            Container* temp = current;
            current = current->next;
            delete temp;
        }
    }
};

// Queue Node
struct Truck
{
    double capacity;
    Truck* next;

    Truck(double c)
    {
        capacity = c;
        next = nullptr;
    }
};

// Queue Implementation
class TruckQueue
{
private:
    Truck* front;
    Truck* rear;

public:
    TruckQueue()
    {
        front = rear = nullptr;
    }

    void enqueue(double capacity)
    {
        Truck* newNode = new Truck(capacity);

        if (rear == nullptr)
            front = rear = newNode;
        else
        {
            rear->next = newNode;
            rear = newNode;
        }
    }

    double dequeue()
    {
        if (front == nullptr)
            return 0;

        Truck* temp = front;
        double capacity = temp->capacity;

        front = front->next;

        if (front == nullptr)
            rear = nullptr;

        delete temp;
        return capacity;
    }

    bool isEmpty()
    {
        return front == nullptr;
    }

    TruckQueue copy()
    {
        TruckQueue q;
        Truck* current = front;

        while (current != nullptr)
        {
            q.enqueue(current->capacity);
            current = current->next;
        }

        return q;
    }

    double totalCapacity()
    {
        double total = 0;
        Truck* current = front;

        while (current != nullptr)
        {
            total += current->capacity;
            current = current->next;
        }

        return total;
    }

    ~TruckQueue()
    {
        while (front != nullptr)
            dequeue();
    }
};

// Assignment Storage
struct Assignment
{
    int* ids;
    int count;
};

// Backtracking Function
bool assignContainers(
    Container* current,
    TruckQueue trucks,
    Assignment assignments[],
    int truckIndex,
    double remainingWeight)
{
    // All containers assigned
    if (current == nullptr)
        return true;

    // No trucks left
    if (trucks.isEmpty())
        return false;

    // Pruning: Insufficient total remaining capacity
    if (remainingWeight > trucks.totalCapacity())
        return false;

    // Get next truck
    double capacity = trucks.dequeue();

    double usedWeight = 0;
    int count = 0;

    int* currentLoad = new int[100];

    Container* temp = current;

    // Try consecutive containers
    while (temp != nullptr)
    {
        // Pruning: Current container cannot fit
        if (usedWeight + temp->weight > capacity)
            break;

        usedWeight += temp->weight;
        currentLoad[count++] = temp->id;

        assignments[truckIndex].ids = new int[count];
        assignments[truckIndex].count = count;

        for (int i = 0; i < count; i++)
            assignments[truckIndex].ids[i] = currentLoad[i];

        // Backtracking
        if (assignContainers(
            temp->next,
            trucks.copy(),
            assignments,
            truckIndex + 1,
            remainingWeight - usedWeight))
        {
            delete[] currentLoad;
            return true;
        }

        delete[] assignments[truckIndex].ids;
        assignments[truckIndex].ids = nullptr;

        temp = temp->next;
    }

    delete[] currentLoad;
    return false;
}

int main()
{
    ContainerList containers;
    TruckQueue trucks;

    int n, t;

    cout << "Enter number of containers: ";
    cin >> n;

    double totalWeight = 0;

    cout << "Enter container ID and weight:\n";

    for (int i = 0; i < n; i++)
    {
        int id;
        double weight;

        cin >> id >> weight;

        containers.insert(id, weight);
        totalWeight += weight;
    }

    cout << "Enter number of trucks: ";
    cin >> t;

    cout << "Enter truck capacities:\n";

    for (int i = 0; i < t; i++)
    {
        double capacity;
        cin >> capacity;

        trucks.enqueue(capacity);
    }

    Assignment* assignments = new Assignment[t];

    for (int i = 0; i < t; i++)
    {
        assignments[i].ids = nullptr;
        assignments[i].count = 0;
    }

    if (assignContainers(
        containers.getHead(),
        trucks.copy(),
        assignments,
        0,
        totalWeight))
    {
        cout << "\nAll containers successfully loaded!\n";

        for (int i = 0; i < t; i++)
        {
            cout << "Truck " << i + 1 << ": ";

            for (int j = 0; j < assignments[i].count; j++)
                cout << assignments[i].ids[j] << " ";

            cout << endl;
        }
    }
    else
    {
        cout << "\nInsufficient truck capacity.\n";
    }

    for (int i = 0; i < t; i++)
        delete[] assignments[i].ids;

    delete[] assignments;

    return 0;
}
