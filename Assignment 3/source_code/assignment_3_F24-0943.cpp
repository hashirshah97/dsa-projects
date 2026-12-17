/*
    DATA STRUCTURES AND ALGORITHMS - ASSIGNMENT 3
    FOOD DELIVERY ORDER MANAGEMENT SYSTEM

    Student: Syed Hashir Shah
    Roll No.: F24-0943
    Section: A
    University: University of Haripur

    C++17 | Manual Queue, Priority Queue, Deque, Sorting and Searching
    No STL containers are used for the required data structures.
*/

#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>
#include <limits>
using namespace std;

const int ORIGINAL_RECORDS = 11;
const int TOTAL_RECORDS = 12;
const int BOX_WIDTH = 76;

// ------------------------- LABORATORY DISPLAY HELPERS -------------------------

string repeatChar(char ch, int count) {
    string result = "";
    for (int i = 0; i < count; i++) result += ch;
    return result;
}

string fitText(const string& text, int width) {
    if ((int)text.length() >= width) return text.substr(0, width);
    return text + repeatChar(' ', width - (int)text.length());
}

string centerText(const string& text, int width) {
    if ((int)text.length() >= width) return text.substr(0, width);
    int left = (width - (int)text.length()) / 2;
    return repeatChar(' ', left) + text +
           repeatChar(' ', width - (int)text.length() - left);
}

void boxLine(char ch = '=') {
    cout << "+" << repeatChar(ch, BOX_WIDTH) << "+\n";
}

void boxText(const string& text) {
    cout << "| " << fitText(text, BOX_WIDTH - 2) << "|\n";
}

void boxCenter(const string& text) {
    cout << "|" << centerText(text, BOX_WIDTH) << "|\n";
}

void title(const string& text) {
    cout << "\n";
    boxLine('=');
    boxCenter(text);
    boxLine('=');
}

void step(const string& text) {
    cout << "\n  >> " << text << "\n";
}

void success(const string& text) {
    cout << "  [+] " << text << "\n";
}

void removed(const string& text) {
    cout << "  [-] " << text << "\n";
}

void info(const string& text) {
    cout << "  [i] " << text << "\n";
}

void warning(const string& text) {
    cout << "  [!] " << text << "\n";
}

void waitEnter() {
    cout << "\n  Press ENTER to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readChoice() {
    int choice;
    while (true) {
        cout << "  Enter your choice: ";
        if (cin >> choice) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }
        warning("Invalid input. Please enter a number.");
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void printBanner() {
    time_t now = time(0);
    tm* localTime = localtime(&now);

    cout << "\n";
    boxLine('=');
    boxCenter("DATA STRUCTURES AND ALGORITHMS");
    boxCenter("ASSIGNMENT 3");
    boxLine('-');
    boxText("Student Name : Syed Hashir Shah");
    boxText("Roll Number  : F24-0943");
    boxText("Section      : A");
    boxText("University   : University of Haripur");

    if (localTime != nullptr) {
        char dateBuffer[40], timeBuffer[40];
        strftime(dateBuffer, sizeof(dateBuffer), "%d-%m-%Y", localTime);
        strftime(timeBuffer, sizeof(timeBuffer), "%I:%M:%S %p", localTime);
        boxText(string("Date         : ") + dateBuffer);
        boxText(string("Time         : ") + timeBuffer);
    }

    boxLine('=');
    boxCenter("FOOD DELIVERY ORDER MANAGEMENT SYSTEM");
    boxLine('=');
}

// ------------------------------ ORDER RECORD ---------------------------------

struct Order {
    string orderID;
    string customerName;
    string foodItem;
    int quantity;
    string deliveryAddress;
    int priority;
    int arrivalSequence;
};

const string ORDER_IDS[ORIGINAL_RECORDS] = {
    "4301", "4302", "4303", "4304", "4305", "4306",
    "4307", "4308", "4309", "4310", "4311"
};

const string CUSTOMER_NAMES[ORIGINAL_RECORDS] = {
    "Syed Hashir Shah", "Ahmed Khan", "Ali Hassan", "Usman Tariq",
    "Hamza Malik", "Bilal Ahmed", "Hassan Raza", "Saad Ali",
    "Abdullah Khan", "Zain Abbas", "Daniyal Shah"
};

const string FOOD_ITEMS[ORIGINAL_RECORDS] = {
    "Zinger Burger", "Chicken Biryani", "Pizza", "Beef Burger",
    "Shawarma", "Chicken Karahi", "Alfredo Pasta", "French Fries",
    "BBQ Platter", "Club Sandwich", "Chicken Roll"
};

const int QUANTITIES[ORIGINAL_RECORDS] = {2, 1, 2, 1, 3, 1, 2, 2, 1, 2, 3};

const string ADDRESSES[ORIGINAL_RECORDS] = {
    "University Road, Haripur", "Main Bazar, Haripur",
    "Khalabat Township, Haripur", "Sarai Saleh, Haripur",
    "Khanpur Road, Haripur", "Hattar, Haripur", "Panian, Haripur",
    "Darwesh, Haripur", "Ghazi, Haripur", "Central Haripur",
    "Kot Najibullah, Haripur"
};

const int PRIORITIES[ORIGINAL_RECORDS] = {1, 3, 2, 1, 3, 2, 1, 3, 2, 1, 3};

void generateRecords(Order records[]) {
    for (int i = 0; i < ORIGINAL_RECORDS; i++) {
        records[i].orderID = ORDER_IDS[i];
        records[i].customerName = CUSTOMER_NAMES[i];
        records[i].foodItem = FOOD_ITEMS[i];
        records[i].quantity = QUANTITIES[i];
        records[i].deliveryAddress = ADDRESSES[i];
        records[i].priority = PRIORITIES[i];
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
    vip.arrivalSequence = 12;
    return vip;
}

string describeOrder(const Order& order) {
    return order.orderID + " | " + order.customerName + " | " +
           order.foodItem + " | Qty: " + to_string(order.quantity) +
           " | Priority: " + to_string(order.priority);
}

void tableLine() {
    cout << "  +" << repeatChar('-', 6) << "+"
         << repeatChar('-', 21) << "+"
         << repeatChar('-', 19) << "+"
         << repeatChar('-', 6) << "+"
         << repeatChar('-', 27) << "+"
         << repeatChar('-', 10) << "+"
         << repeatChar('-', 9) << "+\n";
}

void tableHeader() {
    tableLine();
    cout << "  | " << fitText("ID", 4)
         << " | " << fitText("Customer", 19)
         << " | " << fitText("Food Item", 17)
         << " | " << fitText("Qty", 4)
         << " | " << fitText("Delivery Address", 25)
         << " | " << fitText("Priority", 8)
         << " | " << fitText("Arrival", 7) << " |\n";
    tableLine();
}

void displayOrder(const Order& order) {
    cout << "  | " << fitText(order.orderID, 4)
         << " | " << fitText(order.customerName, 19)
         << " | " << fitText(order.foodItem, 17)
         << " | " << fitText(to_string(order.quantity), 4)
         << " | " << fitText(order.deliveryAddress, 25)
         << " | " << fitText("P" + to_string(order.priority), 8)
         << " | " << fitText(to_string(order.arrivalSequence), 7) << " |\n";
}

void displayAllRecords(const Order records[]) {
    title("PERSONALIZED FOOD DELIVERY RECORDS");
    tableHeader();
    for (int i = 0; i < ORIGINAL_RECORDS; i++) displayOrder(records[i]);
    tableLine();
    info("Total original records = " + to_string(ORIGINAL_RECORDS));
}

// ======================== PART 1: QUEUE USING LINKED LIST =====================

class OrderQueue {
private:
    struct Node {
        Order data;
        Node* next;
        Node(const Order& order) {
            data = order;
            next = nullptr;
        }
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    OrderQueue() {
        frontNode = rearNode = nullptr;
        count = 0;
    }

    ~OrderQueue() {
        clear();
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    int size() const {
        return count;
    }

    void enqueue(const Order& order) {
        Node* newNode = new Node(order);

        if (isEmpty()) frontNode = rearNode = newNode;
        else {
            rearNode->next = newNode;
            rearNode = newNode;
        }

        count++;
    }

    bool dequeue(Order& result) {
        if (isEmpty()) return false;

        Node* temp = frontNode;
        result = temp->data;
        frontNode = frontNode->next;
        delete temp;
        count--;

        if (frontNode == nullptr) rearNode = nullptr;
        return true;
    }

    bool getFront(Order& result) const {
        if (isEmpty()) return false;
        result = frontNode->data;
        return true;
    }

    bool getRear(Order& result) const {
        if (isEmpty()) return false;
        result = rearNode->data;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            warning("Queue is EMPTY.");
            return;
        }

        tableHeader();
        Node* current = frontNode;

        while (current != nullptr) {
            displayOrder(current->data);
            current = current->next;
        }

        tableLine();
        info("Queue size = " + to_string(count));
    }

    void showFrontRearSize() const {
        Order temp;
        if (getFront(temp))
            info("FRONT: " + temp.orderID + " - " + temp.customerName);
        else info("FRONT: None");

        if (getRear(temp))
            info("REAR : " + temp.orderID + " - " + temp.customerName);
        else info("REAR : None");

        info("SIZE  : " + to_string(count));
    }

    void clear() {
        while (frontNode != nullptr) {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
        rearNode = nullptr;
        count = 0;
    }
};

void part1(const Order records[]) {
    title("PART 1 | QUEUE USING SINGLY LINKED LIST (FIFO)");
    OrderQueue queue;

    step("Step 1: Enqueue all 11 orders in arrival order.");
    for (int i = 0; i < ORIGINAL_RECORDS; i++) {
        queue.enqueue(records[i]);
        success("Enqueued: " + describeOrder(records[i]));
    }

    step("Step 2: Display the complete queue.");
    queue.display();
    queue.showFrontRearSize();

    step("Step 3: Dequeue the first three orders.");
    for (int i = 0; i < 3; i++) {
        Order result;
        if (queue.dequeue(result)) {
            removed("Dequeued: " + describeOrder(result));
            queue.showFrontRearSize();
        }
    }

    step("Step 4: Display the remaining queue.");
    queue.display();

    step("Step 5: Dequeue all remaining orders.");
    while (!queue.isEmpty()) {
        Order result;
        queue.dequeue(result);
        removed("Removed: " + result.orderID + " - " + result.customerName);
    }

    info(string("isEmpty() = ") + (queue.isEmpty() ? "true" : "false"));

    step("Step 6: Try to dequeue from an empty queue.");
    Order result;
    if (!queue.dequeue(result))
        warning("UNDERFLOW! Queue is empty; no order can be removed.");
}

// ===================== PART 2: PRIORITY QUEUE USING LINKED LIST ===============

class OrderPriorityQueue {
private:
    struct Node {
        Order data;
        Node* next;
        Node(const Order& order) {
            data = order;
            next = nullptr;
        }
    };

    Node* head;
    int count;

public:
    OrderPriorityQueue() {
        head = nullptr;
        count = 0;
    }

    ~OrderPriorityQueue() {
        clear();
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return count;
    }

    void insert(const Order& order) {
        Node* newNode = new Node(order);

        if (head == nullptr || order.priority < head->data.priority) {
            newNode->next = head;
            head = newNode;
        } else {
            Node* current = head;

            // Move past equal priorities to preserve arrival order (FIFO).
            while (current->next != nullptr &&
                   current->next->data.priority <= order.priority) {
                current = current->next;
            }

            newNode->next = current->next;
            current->next = newNode;
        }

        count++;
    }

    bool serveNext(Order& result) {
        if (isEmpty()) return false;

        Node* temp = head;
        result = temp->data;
        head = head->next;
        delete temp;
        count--;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            warning("Priority queue is EMPTY.");
            return;
        }

        cout << "  HEAD -> ";
        Node* current = head;

        while (current != nullptr) {
            cout << "[" << current->data.orderID
                 << "|P" << current->data.priority << "] -> ";
            current = current->next;
        }

        cout << "NULL\n";
        info("Priority queue size = " + to_string(count));
    }

    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        count = 0;
    }
};

void part2(const Order records[]) {
    title("PART 2 | PRIORITY QUEUE USING SORTED LINKED LIST");
    info("Priority 1 = Highest, Priority 2 = Medium, Priority 3 = Normal.");
    info("Equal priorities are served in their original arrival order.");

    OrderPriorityQueue priorityQueue;

    step("Step 1: Insert all original orders one by one.");
    for (int i = 0; i < ORIGINAL_RECORDS; i++) {
        priorityQueue.insert(records[i]);
        success("Inserted " + records[i].orderID +
                " with priority " + to_string(records[i].priority));
        priorityQueue.display();
    }

    step("Step 2: Insert VIP order 4399 with highest priority.");
    Order vip = createVIPOrder();
    priorityQueue.insert(vip);
    success("VIP order inserted: " + describeOrder(vip));
    priorityQueue.display();

    step("Step 3: Serve all orders according to priority.");
    int position = 1;
    Order result;

    while (priorityQueue.serveNext(result)) {
        removed("Serving #" + to_string(position++) + ": " +
                describeOrder(result));
    }

    info("All priority queue orders have been served.");
}

// ======================== PART 3: DEQUE USING DOUBLY LINKED LIST ===============

class OrderDeque {
private:
    struct Node {
        Order data;
        Node* previous;
        Node* next;

        Node(const Order& order) {
            data = order;
            previous = nullptr;
            next = nullptr;
        }
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    OrderDeque() {
        frontNode = rearNode = nullptr;
        count = 0;
    }

    ~OrderDeque() {
        clear();
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    int size() const {
        return count;
    }

    void insertFront(const Order& order) {
        Node* newNode = new Node(order);

        if (isEmpty()) frontNode = rearNode = newNode;
        else {
            newNode->next = frontNode;
            frontNode->previous = newNode;
            frontNode = newNode;
        }

        count++;
    }

    void insertRear(const Order& order) {
        Node* newNode = new Node(order);

        if (isEmpty()) frontNode = rearNode = newNode;
        else {
            newNode->previous = rearNode;
            rearNode->next = newNode;
            rearNode = newNode;
        }

        count++;
    }

    bool deleteFront(Order& result) {
        if (isEmpty()) return false;

        Node* temp = frontNode;
        result = temp->data;
        frontNode = frontNode->next;

        if (frontNode != nullptr) frontNode->previous = nullptr;
        else rearNode = nullptr;

        delete temp;
        count--;
        return true;
    }

    bool deleteRear(Order& result) {
        if (isEmpty()) return false;

        Node* temp = rearNode;
        result = temp->data;
        rearNode = rearNode->previous;

        if (rearNode != nullptr) rearNode->next = nullptr;
        else frontNode = nullptr;

        delete temp;
        count--;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            warning("Deque is EMPTY.");
            return;
        }

        cout << "  FRONT <-> ";
        Node* current = frontNode;

        while (current != nullptr) {
            cout << "[" << current->data.orderID << "] <-> ";
            current = current->next;
        }

        cout << "REAR\n";
        info("Deque size = " + to_string(count));
    }

    void clear() {
        while (frontNode != nullptr) {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
        rearNode = nullptr;
        count = 0;
    }
};

void part3(const Order records[]) {
    title("PART 3 | DEQUE USING DOUBLY LINKED LIST");
    OrderDeque deque;

    step("Step 1: Insert all 11 original orders at the rear.");
    for (int i = 0; i < ORIGINAL_RECORDS; i++) {
        deque.insertRear(records[i]);
        success("insertRear(" + records[i].orderID + ")");
    }
    deque.display();

    step("Step 2: Insert VIP order 4399 at the front.");
    Order vip = createVIPOrder();
    deque.insertFront(vip);
    success("insertFront(" + vip.orderID + ")");
    deque.display();

    step("Step 3: Delete the most recently arrived order from the rear.");
    Order result;
    if (deque.deleteRear(result))
        removed("Deleted from REAR: " + describeOrder(result));
    deque.display();

    step("Step 4: Delete the VIP order from the front.");
    if (deque.deleteFront(result))
        removed("Deleted from FRONT: " + describeOrder(result));
    deque.display();

    step("Step 5: Insert order 4311 at the front.");
    deque.insertFront(records[ORIGINAL_RECORDS - 1]);
    success("Inserted 4311 at FRONT.");
    deque.display();

    step("Step 6: Delete one order from the rear.");
    if (deque.deleteRear(result))
        removed("Deleted from REAR: " + describeOrder(result));
    deque.display();

    step("Step 7: Demonstrate deletion from an empty deque.");
    OrderDeque emptyDeque;
    if (!emptyDeque.deleteFront(result))
        warning("Cannot delete from FRONT. Deque is empty.");
    if (!emptyDeque.deleteRear(result))
        warning("Cannot delete from REAR. Deque is empty.");
}

// ============================ PART 4: LINEAR SEARCH ============================

int linearSearch(const Order records[], int size, const string& target,
                 int& comparisons, bool showSteps) {
    comparisons = 0;

    for (int i = 0; i < size; i++) {
        comparisons++;

        if (showSteps) {
            cout << "  Comparison " << comparisons
                 << ": checking index " << i
                 << ", ID = " << records[i].orderID << "\n";
        }

        if (records[i].orderID == target) return i;
    }

    return -1;
}

void part4(const Order records[]) {
    title("PART 4 | LINEAR SEARCH");
    const string targets[2] = {"4311", "4300"};

    step("Step 1: Search in the original unsorted array.");

    for (int i = 0; i < 2; i++) {
        int comparisons = 0;
        cout << "\n  Searching for Order ID: " << targets[i] << "\n";

        int index = linearSearch(records, ORIGINAL_RECORDS,
                                 targets[i], comparisons, true);

        if (index != -1) {
            success("Record FOUND at index " + to_string(index));
            displayOrder(records[index]);
        } else {
            warning("Record NOT FOUND.");
        }

        info("Total comparisons = " + to_string(comparisons));
    }
}

// ============================ PART 5: BINARY SEARCH ============================

// Manual Bubble Sort in ascending order.
void bubbleSort(Order records[]) {
    for (int pass = 0; pass < ORIGINAL_RECORDS - 1; pass++) {
        bool swapped = false;

        for (int j = 0; j < ORIGINAL_RECORDS - pass - 1; j++) {
            if (records[j].orderID > records[j + 1].orderID) {
                Order temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
                swapped = true;
            }
        }

        if (!swapped) break;
    }
}

int binarySearch(const Order records[], int size, const string& target,
                 int& comparisons, bool showSteps) {
    int low = 0;
    int high = size - 1;
    comparisons = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        comparisons++;

        if (showSteps) {
            cout << "  low = " << low << " (" << records[low].orderID << ")"
                 << " | mid = " << mid << " (" << records[mid].orderID << ")"
                 << " | high = " << high << " (" << records[high].orderID << ")\n";
        }

        if (records[mid].orderID == target) return mid;

        if (records[mid].orderID < target) {
            if (showSteps) info("Target is greater. Search RIGHT half.");
            low = mid + 1;
        } else {
            if (showSteps) info("Target is smaller. Search LEFT half.");
            high = mid - 1;
        }
    }

    return -1;
}

void part5(const Order originalRecords[]) {
    title("PART 5 | BINARY SEARCH");
    Order sortedRecords[ORIGINAL_RECORDS];

    step("Step 1: Copy original records into another array.");
    for (int i = 0; i < ORIGINAL_RECORDS; i++)
        sortedRecords[i] = originalRecords[i];
    success("Array copied successfully.");

    step("Step 2: Sort the copied array using manual Bubble Sort.");
    bubbleSort(sortedRecords);
    success("Array sorted in ascending order.");

    cout << "\n  SORTED ORDER IDs:\n  ";
    for (int i = 0; i < ORIGINAL_RECORDS; i++)
        cout << sortedRecords[i].orderID << " ";
    cout << "\n";

    step("Step 3: Search for existing ID 4311 and missing ID 4300.");
    const string targets[2] = {"4311", "4300"};

    for (int i = 0; i < 2; i++) {
        int comparisons = 0;
        cout << "\n  Searching for Order ID: " << targets[i] << "\n";

        int index = binarySearch(sortedRecords, ORIGINAL_RECORDS,
                                 targets[i], comparisons, true);

        if (index != -1) {
            success("Record FOUND at sorted index " + to_string(index));
            displayOrder(sortedRecords[index]);
        } else {
            warning("Record NOT FOUND.");
        }

        info("Total comparisons = " + to_string(comparisons));
    }
}

// ================================= MAIN MENU ===================================

int main() {
    Order records[ORIGINAL_RECORDS];
    generateRecords(records);

    printBanner();

    cout << "\n";
    boxLine('=');
    boxText("System       : Food Delivery Order Management System");
    boxText("Original     : 11 orders");
    boxText("VIP Order    : 4399");
    boxText("Total        : 12 orders");
    boxText("Priority     : 1 = Highest, 2 = Medium, 3 = Normal");
    boxLine('=');

    int choice = -1;

    while (choice != 0) {
        cout << "\n";
        boxLine('=');
        boxCenter("MAIN MENU");
        boxLine('-');
        boxText("1. Part 1 - Queue using Singly Linked List");
        boxText("2. Part 2 - Priority Queue using Linked List");
        boxText("3. Part 3 - Deque using Doubly Linked List");
        boxText("4. Part 4 - Linear Search");
        boxText("5. Part 5 - Binary Search");
        boxText("6. Display All Personalized Records");
        boxText("7. Run ALL Parts Automatically");
        boxText("0. Exit");
        boxLine('=');

        choice = readChoice();

        switch (choice) {
            case 1:
                part1(records);
                waitEnter();
                break;

            case 2:
                part2(records);
                waitEnter();
                break;

            case 3:
                part3(records);
                waitEnter();
                break;

            case 4:
                part4(records);
                waitEnter();
                break;

            case 5:
                part5(records);
                waitEnter();
                break;

            case 6:
                displayAllRecords(records);
                waitEnter();
                break;

            case 7:
                part1(records);
                waitEnter();
                part2(records);
                waitEnter();
                part3(records);
                waitEnter();
                part4(records);
                waitEnter();
                part5(records);
                waitEnter();
                break;

            case 0:
                cout << "\n  Thank you for using the Food Delivery Order Management System.\n";
                break;

            default:
                warning("Invalid choice. Please select a number from 0 to 7.");
        }
    }

    return 0;
}
