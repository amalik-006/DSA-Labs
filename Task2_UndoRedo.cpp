#include <iostream>
using namespace std;

// Operation Structure
struct Operation {
    char symbol;
    int operand;
};

// Stack Implementation
class OperationStack {

private:
    Operation arr[100];
    int top;

public:
    OperationStack() {
        top = -1;
    }

    void push(char symbol, int operand) {
        if (top == 99)
            return;

        top++;

        arr[top].symbol = symbol;
        arr[top].operand = operand;
    }

    void pop() {
        if (top >= 0)
            top--;
    }

    bool isEmpty() { return top == -1; }

    void display() {

        for (int i = 0; i <= top; i++) {
            cout << arr[i].symbol << arr[i].operand;

            if (i < top)
                cout << " -> ";
        }
    }
};

// Apply Operation
int applyOperation(int value, Operation op) {

    switch (op.symbol)
    {
        case '+':
            return value + op.operand;

        case '-':
            return value - op.operand;

        case '*':
            return value * op.operand;

        case '/':
            if (op.operand != 0 && value % op.operand == 0)
                return value / op.operand;
            return -1;
    }

    return -1;
}

// Backtracking Function
void findSequences( int current, int target, 
    int maxOperations, int depth, int overflowBound,
    Operation operations[], int operationCount,
    OperationStack& history, int& totalSequences)
{
    // Target reached
    if (current == target) {

        cout << "\nSequence " << ++totalSequences << ": ";

        if (history.isEmpty())
            cout << "No operations needed";
        else
            history.display();

        return;
    }

    // Operation budget exhausted
    if (depth == maxOperations)
        return;

    // Try every allowed operation
    for (int i = 0; i < operationCount; i++) {

        int nextValue = applyOperation(current, operations[i]);

        // Pruning: Invalid intermediate state
        if (nextValue < 0 || nextValue > overflowBound)
            continue;

        // Push chosen operation
        history.push( operations[i].symbol, operations[i].operand);

        // Recursive call
        findSequences( nextValue, target,
            maxOperations, depth + 1, overflowBound, 
            operations, operationCount, history,totalSequences);

        // Undo choice
        history.pop();
    }
}

int main()
{
    int initial, target;
    int maxOperations, overflowBound;
    int operationCount;

    cout << "Enter initial state: ";
    cin >> initial;

    cout << "Enter target state: ";
    cin >> target;

    cout << "Enter maximum operation budget: ";
    cin >> maxOperations;

    cout << "Enter overflow bound: ";
    cin >> overflowBound;

    cout << "Enter number of allowed operations: ";
    cin >> operationCount;

    Operation operations[100];

    cout << "\nEnter operations (symbol operand):\n";

    for (int i = 0; i < operationCount; i++) {

        cin >> operations[i].symbol
            >> operations[i].operand;
    }

    if (initial < 0 || initial > overflowBound) {

        cout << "\nInvalid initial state.\n";
        return 0;
    }

    OperationStack history;
    int totalSequences = 0;

    cout << "\nValid operation sequences:\n";

    findSequences( initial, target,  maxOperations, 0,
        overflowBound, operations, operationCount, history,
        totalSequences);

    if (totalSequences == 0)
        cout << "\nNo valid sequence found.\n";

    else
        cout << "\n\nTotal valid sequences: "
             << totalSequences << endl;

    return 0;
}