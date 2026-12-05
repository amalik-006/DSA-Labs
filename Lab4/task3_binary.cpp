#include <iostream>
#include <string>

using namespace std;

// Node for storing one binary bit
struct BitNode
{
    int bit;

    BitNode* prev;
    BitNode* next;
};


// Doubly Linked List for storing a binary number
class BinaryNumber
{
private:
    BitNode* head;
    BitNode* tail;

public:

    // Constructor
    BinaryNumber()
    {
        head = nullptr;
        tail = nullptr;
    }

    // Constructor from a binary string
    BinaryNumber(string binary)
    {
        head = nullptr;
        tail = nullptr;

        storeBinary(binary);
    }

    // Destructor
    ~BinaryNumber()
    {
        clear();
    }


    // ==========================================
    // Store Binary Number
    // ==========================================

    void storeBinary(string binary)
    {
        clear();

        // Check that input contains only 0 and 1
        for (char c : binary)
        {
            if (c != '0' && c != '1')
            {
                cout << "Invalid binary number.\n";
                return;
            }
        }

        // Store every bit as a node
        for (char c : binary)
        {
            addBit(c - '0');
        }

        // Remove leading zeros if necessary
        removeLeadingZeros();
    }


    // Add a bit at the end
    void addBit(int bit)
    {
        BitNode* newNode = new BitNode;

        newNode->bit = bit;
        newNode->prev = nullptr;
        newNode->next = nullptr;

        if (head == nullptr)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
    }


    // Add a bit at the beginning
    void addBitFront(int bit)
    {
        BitNode* newNode = new BitNode;

        newNode->bit = bit;
        newNode->prev = nullptr;
        newNode->next = head;

        if (head != nullptr)
        {
            head->prev = newNode;
        }
        else
        {
            tail = newNode;
        }

        head = newNode;
    }


    // ==========================================
    // Display Binary Number
    // ==========================================

    void display()
    {
        if (head == nullptr)
        {
            cout << "0";
            return;
        }

        BitNode* current = head;

        while (current != nullptr)
        {
            cout << current->bit;
            current = current->next;
        }
    }


    // ==========================================
    // Display in 8-bit groups
    // ==========================================

    void displayGrouped()
    {
        if (head == nullptr)
        {
            cout << "00000000";
            return;
        }

        int length = getLength();

        // Number of leading zeros needed
        int padding = (8 - (length % 8)) % 8;

        // Add padding zeros for display only
        for (int i = 0; i < padding; i++)
        {
            cout << "0";
        }

        BitNode* current = head;
        int count = 0;

        while (current != nullptr)
        {
            cout << current->bit;

            count++;

            if (count % 8 == 0 && current->next != nullptr)
            {
                cout << " ";
            }

            current = current->next;
        }
    }


    // ==========================================
    // 1's Complement
    // ==========================================

    void onesComplement()
    {
        BitNode* current = head;

        while (current != nullptr)
        {
            if (current->bit == 0)
            {
                current->bit = 1;
            }
            else
            {
                current->bit = 0;
            }

            current = current->next;
        }
    }


    // ==========================================
    // 2's Complement
    // ==========================================

    void twosComplement()
    {
        // First calculate 1's complement
        onesComplement();

        // Add 1 from the least significant bit
        int carry = 1;

        BitNode* current = tail;

        while (current != nullptr && carry == 1)
        {
            if (current->bit == 0)
            {
                current->bit = 1;
                carry = 0;
            }
            else
            {
                current->bit = 0;
            }

            current = current->prev;
        }

        // If carry still exists, add a new bit
        if (carry == 1)
        {
            addBitFront(1);
        }
    }


    // ==========================================
    // Binary Addition
    // ==========================================

    BinaryNumber add(const BinaryNumber& other) const
    {
        BinaryNumber result;

        BitNode* first = tail;
        BitNode* second = other.tail;

        int carry = 0;

        while (first != nullptr || second != nullptr || carry != 0)
        {
            int bit1 = 0;
            int bit2 = 0;

            if (first != nullptr)
            {
                bit1 = first->bit;
            }

            if (second != nullptr)
            {
                bit2 = second->bit;
            }

            int sum = bit1 + bit2 + carry;

            int resultBit = sum % 2;

            carry = sum / 2;

            result.addBitFront(resultBit);

            if (first != nullptr)
            {
                first = first->prev;
            }

            if (second != nullptr)
            {
                second = second->prev;
            }
        }

        return result;
    }


    // ==========================================
    // Binary Multiplication
    // Repeated addition + shifting
    // ==========================================

    BinaryNumber multiply(const BinaryNumber& other) const
    {
        BinaryNumber result("0");

        BitNode* current = other.tail;

        int shift = 0;

        while (current != nullptr)
        {
            if (current->bit == 1)
            {
                BinaryNumber shifted = *this;

                shifted.leftShift(shift);

                result = result.add(shifted);
            }

            shift++;

            current = current->prev;
        }

        return result;
    }


    // ==========================================
    // Left Shift
    // ==========================================

    void leftShift(int positions)
    {
        for (int i = 0; i < positions; i++)
        {
            addBit(0);
        }
    }


    // ==========================================
    // Convert Binary to Decimal
    // ==========================================

    unsigned long long toDecimal() const
    {
        unsigned long long decimal = 0;

        BitNode* current = head;

        while (current != nullptr)
        {
            decimal = decimal * 2 + current->bit;

            current = current->next;
        }

        return decimal;
    }


    // ==========================================
    // Get Number of Bits
    // ==========================================

    int getLength() const
    {
        int count = 0;

        BitNode* current = head;

        while (current != nullptr)
        {
            count++;

            current = current->next;
        }

        return count;
    }


    // ==========================================
    // Remove Leading Zeros
    // ==========================================

    void removeLeadingZeros()
    {
        while (head != nullptr &&
               head->bit == 0 &&
               head != tail)
        {
            BitNode* temp = head;

            head = head->next;

            head->prev = nullptr;

            delete temp;
        }

        if (head == nullptr)
        {
            addBit(0);
        }
    }


private:

    // ==========================================
    // Clear Entire List
    // ==========================================

    void clear()
    {
        BitNode* current = head;

        while (current != nullptr)
        {
            BitNode* nextNode = current->next;

            delete current;

            current = nextNode;
        }

        head = nullptr;
        tail = nullptr;
    }
};


// ==============================================
// Main Function
// ==============================================

int main()
{
    int choice;

    do
    {
        cout << "\n";
        cout << "============================================\n";
        cout << "       BINARY ARITHMETIC USING DLL\n";
        cout << "============================================\n";

        cout << "1. Store Binary Number\n";
        cout << "2. 1's Complement\n";
        cout << "3. 2's Complement\n";
        cout << "4. Binary Addition\n";
        cout << "5. Binary Multiplication\n";
        cout << "6. Binary to Decimal\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;


        // ======================================
        // Store Binary Number
        // ======================================

        if (choice == 1)
        {
            string binary;

            cout << "\nEnter binary number: ";
            cin >> binary;

            BinaryNumber number(binary);

            cout << "Binary number: ";
            number.display();

            cout << "\n8-bit grouped format: ";
            number.displayGrouped();

            cout << "\n";
        }


        // ======================================
        // 1's Complement
        // ======================================

        else if (choice == 2)
        {
            string binary;

            cout << "\nEnter binary number: ";
            cin >> binary;

            BinaryNumber number(binary);

            cout << "Original: ";
            number.display();

            number.onesComplement();

            cout << "\n1's Complement: ";
            number.display();

            cout << "\n";
        }


        // ======================================
        // 2's Complement
        // ======================================

        else if (choice == 3)
        {
            string binary;

            cout << "\nEnter binary number: ";
            cin >> binary;

            BinaryNumber number(binary);

            cout << "Original: ";
            number.display();

            number.twosComplement();

            cout << "\n2's Complement: ";
            number.display();

            cout << "\n";
        }


        // ======================================
        // Binary Addition
        // ======================================

        else if (choice == 4)
        {
            string binary1;
            string binary2;

            cout << "\nEnter first binary number: ";
            cin >> binary1;

            cout << "Enter second binary number: ";
            cin >> binary2;

            BinaryNumber first(binary1);
            BinaryNumber second(binary2);

            BinaryNumber result = first.add(second);

            cout << "\nFirst number: ";
            first.display();

            cout << "\nSecond number: ";
            second.display();

            cout << "\nResult: ";
            result.display();

            cout << "\n";
        }


        // ======================================
        // Binary Multiplication
        // ======================================

        else if (choice == 5)
        {
            string binary1;
            string binary2;

            cout << "\nEnter first binary number: ";
            cin >> binary1;

            cout << "Enter second binary number: ";
            cin >> binary2;

            BinaryNumber first(binary1);
            BinaryNumber second(binary2);

            BinaryNumber result = first.multiply(second);

            cout << "\nFirst number: ";
            first.display();

            cout << "\nSecond number: ";
            second.display();

            cout << "\nProduct: ";
            result.display();

            cout << "\n";
        }


        // ======================================
        // Binary to Decimal
        // ======================================

        else if (choice == 6)
        {
            string binary;

            cout << "\nEnter binary number: ";
            cin >> binary;

            BinaryNumber number(binary);

            cout << "Binary: ";
            number.display();

            cout << "\nDecimal: ";
            cout << number.toDecimal();

            cout << "\n";
        }


        // ======================================
        // Exit
        // ======================================

        else if (choice == 0)
        {
            cout << "\nExiting program...\n";
        }


        else
        {
            cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 0);


    return 0;
}