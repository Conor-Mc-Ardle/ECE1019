#include <iostream>
using namespace std;

template <typename T>
class LinkedList {
    private:
        struct Node {
            T item;
            Node* next;
            Node(const T& itm) : item(itm), next(nullptr) {}
        };
        Node* head;
        Node* tail;

    public:
        LinkedList() : head(nullptr), tail(nullptr) {}

        ~LinkedList() {
            while (head != nullptr) {
                Node* tmp = head->next;
                delete head;
                head = tmp;
            }
        }

        void insertTail(const T& value) {
            Node* newNode = new Node(value);
            if (head == nullptr) {head = newNode; tail = newNode;}
            else {tail->next = newNode; tail = newNode;}
        }

        bool removeHead(T& item) {
            if (head == nullptr) return false;
            item = head->item;
            Node* tmp = head;
            head = head->next;
            delete tmp;
            if (head == nullptr) tail = nullptr;
            return true;
        }

        bool contains(const T& value) const {
        for (Node* p = head; p != nullptr; p = p->next)
            if (p->item == value) return true;
        return false;
        }

        int count(const T& value) const {
        int n = 0;
        for (Node* p = head; p != nullptr; p = p->next)
            if (p->item == value) ++n;
        return n;
        }

        void insertSorted(const T& value) {
            Node* newNode = new Node(value);

            if (head == nullptr) {
                head = newNode;
                tail = newNode;
                return;
            }
            if (value < head->item) {
                newNode->next = head;
                head = newNode;
                return;
            }
            Node* prev = head;
            while (prev->next != nullptr && !(value < prev->next->item)) {
                prev = prev->next;
            }
            newNode->next = prev->next;
            prev->next = newNode;
            if (newNode->next == nullptr) {
                tail = newNode;
            }
        };
};

void show(LinkedList<int>& list) {
    int x;
    while (list.removeHead(x)) cout << x << " ";
    cout << endl;
}

int main() {
    LinkedList<int> empty;
    cout << "Empty list: contains(5) = " << empty.contains(5)
        << ", count(5) = " << empty.count(5) << endl;

    LinkedList<int> list;
    int values[] = {4, 7, 2, 7, 9, 7};
    for (int v : values) list.insertTail(v);
    cout << "contains(7) = " << list.contains(7) << endl;
    cout << "contains(5) = " << list.contains(5) << endl;
    cout << "count(7) = " << list.count(7) << endl;
    cout << "count(4) = " << list.count(4) << endl;
    cout << "count(5) = " << list.count(5) << endl;

    LinkedList<int> s1;
    s1.insertSorted(10);
    cout << "Insert 10 into empty list:  "; show(s1);

    LinkedList<int> s2;
    s2.insertTail(10); s2.insertTail(20); s2.insertTail(30);
    s2.insertSorted(5);
    s2.insertSorted(25);
    s2.insertSorted(40);
    cout << "Insert 5, 25, 40 into 10 20 30: "; show(s2);

    LinkedList<int> s3;
    s3.insertTail(10); s3.insertTail(20); s3.insertTail(30);
    s3.insertSorted(20);
    s3.insertSorted(10);
    s3.insertSorted(30);
    cout << "Insert 20, 10, 30 into 10 20 30: "; show(s3);    

}