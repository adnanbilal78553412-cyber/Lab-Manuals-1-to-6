#include <iostream>
#include <string>

using namespace std;

class SinglyLinkedList {
public:
    struct Node {
        int data;
        Node* next;
        Node(int value) : data(value), next(NULL) {}
    };

private:
    Node* head;
    Node* tail;

public:
    SinglyLinkedList() : head(NULL), tail(NULL) {}

    ~SinglyLinkedList() {
        clear();
    }

    void clear() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = NULL;
    }

    void insertHead(int value) {
        Node* node = new Node(value);
        node->next = head;
        head = node;
        if (tail == NULL) tail = node;
    }

    void insertTail(int value) {
        Node* node = new Node(value);
        if (tail == NULL) head = tail = node;
        else {
            tail->next = node;
            tail = node;
        }
    }

    void insertAt(int position, int value) {
        if (position <= 0 || head == NULL) {
            insertHead(value);
            return;
        }

        Node* current = head;
        for (int i = 0; i < position - 1 && current->next != NULL; ++i) {
            current = current->next;
        }

        Node* node = new Node(value);
        node->next = current->next;
        current->next = node;
        if (current == tail) tail = node;
    }

    bool removeValue(int value) {
        if (head == NULL) return false;

        if (head->data == value) {
            Node* temp = head;
            head = head->next;
            if (head == NULL) tail = NULL;
            delete temp;
            return true;
        }

        Node* current = head;
        while (current->next != NULL && current->next->data != value) {
            current = current->next;
        }

        if (current->next == NULL) return false;
        Node* temp = current->next;
        current->next = temp->next;
        if (temp == tail) tail = current;
        delete temp;
        return true;
    }

    bool search(int value) const {
        Node* current = head;
        while (current != NULL) {
            if (current->data == value) return true;
            current = current->next;
        }
        return false;
    }

    Node* reverseRecursiveHelper(Node* current, Node* previous) {
        if (current == NULL) return previous;
        Node* nextNode = current->next;
        current->next = previous;
        return reverseRecursiveHelper(nextNode, current);
    }

    void reverseIterative() {
        Node* previous = NULL;
        Node* current = head;
        tail = head;

        while (current != NULL) {
            Node* nextNode = current->next;
            current->next = previous;
            previous = current;
            current = nextNode;
        }
        head = previous;
    }

    void reverseRecursive() {
        tail = head;
        head = reverseRecursiveHelper(head, NULL);
    }

    bool hasCycle() const {
        Node* slow = head;
        Node* fast = head;

        while (fast != NULL && fast->next != NULL) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) return true;
        }
        return false;
    }

    void display() const {
        Node* current = head;
        while (current != NULL) {
            cout << current->data;
            if (current->next != NULL) cout << " -> ";
            current = current->next;
        }
        cout << '\n';
    }

    Node* getHead() const {
        return head;
    }

    void setHead(Node* newHead) {
        head = newHead;
        tail = NULL;
        Node* current = head;
        while (current != NULL) {
            tail = current;
            current = current->next;
        }
    }
};

class DoublyLinkedList {
private:
    struct Node {
        int data;
        Node* previous;
        Node* next;
        Node(int value) : data(value), previous(NULL), next(NULL) {}
    };

    Node* head;
    Node* tail;

public:
    DoublyLinkedList() : head(NULL), tail(NULL) {}

    ~DoublyLinkedList() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void insert(int value) {
        Node* node = new Node(value);
        if (tail == NULL) head = tail = node;
        else {
            tail->next = node;
            node->previous = tail;
            tail = node;
        }
    }

    void remove(int value) {
        Node* current = head;
        while (current != NULL && current->data != value) current = current->next;
        if (current == NULL) return;

        if (current->previous != NULL) current->previous->next = current->next;
        else head = current->next;

        if (current->next != NULL) current->next->previous = current->previous;
        else tail = current->previous;

        delete current;
    }

    void displayForward() const {
        Node* current = head;
        while (current != NULL) {
            cout << current->data;
            if (current->next != NULL) cout << " <-> ";
            current = current->next;
        }
        cout << '\n';
    }

    void displayBackward() const {
        Node* current = tail;
        while (current != NULL) {
            cout << current->data;
            if (current->previous != NULL) cout << " <-> ";
            current = current->previous;
        }
        cout << '\n';
    }
};

class CircularPlaylist {
private:
    struct Node {
        string song;
        Node* next;
        Node(const string& name) : song(name), next(NULL) {}
    };

    Node* last;

public:
    CircularPlaylist() : last(NULL) {}

    ~CircularPlaylist() {
        clear();
    }

    void addSong(const string& song) {
        Node* node = new Node(song);
        if (last == NULL) {
            last = node;
            node->next = node;
        } else {
            node->next = last->next;
            last->next = node;
            last = node;
        }
    }

    void play(int count) const {
        if (last == NULL) return;
        Node* current = last->next;
        for (int i = 0; i < count; ++i) {
            cout << current->song << '\n';
            current = current->next;
        }
    }

    void clear() {
        if (last == NULL) return;
        Node* first = last->next;
        last->next = NULL;
        while (first != NULL) {
            Node* temp = first;
            first = first->next;
            delete temp;
        }
        last = NULL;
    }
};

int main() {
    cout << "SINGLY LINKED LIST\n";
    SinglyLinkedList singly;
    singly.insertHead(20);
    singly.insertHead(10);
    singly.insertTail(40);
    singly.insertAt(2, 30);
    cout << "After insertion: ";
    singly.display();
    cout << "Search 30: " << (singly.search(30) ? "Found" : "Not found") << '\n';
    singly.removeValue(20);
    cout << "After deleting 20: ";
    singly.display();
    singly.reverseIterative();
    cout << "After iterative reverse: ";
    singly.display();
    singly.reverseRecursive();
    cout << "After recursive reverse: ";
    singly.display();
    cout << "Cycle detected: " << (singly.hasCycle() ? "Yes" : "No") << '\n';

    cout << "\nDOUBLY LINKED LIST\n";
    DoublyLinkedList doubly;
    doubly.insert(10);
    doubly.insert(20);
    doubly.insert(30);
    cout << "Forward: ";
    doubly.displayForward();
    cout << "Backward: ";
    doubly.displayBackward();
    doubly.remove(20);
    cout << "After deleting 20: ";
    doubly.displayForward();

    cout << "\nCIRCULAR MUSIC PLAYLIST\n";
    CircularPlaylist playlist;
    playlist.addSong("First Song");
    playlist.addSong("Second Song");
    playlist.addSong("Third Song");
    playlist.play(6);

    cout << "\nMERGING TWO SORTED LISTS\n";
    SinglyLinkedList firstList;
    SinglyLinkedList secondList;
    firstList.insertTail(1);
    firstList.insertTail(4);
    firstList.insertTail(7);
    secondList.insertTail(2);
    secondList.insertTail(3);
    secondList.insertTail(8);

    SinglyLinkedList merged;
    SinglyLinkedList::Node* a = firstList.getHead();
    SinglyLinkedList::Node* b = secondList.getHead();
    while (a != NULL && b != NULL) {
        if (a->data <= b->data) {
            merged.insertTail(a->data);
            a = a->next;
        } else {
            merged.insertTail(b->data);
            b = b->next;
        }
    }
    while (a != NULL) {
        merged.insertTail(a->data);
        a = a->next;
    }
    while (b != NULL) {
        merged.insertTail(b->data);
        b = b->next;
    }
    merged.display();

    return 0;
}
