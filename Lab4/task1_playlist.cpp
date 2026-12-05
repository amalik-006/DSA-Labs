#include <iostream>
#include <string>

using namespace std;

// Node of the doubly linked list
struct Song
{
    int id;
    string name;
    string duration;

    Song* prev;
    Song* next;
};

// Playlist class
class Playlist
{
private:
    Song* head;
    Song* tail;
    Song* current;

public:
    // Constructor
    Playlist()
    {
        head = nullptr;
        tail = nullptr;
        current = nullptr;
    }

    // Destructor
    ~Playlist()
    {
        Song* temp = head;

        while (temp != nullptr)
        {
            Song* nextSong = temp->next;
            delete temp;
            temp = nextSong;
        }

        head = nullptr;
        tail = nullptr;
        current = nullptr;
    }

    // 1. Add Song
    void addSong(int id, string name, string duration)
    {
        Song* newSong = new Song;

        newSong->id = id;
        newSong->name = name;
        newSong->duration = duration;

        newSong->prev = nullptr;
        newSong->next = nullptr;

        // If playlist is empty
        if (head == nullptr)
        {
            head = newSong;
            tail = newSong;
            current = newSong;
        }
        else
        {
            // Add at the end
            newSong->prev = tail;
            tail->next = newSong;
            tail = newSong;
        }

        cout << "Song added successfully.\n";
    }

    // 2. Delete Song
    void deleteSong(int id)
    {
        Song* temp = head;

        // Search for the song
        while (temp != nullptr && temp->id != id)
        {
            temp = temp->next;
        }

        // Song not found
        if (temp == nullptr)
        {
            cout << "Song with ID " << id << " not found.\n";
            return;
        }

        // If deleting the head
        if (temp == head)
        {
            head = temp->next;

            if (head != nullptr)
            {
                head->prev = nullptr;
            }
        }
        else
        {
            temp->prev->next = temp->next;
        }

        // If deleting the tail
        if (temp == tail)
        {
            tail = temp->prev;

            if (tail != nullptr)
            {
                tail->next = nullptr;
            }
        }
        else
        {
            temp->next->prev = temp->prev;
        }

        // Update current if the currently playing song is deleted
        if (current == temp)
        {
            if (temp->next != nullptr)
            {
                current = temp->next;
            }
            else
            {
                current = temp->prev;
            }
        }

        delete temp;

        // Playlist became empty
        if (head == nullptr)
        {
            tail = nullptr;
            current = nullptr;
        }

        cout << "Song deleted successfully.\n";
    }

    // 3. Display Playlist Forward
    void displayForward()
    {
        if (head == nullptr)
        {
            cout << "Playlist is empty.\n";
            return;
        }

        Song* temp = head;

        cout << "\n--- Playlist Forward ---\n";

        while (temp != nullptr)
        {
            displaySong(temp);

            temp = temp->next;
        }
    }

    // 4. Display Playlist Backward
    void displayBackward()
    {
        if (tail == nullptr)
        {
            cout << "Playlist is empty.\n";
            return;
        }

        Song* temp = tail;

        cout << "\n--- Playlist Backward ---\n";

        while (temp != nullptr)
        {
            displaySong(temp);

            temp = temp->prev;
        }
    }

    // 5. Search Song
    void searchSong(int id)
    {
        Song* temp = head;

        while (temp != nullptr)
        {
            if (temp->id == id)
            {
                cout << "\nSong found:\n";
                displaySong(temp);
                return;
            }

            temp = temp->next;
        }

        cout << "Song with ID " << id << " not found.\n";
    }

    // 6. Play Next Song
    void playNext()
    {
        if (current == nullptr)
        {
            cout << "Playlist is empty.\n";
            return;
        }

        if (current->next == nullptr)
        {
            cout << "Already at the last song.\n";
            displaySong(current);
            return;
        }

        current = current->next;

        cout << "\nPlaying next song:\n";
        displaySong(current);
    }

    // 6. Play Previous Song
    void playPrevious()
    {
        if (current == nullptr)
        {
            cout << "Playlist is empty.\n";
            return;
        }

        if (current->prev == nullptr)
        {
            cout << "Already at the first song.\n";
            displaySong(current);
            return;
        }

        current = current->prev;

        cout << "\nPlaying previous song:\n";
        displaySong(current);
    }

    // 7. Reverse Playlist
    void reversePlaylist()
    {
        if (head == nullptr || head->next == nullptr)
        {
            cout << "Playlist is too small to reverse.\n";
            return;
        }

        Song* currentNode = head;

        // Swap next and previous pointers
        while (currentNode != nullptr)
        {
            Song* temp = currentNode->prev;

            currentNode->prev = currentNode->next;
            currentNode->next = temp;

            currentNode = currentNode->prev;
        }

        // Swap head and tail
        Song* temp = head;
        head = tail;
        tail = temp;

        cout << "Playlist reversed successfully.\n";
    }

    // Display the currently playing song
    void displayCurrentSong()
    {
        if (current == nullptr)
        {
            cout << "Playlist is empty.\n";
            return;
        }

        cout << "\n--- Currently Playing ---\n";
        displaySong(current);
    }

private:

    // Helper function to display one song
    void displaySong(Song* song)
    {
        cout << "ID: " << song->id << endl;
        cout << "Name: " << song->name << endl;
        cout << "Duration: " << song->duration << endl;
        cout << "-------------------------\n";
    }
};


// Main function
int main()
{
    Playlist playlist;

    int choice;

    do
    {
        cout << "\n=================================\n";
        cout << "       PLAYLIST MANAGEMENT\n";
        cout << "=================================\n";
        cout << "1. Add Song\n";
        cout << "2. Delete Song\n";
        cout << "3. Display Playlist Forward\n";
        cout << "4. Display Playlist Backward\n";
        cout << "5. Search Song\n";
        cout << "6. Play Next Song\n";
        cout << "7. Play Previous Song\n";
        cout << "8. Reverse Playlist\n";
        cout << "9. Display Current Song\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
            {
                int id;
                string name;
                string duration;

                cout << "Enter Song ID: ";
                cin >> id;

                cin.ignore();

                cout << "Enter Song Name: ";
                getline(cin, name);

                cout << "Enter Duration (MM:SS): ";
                cin >> duration;

                playlist.addSong(id, name, duration);

                break;
            }

            case 2:
            {
                int id;

                cout << "Enter Song ID to delete: ";
                cin >> id;

                playlist.deleteSong(id);

                break;
            }

            case 3:
            {
                playlist.displayForward();

                break;
            }

            case 4:
            {
                playlist.displayBackward();

                break;
            }

            case 5:
            {
                int id;

                cout << "Enter Song ID to search: ";
                cin >> id;

                playlist.searchSong(id);

                break;
            }

            case 6:
            {
                playlist.playNext();

                break;
            }

            case 7:
            {
                playlist.playPrevious();

                break;
            }

            case 8:
            {
                playlist.reversePlaylist();

                break;
            }

            case 9:
            {
                playlist.displayCurrentSong();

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