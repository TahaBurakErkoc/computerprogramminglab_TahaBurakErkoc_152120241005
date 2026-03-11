#include <iostream>
#include <string>

using namespace std;

struct Node {
    string songTitle;
    Node* next;
};

Node* head = NULL;

void addSong() {
    string name;
    cout << "Song Name: ";
    cin.ignore();
    getline(cin, name);

    Node* temp = new Node;
    temp->songTitle = name;
    temp->next = head;
    head = temp;
}

void searchSong() {
    string name;
    cout << "Search Song: ";
    cin.ignore();
    getline(cin, name);

    Node* temp = head;
    while (temp != NULL) {
        if (temp->songTitle == name) {
            cout << "Found!" << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Not Found!" << endl;
}

void listSongs() {
    Node* temp = head;
    int number = 1;

    while (temp != NULL) {
        cout << number << ". " << temp->songTitle << endl;
        temp = temp->next;
        number = number + 1;
    }
}

int main() {
    int choice = 0;

    while (choice != 4) {
        cout << "1. Add Song" << endl;
        cout << "2. Search Song" << endl;
        cout << "3. List All" << endl;
        cout << "4. Exit" << endl;
        cout << "Your Choice: ";
        cin >> choice;

        if (choice == 1) {
            addSong();
        }
        if (choice == 2) {
            searchSong();
        }
        if (choice == 3) {
            listSongs();
        }
    }

    return 0;
}
