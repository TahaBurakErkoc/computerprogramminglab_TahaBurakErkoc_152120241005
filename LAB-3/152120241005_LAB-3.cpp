#include <iostream>
#include <string>

using namespace std;

struct Page {
    string url;
    string title;
    int accessTime[3];
    Page *next;
    Page *prev;
};

Page* head = nullptr;
Page* current = nullptr;

void visit(string u, string t, int h, int m, int s) {
    Page* newNode = new Page;
    newNode->url = u;
    newNode->title = t;
    newNode->accessTime[0] = h;
    newNode->accessTime[1] = m;
    newNode->accessTime[2] = s;
    newNode->next = nullptr;
    newNode->prev = nullptr;

    if (head == nullptr) {
        head = newNode;
        current = newNode;
    } else {
        current->next = newNode;
        newNode->prev = current;
        current = newNode;
    }
}

void displayHistory() {
    Page* temp = head;
    while (temp != nullptr) {
        if (temp == current) {
            cout << "-> ";
        } else {
            cout << "   ";
        }

        cout << temp->title << " [" << temp->url << "] Time: ";

        for (int i = 0; i < 3; i++) {
            cout << temp->accessTime[i] << " ";
        }
        cout << endl;
        temp = temp->next;
    }
}

void deleteEntry() {
    if (current == nullptr) return;

    Page* toDelete = current;

    if (toDelete->prev != nullptr) {
        toDelete->prev->next = toDelete->next;
    } else {
        head = toDelete->next;
    }

    if (toDelete->next != nullptr) {
        toDelete->next->prev = toDelete->prev;
    }

    if (toDelete->prev != nullptr) {
        current = toDelete->prev;
    } else {
        current = toDelete->next;
    }

    delete toDelete;
}

int main() {
    string action;

    visit("google.com", "Google", 10, 0, 0);
    visit("github.com", "GitHub", 10, 5, 0);

    while (true) {
        displayHistory();
        cout << "Command: ";
        cin >> action;

        if (action == "back") {
            if (current->prev != nullptr) {
                current = current->prev;
            }
        }
        else if (action == "forward") {
            if (current->next != nullptr) {
                current = current->next;
            }
        }
        else if (action == "visit") {
            string u, t;
            cin >> u >> t;
            visit(u, t, 12, 0, 0);
        }
        else if (action == "delete") {
            deleteEntry();
        }
        else if (action == "EXIT") {
            Page* temp = head;
            while (temp != nullptr) {
                Page* nextNode = temp->next;
                delete temp;
                temp = nextNode;
            }
            break;
        }
    }
    return 0;
}
