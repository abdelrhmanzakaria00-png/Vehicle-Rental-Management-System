#include <iostream>
#include <string>
using namespace std;

template <typename T>
class Node {
public:
    T element;
    Node<T>* next;
    Node<T>* prev;

    Node(T element) {
        this->element = element;
        next = nullptr;
        prev = nullptr;
    }
};

template <typename T>
class Stack {
private:
    Node<T>* top;

public:
    Stack() { top = nullptr; }

    ~Stack() {
        while (!isEmpty()) pop();
    }

    bool isEmpty() const { return top == nullptr; }

    void push(T value) {
        Node<T>* newNode = new Node<T>(value);
        newNode->next = top;
        top = newNode;
    }

    void pop() {
        if (isEmpty()) return;
        Node<T>* delptr = top;
        top = top->next;
        delete delptr;
    }

    void display() const {
        for (Node<T>* c = top; c != nullptr; c = c->next)
            c->element.print();
    }
};

template <typename T>
class Queue {
private:
    Node<T>* front;
    Node<T>* rear;

public:
    Queue() { front = rear = nullptr; }

    ~Queue() {
        while (!isEmpty()) dequeue();
    }

    bool isEmpty() const { return front == nullptr; }

    void enqueue(T value) {
        Node<T>* newNode = new Node<T>(value);
        if (isEmpty()) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    T dequeue() {
        Node<T>* delptr = front;
        T value = delptr->element;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete delptr;
        return value;
    }
};

template <typename T>
class DoublyList {
private:
    Node<T>* head;
    Node<T>* tail;

public:
    DoublyList() { head = tail = nullptr; }

    ~DoublyList() {
        while (head != nullptr) removeNode(head);
    }

    bool isEmpty() const { return head == nullptr; }

    Node<T>* getHead() const { return head; }

    void append(T value) {
        Node<T>* newNode = new Node<T>(value);
        if (isEmpty()) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    void removeNode(Node<T>* node) {
        if (node->prev != nullptr) node->prev->next = node->next;
        else head = node->next;

        if (node->next != nullptr) node->next->prev = node->prev;
        else tail = node->prev;

        delete node;
    }

    void display() const {
        for (Node<T>* c = head; c != nullptr; c = c->next)
            c->element.print();
    }
};

const int BRANCHES = 5;
const string branchName[BRANCHES] = {"Cairo", "Giza", "Alexandria", "Mansoura", "Tanta"};

class Request {
public:
    string customer;
    int days;
};

class Rental {
public:
    int vehicleId;
    string customer;
    int days;
    double cost;

    void print() const {
        cout << "Vehicle " << vehicleId << " | " << customer
             << " | " << days << " day(s) | " << cost << " EGP" << endl;
    }
};

class Vehicle {
public:
    int id;
    string type;
    string model;
    double pricePerDay;
    int branch;
    bool available;
    Queue<Request> waiting;

    Vehicle(int id, string type, string model, double price, int branch) {
        this->id = id;
        this->type = type;
        this->model = model;
        this->pricePerDay = price;
        this->branch = branch;
        available = true;
    }

    void print() const {
        cout << "ID " << id << " | " << type << " | " << model
             << " | " << pricePerDay << " EGP/day | " << branchName[branch]
             << " | " << (available ? "Available" : "Rented") << endl;
    }
};

class TreeNode {
public:
    Vehicle* car;
    TreeNode* left;
    TreeNode* right;

    TreeNode(Vehicle* car) {
        this->car = car;
        left = right = nullptr;
    }
};

class VehicleTree {
private:
    TreeNode* root;

    void inorder(TreeNode* r) const {
        if (r == nullptr) return;
        inorder(r->left);
        r->car->print();
        inorder(r->right);
    }

    void destroy(TreeNode* r) {
        if (r == nullptr) return;
        destroy(r->left);
        destroy(r->right);
        delete r->car;
        delete r;
    }

public:
    VehicleTree() { root = nullptr; }
    ~VehicleTree() { destroy(root); }

    bool insert(Vehicle* car) {
        if (root == nullptr) {
            root = new TreeNode(car);
            return true;
        }
        TreeNode* parent = nullptr;
        TreeNode* current = root;
        while (current != nullptr) {
            parent = current;
            if (car->id < current->car->id) current = current->left;
            else if (car->id > current->car->id) current = current->right;
            else return false;
        }
        if (car->id < parent->car->id) parent->left = new TreeNode(car);
        else parent->right = new TreeNode(car);
        return true;
    }

    Vehicle* search(int id) const {
        TreeNode* current = root;
        while (current != nullptr) {
            if (id == current->car->id) return current->car;
            current = (id < current->car->id) ? current->left : current->right;
        }
        return nullptr;
    }

    bool remove(int id) {
        TreeNode* parent = nullptr;
        TreeNode* current = root;
        while (current != nullptr && current->car->id != id) {
            parent = current;
            current = (id < current->car->id) ? current->left : current->right;
        }
        if (current == nullptr) return false;

        delete current->car;

        if (current->left != nullptr && current->right != nullptr) {
            TreeNode* p = current;
            TreeNode* rightMost = current->left;
            while (rightMost->right != nullptr) {
                p = rightMost;
                rightMost = rightMost->right;
            }
            current->car = rightMost->car;
            if (p->right == rightMost) p->right = rightMost->left;
            else p->left = rightMost->left;
            delete rightMost;
            return true;
        }

        TreeNode* child = (current->left != nullptr) ? current->left : current->right;
        if (parent == nullptr) root = child;
        else if (parent->left == current) parent->left = child;
        else parent->right = child;
        delete current;
        return true;
    }

    void display() const {
        if (root == nullptr) cout << "No vehicles." << endl;
        inorder(root);
    }
};

string readText(const string& message) {
    string text;
    do {
        cout << message;
        if (!getline(cin, text)) return "Unknown";
    } while (text.empty());
    return text;
}

int readInt(const string& message, int low, int high) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value && value >= low && value <= high) {
            cin.ignore(1000, '\n');
            return value;
        }
        if (cin.eof()) return low;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input, try again." << endl;
    }
}

int readBranch() {
    for (int i = 0; i < BRANCHES; i++)
        cout << "  " << i << ") " << branchName[i] << endl;
    return readInt("Branch number: ", 0, BRANCHES - 1);
}

string readType() {
    int t = readInt("Type (1=Car, 2=Van, 3=Bike): ", 1, 3);
    if (t == 1) return "Car";
    if (t == 2) return "Van";
    return "Bike";
}

void startRental(Vehicle* car, const Request& r, DoublyList<Rental>& active) {
    Rental rental;
    rental.vehicleId = car->id;
    rental.customer = r.customer;
    rental.days = r.days;
    rental.cost = r.days * car->pricePerDay;
    active.append(rental);
    car->available = false;
    cout << "Rented to " << r.customer << ". Total = " << rental.cost << " EGP" << endl;
}

void rentVehicle(VehicleTree& tree, DoublyList<Rental>& active) {
    Vehicle* car = tree.search(readInt("Vehicle ID: ", 1, 999999));
    if (car == nullptr) {
        cout << "Vehicle not found." << endl;
        return;
    }
    Request r;
    r.customer = readText("Customer name: ");
    r.days = readInt("Number of days: ", 1, 365);

    if (car->available) {
        startRental(car, r, active);
    } else {
        car->waiting.enqueue(r);
        cout << "Vehicle is rented. You were added to the waiting list." << endl;
    }
}

void returnVehicle(VehicleTree& tree, DoublyList<Rental>& active, Stack<Rental>& history) {
    int id = readInt("Vehicle ID: ", 1, 999999);

    Node<Rental>* current = active.getHead();
    while (current != nullptr && current->element.vehicleId != id)
        current = current->next;

    if (current == nullptr) {
        cout << "This vehicle is not rented." << endl;
        return;
    }

    history.push(current->element);
    active.removeNode(current);

    Vehicle* car = tree.search(id);
    car->available = true;
    cout << "Vehicle returned." << endl;

    if (!car->waiting.isEmpty()) {
        cout << "Next customer in the waiting list:" << endl;
        startRental(car, car->waiting.dequeue(), active);
    }
}

int main() {
    VehicleTree tree;
    DoublyList<Rental> active;
    Stack<Rental> history;

    tree.insert(new Vehicle(50, "Car", "Toyota Corolla", 1200, 0));
    tree.insert(new Vehicle(30, "Car", "Hyundai Elantra", 1100, 2));
    tree.insert(new Vehicle(70, "Van", "Toyota Hiace", 2000, 1));
    tree.insert(new Vehicle(20, "Bike", "Honda CB150", 400, 4));
    tree.insert(new Vehicle(40, "Car", "Kia Cerato", 1150, 3));

    int choice;
    do {
        cout << "\n===== VEHICLE RENTAL SYSTEM =====" << endl;
        cout << "1) Show all vehicles\n2) Add vehicle\n3) Remove vehicle\n"
             << "4) Search vehicle\n5) Rent vehicle\n6) Return vehicle\n"
             << "0) Exit" << endl;
        choice = readInt("Choice: ", 0, 6);

        if (choice == 1) {
            tree.display();
        }
        else if (choice == 2) {
            int id = readInt("New ID: ", 1, 999999);
            if (tree.search(id) != nullptr) {
                cout << "This ID already exists." << endl;
                continue;
            }
            string type = readType();
            string model = readText("Model: ");
            int price = readInt("Price per day (EGP): ", 1, 100000);
            int branch = readBranch();
            tree.insert(new Vehicle(id, type, model, price, branch));
            cout << "Vehicle added." << endl;
        }
        else if (choice == 3) {
            int id = readInt("Vehicle ID: ", 1, 999999);
            Vehicle* car = tree.search(id);
            if (car == nullptr) cout << "Vehicle not found." << endl;
            else if (!car->available) cout << "Cannot remove a rented vehicle." << endl;
            else {
                tree.remove(id);
                cout << "Vehicle removed." << endl;
            }
        }
        else if (choice == 4) {
            Vehicle* car = tree.search(readInt("Vehicle ID: ", 1, 999999));
            if (car != nullptr) car->print();
            else cout << "Vehicle not found." << endl;
        }
        else if (choice == 5) {
            rentVehicle(tree, active);
        }
        else if (choice == 6) {
            returnVehicle(tree, active, history);
        }
    } while (choice != 0);

    return 0;
}