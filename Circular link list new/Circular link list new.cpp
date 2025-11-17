#include <iostream>
using namespace std;
class Node {
private:
    int node_value;
    Node* next_node;
public:
    Node(int n = 0, Node* next = nullptr)
        : node_value(n), next_node(next) {
    }
    int retrieve() const { return node_value; }
    Node* next() const { return next_node; }

    void set_next(Node* next) { next_node = next; }
};
class CircularList {
private:
    Node* list_head;
public:
    CircularList() : list_head(nullptr) {}

    ~CircularList() {
        while (!empty())
            pop_front();
    }
    bool empty() const {
        return list_head == nullptr;
    }
    Node* head() const {
        return list_head;
    }
    int front() const {
        if (empty()) {
            cout << "empty" << endl;
            return -1;
        }
        return list_head->retrieve();
    }
    int end() const {
        if (empty()) {
            cout << "list is empty";
            return -1;
        }
        Node* ptr = list_head;
        while (ptr->next() != list_head)
            ptr = ptr->next();
        return ptr->retrieve();
    }
    void push_front(int n) {
        Node* p = new Node(n);
        if (empty()) {
            p->set_next(p);
            list_head = p;
            return;
        }

        Node* last = list_head;
        while (last->next() != list_head)
            last = last->next();
        p->set_next(list_head);
        last->set_next(p);
        list_head = p;
    }
    void push_end(int n) {
        Node* p = new Node(n);
        if (empty()) {
            p->set_next(p);
            list_head = p;
            return;
        }

        Node* last = list_head;
        while (last->next() != list_head)
            last = last->next();

        last->set_next(p);
        p->set_next(list_head);
    }

    int pop_front() {
        if (empty()) {
            cout << "list is empty" << endl;
            return -1;
        }

        Node* to_delete = list_head;
        int val = list_head->retrieve();

        if (list_head->next() == list_head) {
            delete to_delete;
            list_head = nullptr;
            return val;
        }

        Node* last = list_head;
        while (last->next() != list_head)
            last = last->next();

        list_head = list_head->next();
        last->set_next(list_head);
        delete to_delete;
        return val;
    }

    int pop_end() {
        if (empty()) {
            cout << "list is empty" << endl;
            return -1;
        }

        Node* curr = list_head;
        Node* prev = nullptr;

        if (curr->next() == list_head) {
            int val = curr->retrieve();
            delete curr;
            list_head = nullptr;
            return val;
        }

        while (curr->next() != list_head) {
            prev = curr;
            curr = curr->next();
        }

        int val = curr->retrieve();
        prev->set_next(list_head);
        delete curr;
        return val;
    }

    int size() const {
        if (empty()) return 0;

        int count = 0;
        Node* temp = list_head;
        do {
            count++;
            temp = temp->next();
        } while (temp != list_head);
        return count;
    }

    int count(int n) const {
        if (empty()) return 0;

        int count_n = 0;
        Node* temp = list_head;
        do {
            if (temp->retrieve() == n)
                count_n++;
            temp = temp->next();
        } while (temp != list_head);
        return count_n;
    }

    int erase(int n) {
        if (empty())
            return 0;

        int removed = 0;
        bool headDeleted = true;
        while (headDeleted && list_head != nullptr) {
            headDeleted = false;
            if (list_head->retrieve() == n) {

                if (list_head->next() == list_head) {
                    delete list_head;
                    list_head = nullptr;
                    removed++;
                    return removed;
                }

                Node* tail = list_head;
                while (tail->next() != list_head)
                    tail = tail->next();

                Node* to_delete = list_head;
                list_head = list_head->next();
                tail->set_next(list_head);
                delete to_delete;
                removed++;
                headDeleted = true;
            }
        }


        if (list_head == nullptr)
            return removed;
        Node* curr = list_head->next();
        Node* prev = list_head;
        while (curr != list_head) {
            if (curr->retrieve() == n) {
                prev->set_next(curr->next());
                delete curr;
                curr = prev->next();
                removed++;
            }
            else {
                prev = curr;
                curr = curr->next();
            }
        }
        return removed;
    }
    void display() const {
        if (empty()) {
            cout << "list is empty" << endl;
            return;
        }

        Node* temp = list_head;
        cout << "list: ";
        do {
            cout << temp->retrieve() << " ";
            temp = temp->next();
        } while (temp != list_head);
        cout << endl;
    }
};
int main() {
    CircularList cl;
    cl.push_front(20);
    cl.push_front(20);
    cl.push_end(20);
    cl.push_end(50);
    cl.display();
    cl.erase(20);
    cl.display();
}