// ADINA MALIK -- 540739
// LAB 03
// strings, Memory Management, & Linked Lists

#include <iostream>
#include <string>

using namespace std;

// 
class StringPool
{
    public:
    string** stringPool; // Array of string pointers

    int currentSize;
    int maxSize;

    // Constructor
    StringPool()
    {
        maxSize = 5;
        currentSize = 0;
        stringPool =new string*[maxSize]; 
    }

    // Add string to the pool
    void addString(string str)
    {
        if (currentSize < maxSize)
        {
            stringPool[currentSize] = new string(str);
            cout << "Added: " << *stringPool[currentSize] << endl;
            currentSize++;
        }
        else 
        {
            cout << "Pool is full." << endl;
        }
    }

    // Remove from array without freeing memory
    void removeString(int index)
    {
        if (index >= 0 && index < currentSize)
        {
            cout << "Removing string at index " << index << " without deleting." << endl;

            // Shift values down losing the pointer
            for (int i = index; i < currentSize - 1; i++)
            {
                stringPool[i] = stringPool[i + 1];
            }
            currentSize--;
        }
    }
    // Destructor
    ~StringPool()
    {
        for (int i = 0; i , currentSize; i++)
        {
            delete stringPool[i];
        }
        delete[] stringPool;
    }
};

// main Function
int main()
{
    StringPool pool;
    cout << "--- Building the pool ---\n";

    // a. Add multiple strings
    pool.addString("Anayah");
    pool.addString("Sana");
    pool.addString("Ayeza");

    // b. Remove strings without Deleting 
    cout << "\n--- Creating Leak ---\n";
    string* danglingPtr = pool.stringPool[1]; // save the pointer to  fix the lleak later
    pool.removeString(1); // removes  'Sana'  from size but still exists in memory

    // c. Detect &  fix the memory leak
    cout << "\n--- Fixing the leak ---\n";
    cout << "Found the leaked memory: '" << danglingPtr << "'\n";
    delete danglingPtr;
    danglingPtr = nullptr;

    // Display Pool status
    cout << "\n--- Final Pool Status ---\n";
    cout << "Current Size: " <<  pool.currentSize << "/" << pool.maxSize << endl;
    for (int i = 0; i < pool.currentSize; i++)
    {
        cout << "- " << *pool.stringPool[i] << endl;
    }
    return 0;
}