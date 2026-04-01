#include <iostream>

using namespace std;

struct MoneyBundle {
    string serialNumber;
    string currencyType;
    int billCounts[3];
    MoneyBundle* next;
};

struct Customer {
    string customerName;
    string transactionType;
};

MoneyBundle* top = nullptr;

Customer queue[5];
int front = -1, rear = -1;
int maxSize = 5;

void pushMoney(string sn, string type, int c100, int c50, int c20) {
    MoneyBundle* newNode = new MoneyBundle();
    newNode->serialNumber = sn;
    newNode->currencyType = type;
    newNode->billCounts[0] = c100;
    newNode->billCounts[1] = c50;
    newNode->billCounts[2] = c20;
    newNode->next = top;
    top = newNode;
}

void popMoney() {
    if (top == nullptr) return;
    MoneyBundle* temp = top;
    top = top->next;
    delete temp;
}

void enqueueCustomer(string name, string type) {
    if ((rear + 1) % maxSize == front) {
        cout << "Queue is Full!" << endl;
        return;
    }
    if (front == -1) front = 0;
    rear = (rear + 1) % maxSize;
    queue[rear].customerName = name;
    queue[rear].transactionType = type;
}

void dequeueCustomer() {
    if (front == -1) return;
    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % maxSize;
    }
}
void processTransaction() {
    if (front == -1 || top == nullptr) {
        cout << "Error: Missing customer or money bundle!" << endl;
        return;
    }
    cout << "Processing: " << queue[front].customerName
         << " received bundle " << top->serialNumber << endl;
    dequeueCustomer();
    popMoney();
}

void display() {
    cout << "\n--- MONEY SAFE (STACK) ---" << endl;
    MoneyBundle* temp = top;
    if (temp == nullptr) cout << "Safe is empty." << endl;
    while (temp != nullptr) {
        cout << "Serial: " << temp->serialNumber << " [" << temp->currencyType << "]" << endl;
        temp = temp->next;
    }

    cout << "\n--- CUSTOMER LINE (QUEUE) ---" << endl;
    if (front == -1) {
        cout << "Queue is empty." << endl;
    } else {
        int i = front;
        while (true) {
            cout << queue[i].customerName << " (" << queue[i].transactionType << ")";
            if (i == rear) break;
            cout << " <- ";
            i = (i + 1) % maxSize;
        }
        cout << endl;
    }
    cout << "---------------------------\n" << endl;
}

int main() {
    pushMoney("SN001", "USD", 10, 5, 2);
    pushMoney("SN002", "TL", 20, 10, 5);

    enqueueCustomer("customer x", "Withdraw");
    enqueueCustomer("customer y", "Deposit");

    display();
    processTransaction();
    display();

    return 0;
}
