/*
    DATA STRUCTURES AND ALGORITHMS - ASSIGNMENT 3
    Food Delivery Order Management System

    Student: Syed Hashir Shah
    Roll No.: F24-0943
    Section: A
    University: University of Haripur

    C++17 | MinGW g++ | Manual linked-list, deque, sorting and searching

    No STL containers (queue, list, vector, map, set, etc.) and no built-in
    sorting/searching algorithms are used for the required DSA operations.
*/

#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>
#include <limits>

using namespace std;

// ----------------------------- CONSTANTS ----------------------------------
const int ORIGINAL_RECORDS = 11;
const int TOTAL_RECORDS = 12; // 11 original orders + 1 VIP order

// -------------------------- ORDER RECORD ----------------------------------
struct Order {
    string orderID;
    string customerName;
    string foodItem;
    int quantity;
    string deliveryAddress;
    int priority;          // 1 = Highest, 2 = Medium, 3 = Normal
    int arrivalSequence;   // Used to preserve FIFO for equal priorities
};

// -------------------------- COMMON HELPERS --------------------------------
void printLine(char symbol = '=', int width = 95) {
    for (int i = 0; i < width; ++i) cout << symbol;
    cout << '\n';
}

void printBanner() {
    time_t now = time(nullptr);
    tm *localTime = localtime(&now);

    printLine('=');
    cout << "                 DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                         ASSIGNMENT 3\n\n";
    cout << " Student Name : Syed Hashir Shah\n";
    cout << " Roll Number  : F24-0943\n";
    cout << " Section      : A\n";

    if (localTime != nullptr) {
        cout << " Date         : " << put_time(localTime, "%d-%m-%Y") << '\n';
        cout << " Time         : " << put_time(localTime, "%I:%M:%S %p") << '\n';
    } else {
        cout << " Date/Time    : System date/time unavailable\n";
    }
    printLine('=');
    cout << "              FOOD DELIVERY ORDER MANAGEMENT SYSTEM\n";
    printLine('=');
}

// Clip long text so every table stays aligned in a normal terminal.
string fitText(const string &value, size_t width) {
    if (value.size() <= width) return value;
    if (width <= 2) return value.substr(0, width);
    return value.substr(0, width - 2) + "..";
}

void displayOrder(const Order &order) {
    cout << left
         << setw(8)  << fitText(order.orderID, 8)
         << setw(20) << fitText(order.customerName, 20)
         << setw(18) << fitText(order.foodItem, 18)
         << setw(6)  << order.quantity
         << setw(25) << fitText(order.deliveryAddress, 25)
         << setw(10) << order.priority
         << setw(8)  << order.arrivalSequence << '\n';
}

void displayOrderHeader() {
    printLine('-');
    cout << left
         << setw(8)  << "ID"
         << setw(20) << "Customer"
         << setw(18) << "Food Item"
         << setw(6)  << "Qty"
         << setw(25) << "Delivery Address"
         << setw(10) << "Priority"
         << setw(8)  << "Arrival" << '\n';
    printLine('-');
}

void displaySingleOrder(const Order &order) {
    displayOrderHeader();
    displayOrder(order);
    printLine('-');
}

void pauseScreen() {
    cout << "\nPress ENTER to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readMenuChoice() {
    int choice;
    while (true) {
        cout << "Enter your choice: ";
        if (cin >> choice) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }
        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// ----------------------- PERSONALIZED RECORDS ----------------------------
void generateOriginalRecords(Order records[ORIGINAL_RECORDS]) {
    // IDs 4301-4311, generated from RR = 43.
    // Priority(k) = ((k * (U + 2) + T) mod 3) + 1, T=4, U=3.
    const string ids[ORIGINAL_RECORDS] = {
        "4301", "4302", "4303", "4304", "4305", "4306",
        "4307", "4308", "4309", "4310", "4311"
    };
    const string names[ORIGINAL_RECORDS] = {
        "Syed Hashir Shah", "Ahmed Khan", "Ali Hassan", "Usman Tariq",
        "Hamza Malik", "Bilal Ahmed", "Hassan Raza", "Saad Ali",
        "Abdullah Khan", "Zain Abbas", "Daniyal Shah"
    };
    const string foods[ORIGINAL_RECORDS] = {
        "Zinger Burger", "Chicken Biryani", "Pizza", "Beef Burger",
        "Shawarma", "Chicken Karahi", "Alfredo Pasta", "French Fries",
        "BBQ Platter", "Club Sandwich", "Chicken Roll"
    };
    const int quantities[ORIGINAL_RECORDS] = {2, 1, 2, 1, 3, 1, 2, 2, 1, 2, 3};
    const string addresses[ORIGINAL_RECORDS] = {
        "University Road, Haripur", "Main Bazar, Haripur", "Khalabat Township, Haripur",
        "Sarai Saleh, Haripur", "Khanpur Road, Haripur", "Hattar, Haripur",
        "Panian, Haripur", "Darwesh, Haripur", "Ghazi, Haripur",
        "Central Haripur", "Kot Najibullah, Haripur"
    };
    const int priorities[ORIGINAL_RECORDS] = {1, 3, 2, 1, 3, 2, 1, 3, 2, 1, 3};

    for (int i = 0; i < ORIGINAL_RECORDS; ++i) {
        records[i].orderID = ids[i];
        records[i].customerName = names[i];
        records[i].foodItem = foods[i];
        records[i].quantity = quantities[i];
        records[i].deliveryAddress = addresses[i];
        records[i].priority = priorities[i];
        records[i].arrivalSequence = i + 1;
    }
}

Order createVIPOrder() {
    Order vip;
    vip.orderID = "4399";
    vip.customerName = "Muhammad Haris";
    vip.foodItem = "Special Family Pizza";
    vip.quantity = 2;
    vip.deliveryAddress = "Main Bazar, Haripur";
    vip.priority = 1;
    vip.arrivalSequence = 12; // Arrived after the 11 original orders.
    return vip;
}

void displayAllRecords(const Order records[ORIGINAL_RECORDS]) {
    cout << "\nPERSONALIZED ORIGINAL ORDER RECORDS (11)\n";
    displayOrderHeader();
    for (int i = 0; i < ORIGINAL_RECORDS; ++i) displayOrder(records[i]);
    printLine('-');
}

// =============================== QUEUE =====================================
// Queue implemented manually with a singly linked list.
class OrderQueue {
private:
    struct Node {
        Order data;
        Node *next;
        Node(const Order &order) : data(order), next(nullptr) {}
    };

    Node *frontNode;
    Node *rearNode;
    int count;

public:
    OrderQueue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    ~OrderQueue() { clear(); }

    bool isEmpty() const { return frontNode == nullptr; }
    int size() const { return count; }

    void enqueue(const Order &order) {
        Node *newNode = new Node(order);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        ++count;
        cout << "Order " << order.orderID << " successfully enqueued.\n";
    }

    bool dequeue(Order &removedOrder) {
        if (isEmpty()) {
            cout << "Queue is empty. No order can be dequeued.\n";
            return false;
        }

        Node *temp = frontNode;
        removedOrder = temp->data;
        frontNode = frontNode->next;
        delete temp;
        --count;

        if (frontNode == nullptr) rearNode = nullptr;
        cout << "Dequeued order: " << removedOrder.orderID << '\n';
        return true;
    }

    bool front(Order &frontOrder) const {
        if (isEmpty()) return false;
        frontOrder = frontNode->data;
        return true;
    }

    bool rear(Order &rearOrder) const {
        if (isEmpty()) return false;
        rearOrder = rearNode->data;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "\nQUEUE (FRONT -> REAR)\n";
        displayOrderHeader();
        Node *current = frontNode;
        while (current != nullptr) {
            displayOrder(current->data);
            current = current->next;
        }
        printLine('-');
        cout << "Current queue size: " << count << '\n';
    }

    void showFrontRearAndSize() const {
        Order temp;
        if (front(temp)) {
            cout << "Front order: " << temp.orderID << " (" << temp.customerName << ")\n";
        } else {
            cout << "Front order: None (queue is empty)\n";
        }
        if (rear(temp)) {
            cout << "Rear order : " << temp.orderID << " (" << temp.customerName << ")\n";
        } else {
            cout << "Rear order : None (queue is empty)\n";
        }
        cout << "Queue size : " << count << '\n';
    }

    void clear() {
        while (frontNode != nullptr) {
            Node *temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
        rearNode = nullptr;
        count = 0;
    }
};

void runQueueRequiredDemo(const Order records[ORIGINAL_RECORDS]) {
    OrderQueue queue;
    cout << "\n--- QUEUE REQUIRED DEMONSTRATION ---\n";
    cout << "Inserting all 11 original orders in arrival order.\n";
    for (int i = 0; i < ORIGINAL_RECORDS; ++i) queue.enqueue(records[i]);
    queue.display();

    cout << "\nDequeue the first three orders individually:\n";
    for (int i = 0; i < 3; ++i) {
        Order removed;
        if (queue.dequeue(removed)) {
            cout << "Removed customer: " << removed.customerName << '\n';
            queue.showFrontRearAndSize();
            queue.display();
        }
    }

    cout << "\nDemonstrating empty queue handling using a separate queue.\n";
    OrderQueue emptyQueue;
    Order removed;
    emptyQueue.dequeue(removed);
    emptyQueue.display();
}

void queueMenu(const Order records[ORIGINAL_RECORDS]) {
    OrderQueue queue;
    int choice;
    do {
        cout << "\n========== QUEUE OPERATIONS =========="
             << "\n1. Run complete required queue demonstration"
             << "\n2. Enqueue all 11 original records"
             << "\n3. Display queue"
             << "\n4. Dequeue one order"
             << "\n5. Show front, rear and size"
             << "\n6. Return to main menu\n";
        choice = readMenuChoice();
        if (choice == 1) runQueueRequiredDemo(records);
        else if (choice == 2) {
            if (!queue.isEmpty()) cout << "Queue already contains records; clear by returning and reopening this menu.\n";
            else for (int i = 0; i < ORIGINAL_RECORDS; ++i) queue.enqueue(records[i]);
        } else if (choice == 3) queue.display();
        else if (choice == 4) { Order removed; queue.dequeue(removed); queue.showFrontRearAndSize(); }
        else if (choice == 5) queue.showFrontRearAndSize();
        else if (choice != 6) cout << "Invalid menu choice.\n";
    } while (choice != 6);
}

// =========================== PRIORITY QUEUE ================================
// Sorted singly linked list. Smaller priority number means higher priority.
// New equal-priority nodes are placed AFTER existing equal-priority nodes,
// preserving FIFO order for customers with the same priority.
class OrderPriorityQueue {
private:
    struct Node {
        Order data;
        Node *next;
        Node(const Order &order) : data(order), next(nullptr) {}
    };
    Node *head;
    int count;

public:
    OrderPriorityQueue() : head(nullptr), count(0) {}
    ~OrderPriorityQueue() { clear(); }

    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }

    void insert(const Order &order) {
        Node *newNode = new Node(order);

        // Insert at head only if this priority is strictly higher.
        if (head == nullptr || order.priority < head->data.priority) {
            newNode->next = head;
            head = newNode;
        } else {
            Node *current = head;
            // <= is intentional: move past equal priorities to preserve FIFO.
            while (current->next != nullptr &&
                   current->next->data.priority <= order.priority) {
                current = current->next;
            }
            newNode->next = current->next;
            current->next = newNode;
        }
        ++count;
        cout << "Inserted order " << order.orderID
             << " with priority " << order.priority << ".\n";
    }

    bool serveNext(Order &servedOrder) {
        if (isEmpty()) {
            cout << "Priority queue is empty. No order to serve.\n";
            return false;
        }
        Node *temp = head;
        servedOrder = temp->data;
        head = head->next;
        delete temp;
        --count;
        cout << "Now serving: " << servedOrder.orderID << " - "
             << servedOrder.customerName << " (Priority "
             << servedOrder.priority << ")\n";
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Priority queue is empty.\n";
            return;
        }
        cout << "\nPRIORITY QUEUE (HIGHEST PRIORITY FIRST)\n";
        displayOrderHeader();
        Node *current = head;
        while (current != nullptr) {
            displayOrder(current->data);
            current = current->next;
        }
        printLine('-');
        cout << "Total orders: " << count << '\n';
    }

    void serveAll() {
        cout << "\nCOMPLETE ORDER SERVING SEQUENCE\n";
        int position = 1;
        Order served;
        while (serveNext(served)) {
            cout << "Serving position: " << position++ << '\n';
        }
    }

    void clear() {
        while (head != nullptr) {
            Node *temp = head;
            head = head->next;
            delete temp;
        }
        count = 0;
    }
};

void runPriorityQueueRequiredDemo(const Order records[ORIGINAL_RECORDS]) {
    OrderPriorityQueue priorityQueue;
    cout << "\n--- PRIORITY QUEUE REQUIRED DEMONSTRATION ---\n";
    cout << "Insert original records one by one; display after every insertion.\n";
    for (int i = 0; i < ORIGINAL_RECORDS; ++i) {
        priorityQueue.insert(records[i]);
        priorityQueue.display();
    }

    Order vip = createVIPOrder();
    cout << "\nInserting VIP order 4399. It has priority 1 and arrival sequence 12.\n";
    priorityQueue.insert(vip);
    priorityQueue.display();

    cout << "\nServing every order individually in priority/FIFO order.\n";
    priorityQueue.serveAll();
}

void priorityQueueMenu(const Order records[ORIGINAL_RECORDS]) {
    OrderPriorityQueue priorityQueue;
    int choice;
    do {
        cout << "\n======= PRIORITY QUEUE OPERATIONS ======="
             << "\n1. Run complete required priority queue demonstration"
             << "\n2. Insert 11 original orders and display after each insertion"
             << "\n3. Insert VIP order 4399"
             << "\n4. Display priority queue"
             << "\n5. Serve next order"
             << "\n6. Serve all remaining orders"
             << "\n7. Return to main menu\n";
        choice = readMenuChoice();
        if (choice == 1) runPriorityQueueRequiredDemo(records);
        else if (choice == 2) {
            if (!priorityQueue.isEmpty()) cout << "Queue already has orders. Use a fresh menu session for the full insertion demo.\n";
            else {
                for (int i = 0; i < ORIGINAL_RECORDS; ++i) {
                    priorityQueue.insert(records[i]);
                    priorityQueue.display();
                }
            }
        } else if (choice == 3) priorityQueue.insert(createVIPOrder());
        else if (choice == 4) priorityQueue.display();
        else if (choice == 5) { Order served; priorityQueue.serveNext(served); }
        else if (choice == 6) priorityQueue.serveAll();
        else if (choice != 7) cout << "Invalid menu choice.\n";
    } while (choice != 7);
}

// ================================= DEQUE ===================================
// Deque implemented with a doubly linked list (previous and next pointers).
class OrderDeque {
private:
    struct Node {
        Order data;
        Node *previous;
        Node *next;
        Node(const Order &order) : data(order), previous(nullptr), next(nullptr) {}
    };
    Node *frontNode;
    Node *rearNode;
    int count;

public:
    OrderDeque() : frontNode(nullptr), rearNode(nullptr), count(0) {}
    ~OrderDeque() { clear(); }

    bool isEmpty() const { return frontNode == nullptr; }
    int size() const { return count; }

    void insertFront(const Order &order) {
        Node *newNode = new Node(order);
        if (isEmpty()) frontNode = rearNode = newNode;
        else {
            newNode->next = frontNode;
            frontNode->previous = newNode;
            frontNode = newNode;
        }
        ++count;
        cout << "Inserted " << order.orderID << " at deque front.\n";
    }

    void insertRear(const Order &order) {
        Node *newNode = new Node(order);
        if (isEmpty()) frontNode = rearNode = newNode;
        else {
            newNode->previous = rearNode;
            rearNode->next = newNode;
            rearNode = newNode;
        }
        ++count;
        cout << "Inserted " << order.orderID << " at deque rear.\n";
    }

    bool deleteFront(Order &removedOrder) {
        if (isEmpty()) {
            cout << "Deque is empty. Cannot delete from front.\n";
            return false;
        }
        Node *temp = frontNode;
        removedOrder = temp->data;
        frontNode = frontNode->next;
        if (frontNode != nullptr) frontNode->previous = nullptr;
        else rearNode = nullptr;
        delete temp;
        --count;
        cout << "Deleted from front: " << removedOrder.orderID << '\n';
        return true;
    }

    bool deleteRear(Order &removedOrder) {
        if (isEmpty()) {
            cout << "Deque is empty. Cannot delete from rear.\n";
            return false;
        }
        Node *temp = rearNode;
        removedOrder = temp->data;
        rearNode = rearNode->previous;
        if (rearNode != nullptr) rearNode->next = nullptr;
        else frontNode = nullptr;
        delete temp;
        --count;
        cout << "Deleted from rear: " << removedOrder.orderID << '\n';
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }
        cout << "\nDEQUE (FRONT -> REAR)\n";
        displayOrderHeader();
        Node *current = frontNode;
        while (current != nullptr) {
            displayOrder(current->data);
            current = current->next;
        }
        printLine('-');
        cout << "Deque size: " << count << '\n';
    }

    void clear() {
        while (frontNode != nullptr) {
            Node *temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
        rearNode = nullptr;
        count = 0;
    }
};

void runDequeRequiredDemo(const Order records[ORIGINAL_RECORDS]) {
    OrderDeque deque;
    cout << "\n--- DEQUE REQUIRED DEMONSTRATION ---\n";
    cout << "Insert all 11 original records at the rear in arrival order.\n";
    for (int i = 0; i < ORIGINAL_RECORDS; ++i) {
        deque.insertRear(records[i]);
        deque.display();
    }

    cout << "\nInsert VIP order 4399 at the front.\n";
    deque.insertFront(createVIPOrder());
    deque.display();

    cout << "\nRemove most recently arrived original order 4311 from the rear.\n";
    Order removed;
    deque.deleteRear(removed);
    deque.display();

    cout << "\nDemonstrate deletion from the front as well.\n";
    deque.deleteFront(removed);
    deque.display();

    cout << "\nDemonstrate empty deque handling.\n";
    OrderDeque emptyDeque;
    emptyDeque.deleteFront(removed);
    emptyDeque.deleteRear(removed);
}

void dequeMenu(const Order records[ORIGINAL_RECORDS]) {
    OrderDeque deque;
    int choice;
    do {
        cout << "\n============= DEQUE OPERATIONS ============="
             << "\n1. Run complete required deque demonstration"
             << "\n2. Insert all original orders at rear"
             << "\n3. Insert VIP order at front"
             << "\n4. Delete from front"
             << "\n5. Delete from rear"
             << "\n6. Display deque"
             << "\n7. Return to main menu\n";
        choice = readMenuChoice();
        if (choice == 1) runDequeRequiredDemo(records);
        else if (choice == 2) {
            if (!deque.isEmpty()) cout << "Deque already contains records.\n";
            else for (int i = 0; i < ORIGINAL_RECORDS; ++i) deque.insertRear(records[i]);
            deque.display();
        } else if (choice == 3) { deque.insertFront(createVIPOrder()); deque.display(); }
        else if (choice == 4) { Order removed; deque.deleteFront(removed); deque.display(); }
        else if (choice == 5) { Order removed; deque.deleteRear(removed); deque.display(); }
        else if (choice == 6) deque.display();
        else if (choice != 7) cout << "Invalid menu choice.\n";
    } while (choice != 7);
}

// ============================ LINEAR SEARCH ================================
int linearSearch(const Order records[ORIGINAL_RECORDS], const string &target,
                 int &comparisons, bool showSteps) {
    comparisons = 0;
    for (int i = 0; i < ORIGINAL_RECORDS; ++i) {
        ++comparisons;
        if (showSteps) {
            cout << "Comparison " << comparisons << ": checking index " << i
                 << ", ID " << records[i].orderID << '\n';
        }
        if (records[i].orderID == target) return i;
    }
    return -1;
}

void runLinearSearchDemo(const Order records[ORIGINAL_RECORDS]) {
    const string targets[2] = {"4311", "4300"};
    cout << "\n--- LINEAR SEARCH DEMONSTRATION ---\n";
    for (int i = 0; i < 2; ++i) {
        int comparisons = 0;
        cout << "\nSearching for Order ID " << targets[i] << '\n';
        int index = linearSearch(records, targets[i], comparisons, true);
        if (index != -1) {
            cout << "Result: FOUND at array index " << index << '\n';
            displaySingleOrder(records[index]);
        } else cout << "Result: NOT FOUND\n";
        cout << "Total comparisons: " << comparisons << '\n';
    }
}

// ============================= BINARY SEARCH ===============================
// Manual Bubble Sort, ascending lexicographical order of fixed-width IDs.
void bubbleSort(Order records[ORIGINAL_RECORDS]) {
    for (int pass = 0; pass < ORIGINAL_RECORDS - 1; ++pass) {
        bool swapped = false;
        for (int j = 0; j < ORIGINAL_RECORDS - pass - 1; ++j) {
            if (records[j].orderID > records[j + 1].orderID) {
                Order temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break; // Optimization: stop if array is already sorted.
    }
}

int binarySearch(const Order records[ORIGINAL_RECORDS], const string &target,
                 int &comparisons, bool showSteps) {
    int low = 0;
    int high = ORIGINAL_RECORDS - 1;
    comparisons = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        ++comparisons;

        if (showSteps) {
            cout << "low=" << low << " (" << records[low].orderID << ")"
                 << ", mid=" << mid << " (" << records[mid].orderID << ")"
                 << ", high=" << high << " (" << records[high].orderID << ")\n";
            cout << "Comparison " << comparisons << ": target " << target
                 << " vs " << records[mid].orderID << '\n';
        }

        if (records[mid].orderID == target) return mid;
        if (records[mid].orderID < target) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

void runBinarySearchDemo(const Order originalRecords[ORIGINAL_RECORDS]) {
    Order sortedRecords[ORIGINAL_RECORDS];
    for (int i = 0; i < ORIGINAL_RECORDS; ++i) sortedRecords[i] = originalRecords[i];

    cout << "\n--- BINARY SEARCH DEMONSTRATION ---\n";
    cout << "Sorting a copy of the original array using manual Bubble Sort.\n";
    bubbleSort(sortedRecords);

    cout << "\nSORTED ARRAY (ASCENDING ORDER ID)\n";
    displayOrderHeader();
    for (int i = 0; i < ORIGINAL_RECORDS; ++i) displayOrder(sortedRecords[i]);
    printLine('-');

    const string targets[2] = {"4311", "4300"};
    for (int i = 0; i < 2; ++i) {
        int comparisons = 0;
        cout << "\nSearching for Order ID " << targets[i] << '\n';
        int index = binarySearch(sortedRecords, targets[i], comparisons, true);
        if (index != -1) {
            cout << "Result: FOUND at sorted array index " << index << '\n';
            displaySingleOrder(sortedRecords[index]);
        } else cout << "Result: NOT FOUND\n";
        cout << "Total comparisons: " << comparisons << '\n';
    }
}

void linearSearchMenu(const Order records[ORIGINAL_RECORDS]) {
    int choice;
    do {
        cout << "\n============= LINEAR SEARCH ============="
             << "\n1. Run required searches (4311 and 4300)"
             << "\n2. Search for a custom ID"
             << "\n3. Return to main menu\n";
        choice = readMenuChoice();
        if (choice == 1) runLinearSearchDemo(records);
        else if (choice == 2) {
            string target;
            cout << "Enter order ID: ";
            getline(cin, target);
            int comparisons = 0;
            int index = linearSearch(records, target, comparisons, true);
            if (index >= 0) { cout << "Record found.\n"; displaySingleOrder(records[index]); }
            else cout << "Record not found.\n";
            cout << "Comparisons: " << comparisons << '\n';
        } else if (choice != 3) cout << "Invalid menu choice.\n";
    } while (choice != 3);
}

void binarySearchMenu(const Order records[ORIGINAL_RECORDS]) {
    int choice;
    do {
        cout << "\n============= BINARY SEARCH ============="
             << "\n1. Run required searches (4311 and 4300)"
             << "\n2. Return to main menu\n";
        choice = readMenuChoice();
        if (choice == 1) runBinarySearchDemo(records);
        else if (choice != 2) cout << "Invalid menu choice.\n";
    } while (choice != 2);
}

// ================================== MAIN ===================================
int main() {
    Order originalRecords[ORIGINAL_RECORDS];
    generateOriginalRecords(originalRecords);

    printBanner();
    cout << "Personalized data loaded: 11 original orders. VIP order 4399 is added "
         << "in the relevant demonstrations.\n";

    int choice;
    do {
        cout << "\n==================== MAIN MENU ===================="
             << "\n1. Queue Operations"
             << "\n2. Priority Queue Operations"
             << "\n3. Deque Operations"
             << "\n4. Linear Search"
             << "\n5. Binary Search"
             << "\n6. Display Personalized Records"
             << "\n7. Exit"
             << "\n====================================================\n";
        choice = readMenuChoice();

        switch (choice) {
            case 1: queueMenu(originalRecords); break;
            case 2: priorityQueueMenu(originalRecords); break;
            case 3: dequeMenu(originalRecords); break;
            case 4: linearSearchMenu(originalRecords); break;
            case 5: binarySearchMenu(originalRecords); break;
            case 6: displayAllRecords(originalRecords); break;
            case 7: cout << "Thank you for using the Food Delivery Order Management System.\n"; break;
            default: cout << "Invalid choice. Please select 1-7.\n";
        }
    } while (choice != 7);

    return 0;
}
