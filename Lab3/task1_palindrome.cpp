// ADINA MALIK -- 540739
// LAB 03
// strings, Memory Management, & Linked Lists


#include <iostream>
#include <string>

using namespace std;

// Boolean Function

bool isPalindrome(const string& str)
{
    int left = 0;
    int right = str.length() - 1;

    // 2 pointers slliding towards the middle 
    while (left < right)
    {
        if (str[left] != str[right]) 
        {
           return false;
        }
        left++;
        right--;
    }
    return true;
}

// Main Function

int main()
{
    string input;
    cout << "Enter a string: ";
    getline(cin, input);

    if (isPalindrome(input))
    {
        cout << "This is a palindrome." << endl;
    }
    else 
    {
        cout << "Not  a palindrome!" << endl;
    }
    return 0;
}
