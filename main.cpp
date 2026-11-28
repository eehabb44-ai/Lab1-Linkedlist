#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* prev;
    Node* next;

    Node(int val) {
        data = val;
        prev = NULL;
        next = NULL;
    }
};

class LinkedList {
private:
    Node* head;
    Node* tail;
    int index;

    Node* GetNodeByData(int targetData) {
        Node* current = head;
        while (current != NULL) {
            if (current->data == targetData) {
                return current;
            }
            current = current->next;
        }
        return NULL;
    }

public:
    LinkedList() {
        head = NULL;
        tail = NULL;
        index = -1;
    }

    ~LinkedList() {
        Node* current = head;
        while (current != NULL) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    void Add(int data) {
        Node* newNode = new Node(data);

        if (head == NULL) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        index++;
    }

    void Display() {
        Node* current = head;
        while (current != NULL) {
            cout << current->data << "  ";
            current = current->next;
        }
        cout << endl;
    }


    void InsertAfter(int data, int afterData) {
        Node* current = GetNodeByData(afterData);
        if (current == NULL) {
            cout << afterData << " not found!" << endl;
            return;
        }

        Node* newNode = new Node(data);
        newNode->prev = current;
        newNode->next = current->next;

        if (current == tail) {
            tail = newNode;
        } else {
            current->next->prev = newNode;
        }
        current->next = newNode;
        index++;
    }


    void InsertBefore(int data, int beforeData) {
        Node* current = GetNodeByData(beforeData);
        if (current == NULL) {
            cout << beforeData << " not found!" << endl;
            return;
        }

        Node* newNode = new Node(data);
        newNode->next = current;
        newNode->prev = current->prev;

        if (current == head) {
            head = newNode;
        } else {
            current->prev->next = newNode;
        }
        current->prev = newNode;
        index++;
    }


    int GetCount() {
        return index + 1;
    }


    int GetDataByIndex(int targetIndex) {
        if (targetIndex < 0 || targetIndex > index) {
            cout << "Index out of range!" << endl;
            return -1;
        }

        Node* current = head;
        for (int i = 0; i < targetIndex; i++) {
            current = current->next;
        }
        return current->data;
    }

    // 4.b- Overloading [] operator
    int operator[](int targetIndex) {
        return GetDataByIndex(targetIndex);
    }
};

int main() {
    LinkedList mylist;

    mylist.Add(10);
    mylist.Add(20);
    mylist.Add(30);
    mylist.Display();

    mylist.InsertAfter(25, 20);
    mylist.InsertBefore(5, 10);
    mylist.Display();

    cout << "Count = " << mylist.GetCount() << endl; // 5
    cout << "mylist[0] = " << mylist[0] << endl;     // 5
    cout << "mylist[2] = " << mylist[2] << endl;     // 20

    return 0;
}
