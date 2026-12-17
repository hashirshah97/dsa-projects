#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <climits>
#include <limits>
using namespace std;

// ============================================================
// DATA STRUCTURES AND ALGORITHMS - ASSIGNMENT 4
// University / City Information and Navigation System
// ============================================================

const string STUDENT = "Syed Hashir Shah";
const string ROLL = "F24-0943";
const string SECTION = "A";
const int RR = 43, T = 4, U = 3;
const int TABLE_SIZE = 11 + (RR % 5);
const int VERTICES = 7;

void line(char symbol = '=', int width = 78) {
    for (int i = 0; i < width; i++) cout << symbol;
    cout << '\n';
}

void heading(const string& title) {
    cout << '\n';
    line('=');
    cout << "  " << title << '\n';
    line('=');
}

void pauseScreen() {
    cout << "\nPress ENTER to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= low && value <= high) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Enter a number from " << low << " to " << high << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void banner() {
    time_t now = time(0);
    tm* localTime = localtime(&now);
    line('=');
    cout << "             UNIVERSITY OF HARIPUR\n";
    cout << "       DEPARTMENT OF INFORMATION TECHNOLOGY\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                  ASSIGNMENT 4\n";
    line('=');
    cout << left << setw(20) << "Student Name" << ": " << STUDENT << '\n';
    cout << left << setw(20) << "Roll Number" << ": " << ROLL << '\n';
    cout << left << setw(20) << "Section" << ": " << SECTION << '\n';
    cout << left << setw(20) << "Date" << ": " << put_time(localTime, "%Y-%m-%d") << '\n';
    cout << left << setw(20) << "Time" << ": " << put_time(localTime, "%H:%M:%S") << '\n';
    line('=');
    cout << "Project: University / City Information and Navigation System\n";
    cout << "Note: Graph distances are demonstration values, not verified road distances.\n";
    line('-');
}

int hashIndex(const string& key) {
    int sum = 0;
    for (char c : key) sum += static_cast<unsigned char>(c);
    return (sum + RR) % TABLE_SIZE;
}

// -------------------- PART 1: HASH TABLES --------------------
struct HNode {
    string key;
    HNode* next;
    HNode(string value) : key(value), next(nullptr) {}
};

class ChainHash {
    HNode* table[TABLE_SIZE];
public:
    ChainHash() {
        for (int i = 0; i < TABLE_SIZE; i++) table[i] = nullptr;
    }
    ~ChainHash() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HNode* current = table[i];
            while (current) {
                HNode* next = current->next;
                delete current;
                current = next;
            }
        }
    }
    void insert(const string& key) {
        int index = hashIndex(key);
        HNode* node = new HNode(key);
        if (!table[index]) table[index] = node;
        else {
            HNode* current = table[index];
            while (current->next) current = current->next;
            current->next = node;
        }
        cout << "Inserted: " << key << " | Hash Index: " << index << '\n';
    }
    bool search(const string& key) const {
        for (HNode* current = table[hashIndex(key)]; current; current = current->next)
            if (current->key == key) return true;
        return false;
    }
    bool remove(const string& key) {
        int index = hashIndex(key);
        HNode* current = table[index];
        HNode* previous = nullptr;
        while (current) {
            if (current->key == key) {
                if (previous) previous->next = current->next;
                else table[index] = current->next;
                delete current;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }
    void display() const {
        line('-');
        cout << left << setw(10) << "Index" << "Stored Values\n";
        line('-');
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(10) << i;
            for (HNode* current = table[i]; current; current = current->next)
                cout << current->key << " -> ";
            cout << "NULL\n";
        }
        line('-');
    }
};

class LinearHash {
    string table[TABLE_SIZE];
    bool used[TABLE_SIZE];
public:
    int collisions;
    LinearHash() : collisions(0) {
        for (int i = 0; i < TABLE_SIZE; i++) used[i] = false;
    }
    void insert(const string& key) {
        int home = hashIndex(key), index = home, checked = 0;
        while (used[index] && checked < TABLE_SIZE) {
            collisions++;
            index = (index + 1) % TABLE_SIZE;
            checked++;
        }
        if (checked == TABLE_SIZE) {
            cout << "Table is full. Could not insert: " << key << '\n';
            return;
        }
        table[index] = key;
        used[index] = true;
        cout << "Key: " << key << " | Hash Index: " << home
             << " | Stored At: " << index << '\n';
    }
    void display() const {
        line('-');
        cout << left << setw(10) << "Index" << "Stored Value\n";
        line('-');
        for (int i = 0; i < TABLE_SIZE; i++)
            cout << left << setw(10) << i << (used[i] ? table[i] : "[EMPTY]") << '\n';
        line('-');
    }
};

void runHashingPart() {
    heading("PART 1 - HASH TABLES AND COLLISION HANDLING");
    cout << "Objective: Store and retrieve place names using two collision-handling methods.\n";
    cout << "Hash Function: (ASCII Sum of Key + RR) mod Table Size\n";
    cout << "Table Size = 11 + (43 mod 5) = " << TABLE_SIZE << "\n\n";

    string keys[10] = {
        "Home of Syed Hashir Shah", "University of Haripur", "DHQ Hospital Haripur",
        "Haripur Main Bazaar", "Haripur Bus Stand", "Khalabat Township",
        "Tarbela Road", "Central Library Haripur", "Haripur Sports Complex",
        "Haripur Railway Station"
    };

    ChainHash chaining;
    LinearHash probing;
    cout << "A. SEPARATE CHAINING - INSERTION\n";
    line('-');
    for (const string& key : keys) chaining.insert(key);
    cout << "\nB. SEPARATE CHAINING - HASH TABLE\n";
    chaining.display();

    cout << "\nC. SEARCH OPERATION\n";
    cout << "Existing key: " << keys[0] << " -> "
         << (chaining.search(keys[0]) ? "FOUND" : "NOT FOUND") << '\n';
    cout << "Missing key: Nonexistent Haripur Museum -> "
         << (chaining.search("Nonexistent Haripur Museum") ? "FOUND" : "NOT FOUND") << '\n';

    cout << "\nD. DELETE OPERATION\n";
    cout << "Delete " << keys[0] << " -> "
         << (chaining.remove(keys[0]) ? "SUCCESSFUL" : "NOT FOUND") << '\n';
    cout << "Updated chaining table:\n";
    chaining.display();
    cout << "Load Factor after deletion = 9 / " << TABLE_SIZE
         << " = " << fixed << setprecision(3) << (9.0 / TABLE_SIZE) << '\n';

    cout << "\nE. LINEAR PROBING - INSERTION\n";
    line('-');
    for (const string& key : keys) probing.insert(key);
    cout << "\nF. LINEAR PROBING - HASH TABLE\n";
    probing.display();
    cout << "Total insertion collisions = " << probing.collisions << '\n';
    cout << "Load Factor = 10 / " << TABLE_SIZE << " = "
         << fixed << setprecision(3) << (10.0 / TABLE_SIZE) << '\n';
}

// -------------------- PART 2: BINARY SEARCH TREE --------------------
struct BNode {
    int key;
    BNode* left;
    BNode* right;
    BNode(int value) : key(value), left(nullptr), right(nullptr) {}
};

class BST {
    BNode* root;
    BNode* insertNode(BNode* node, int key) {
        if (!node) return new BNode(key);
        if (key < node->key) node->left = insertNode(node->left, key);
        else if (key > node->key) node->right = insertNode(node->right, key);
        return node;
    }
    bool findNode(BNode* node, int key) const {
        if (!node) return false;
        if (node->key == key) return true;
        return key < node->key ? findNode(node->left, key) : findNode(node->right, key);
    }
    void inorder(BNode* node) const {
        if (node) { inorder(node->left); cout << node->key << ' '; inorder(node->right); }
    }
    void preorder(BNode* node) const {
        if (node) { cout << node->key << ' '; preorder(node->left); preorder(node->right); }
    }
    void postorder(BNode* node) const {
        if (node) { postorder(node->left); postorder(node->right); cout << node->key << ' '; }
    }
    int height(BNode* node) const {
        if (!node) return -1;
        int leftHeight = height(node->left), rightHeight = height(node->right);
        return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    }
    BNode* minimumNode(BNode* node) const {
        while (node && node->left) node = node->left;
        return node;
    }
    BNode* deleteNode(BNode* node, int key) {
        if (!node) return nullptr;
        if (key < node->key) node->left = deleteNode(node->left, key);
        else if (key > node->key) node->right = deleteNode(node->right, key);
        else {
            if (!node->left) { BNode* temp = node->right; delete node; return temp; }
            if (!node->right) { BNode* temp = node->left; delete node; return temp; }
            BNode* successor = minimumNode(node->right);
            node->key = successor->key;
            node->right = deleteNode(node->right, successor->key);
        }
        return node;
    }
    void showTree(BNode* node, const string& prefix, bool isLeft) const {
        if (!node) return;
        cout << prefix << (isLeft ? "L---" : "R---") << node->key << '\n';
        showTree(node->left, prefix + "    ", true);
        showTree(node->right, prefix + "    ", false);
    }
    void destroy(BNode* node) {
        if (!node) return;
        destroy(node->left); destroy(node->right); delete node;
    }
public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }
    void insert(int key) { root = insertNode(root, key); }
    bool search(int key) const { return findNode(root, key); }
    void erase(int key) { root = deleteNode(root, key); }
    void traversals() const {
        cout << "Inorder   : "; inorder(root); cout << '\n';
        cout << "Preorder  : "; preorder(root); cout << '\n';
        cout << "Postorder : "; postorder(root); cout << '\n';
    }
    int getHeight() const { return height(root); }
    int smallest() const { BNode* node = minimumNode(root); return node ? node->key : -1; }
    int largest() const {
        BNode* node = root;
        if (!node) return -1;
        while (node->right) node = node->right;
        return node->key;
    }
    void display() const {
        if (!root) cout << "Tree is empty.\n";
        else {
            cout << "ROOT---" << root->key << '\n';
            showTree(root->left, "    ", true);
            showTree(root->right, "    ", false);
        }
    }
};

void runBSTPart() {
    heading("PART 2 - BINARY SEARCH TREE");
    cout << "Objective: Create a BST and perform insertion, searching, traversal and deletion.\n";
    cout << "Key Formula: key(i) = (RR + 13 * i) mod 100\n";
    int values[10];
    cout << "Generated Keys: ";
    for (int i = 0; i < 10; i++) { values[i] = (RR + 13 * i) % 100; cout << values[i] << ' '; }
    cout << "\n\nA. BST AFTER INSERTION\n";
    BST tree;
    for (int i = 0; i < 10; i++) tree.insert(values[i]);
    tree.display();
    cout << "\nB. TREE TRAVERSALS\n";
    tree.traversals();
    cout << "\nC. TREE INFORMATION\n";
    cout << "Height (edges) : " << tree.getHeight() << '\n';
    cout << "Smallest Key   : " << tree.smallest() << '\n';
    cout << "Largest Key    : " << tree.largest() << '\n';
    cout << "Search key_5 (" << values[5] << ") : "
         << (tree.search(values[5]) ? "FOUND" : "NOT FOUND") << '\n';
    cout << "\nD. DELETE ROOT KEY " << values[0] << " (USING INORDER SUCCESSOR)\n";
    tree.erase(values[0]);
    tree.display();
    cout << "\nUpdated traversals after deletion:\n";
    tree.traversals();
}

// -------------------- PART 3: GRAPH, BFS AND DFS --------------------
struct Edge { int to, weight; };
struct AdjList {
    Edge edges[12];
    int count;
    AdjList() : count(0) {}
};

class Graph {
public:
    string names[VERTICES] = {
        "University of Haripur", "DHQ Hospital Haripur", "Haripur Main Bazaar",
        "Khalabat Township", "Tarbela Road", "Haripur Bus Stand",
        "Central Library Haripur"
    };
    AdjList adj[VERTICES];
    void addEdge(int a, int b, int weight) {
        if (adj[a].count < 12 && adj[b].count < 12) {
            adj[a].edges[adj[a].count++] = {b, weight};
            adj[b].edges[adj[b].count++] = {a, weight};
        }
    }
    void sortNeighbours() {
        for (int v = 0; v < VERTICES; v++)
            for (int i = 0; i < adj[v].count - 1; i++)
                for (int j = 0; j < adj[v].count - 1 - i; j++)
                    if (names[adj[v].edges[j].to] > names[adj[v].edges[j + 1].to]) {
                        Edge temp = adj[v].edges[j];
                        adj[v].edges[j] = adj[v].edges[j + 1];
                        adj[v].edges[j + 1] = temp;
                    }
    }
    void display() const {
        line('-');
        cout << left << setw(8) << "Vertex" << setw(34) << "Location" << "Adjacent Vertices (weight)\n";
        line('-');
        for (int i = 0; i < VERTICES; i++) {
            cout << left << setw(8) << i << setw(34) << names[i];
            for (int j = 0; j < adj[i].count; j++)
                cout << adj[i].edges[j].to << " (" << adj[i].edges[j].weight << " km) ";
            cout << '\n';
        }
        line('-');
    }
    void bfs(int start) const {
        bool visited[VERTICES] = {};
        int queue[50], front = 0, rear = 0;
        queue[rear++] = start; visited[start] = true;
        cout << "BFS Traversal: ";
        while (front < rear) {
            int current = queue[front++];
            cout << current << ' ';
            for (int i = 0; i < adj[current].count; i++) {
                int next = adj[current].edges[i].to;
                if (!visited[next]) { visited[next] = true; queue[rear++] = next; }
            }
        }
        cout << '\n';
    }
    void dfsVisit(int current, bool visited[]) const {
        visited[current] = true;
        cout << current << ' ';
        for (int i = 0; i < adj[current].count; i++) {
            int next = adj[current].edges[i].to;
            if (!visited[next]) dfsVisit(next, visited);
        }
    }
    void dfs(int start) const {
        bool visited[VERTICES] = {};
        cout << "DFS Traversal: ";
        dfsVisit(start, visited);
        cout << '\n';
    }
};

Graph createCityGraph() {
    Graph graph;
    // These are sample weights only. Replace them with verified road distances if required.
    graph.addEdge(0, 1, 2); graph.addEdge(0, 2, 1); graph.addEdge(1, 2, 2);
    graph.addEdge(1, 5, 3); graph.addEdge(2, 3, 4); graph.addEdge(2, 6, 2);
    graph.addEdge(3, 4, 3); graph.addEdge(3, 5, 2); graph.addEdge(4, 5, 4);
    graph.addEdge(5, 6, 3);
    graph.sortNeighbours();
    return graph;
}

void runGraphPart() {
    heading("PART 3 - GRAPH REPRESENTATION, BFS AND DFS");
    cout << "Objective: Represent city locations using an undirected weighted adjacency list.\n";
    cout << "BFS uses a queue; DFS uses recursive depth-first exploration.\n\n";
    Graph graph = createCityGraph();
    cout << "A. VERTEX / LOCATION LIST\n";
    for (int i = 0; i < VERTICES; i++) cout << i << " = " << graph.names[i] << '\n';
    cout << "\nB. ADJACENCY LIST (SAMPLE DISTANCES)\n";
    graph.display();
    int start = RR % VERTICES;
    cout << "Personalized starting vertex = RR mod 7 = " << start << '\n';
    cout << "Starting Location: " << graph.names[start] << "\n\n";
    cout << "C. BREADTH-FIRST SEARCH\n"; graph.bfs(start);
    cout << "\nD. DEPTH-FIRST SEARCH\n"; graph.dfs(start);
}

// -------------------- PART 4: DIJKSTRA AND MIN-HEAP --------------------
struct HeapItem { int distance, vertex; };

class MinHeap {
    HeapItem items[300];
    int count;
    bool smaller(HeapItem a, HeapItem b) const {
        return a.distance < b.distance ||
               (a.distance == b.distance && a.vertex < b.vertex);
    }
    void swapItems(int i, int j) { HeapItem temp = items[i]; items[i] = items[j]; items[j] = temp; }
public:
    MinHeap() : count(0) {}
    bool empty() const { return count == 0; }
    void display() const {
        cout << '[';
        for (int i = 0; i < count; i++)
            cout << '(' << items[i].distance << ',' << items[i].vertex << ')' << (i + 1 < count ? ", " : "");
        cout << "]\n";
    }
    void insert(int distance, int vertex) {
        if (count >= 300) return;
        int index = count++;
        items[index] = {distance, vertex};
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (!smaller(items[index], items[parent])) break;
            swapItems(index, parent); index = parent;
        }
        cout << "Heap after insert(" << distance << ", " << vertex << "): "; display();
    }
    HeapItem extractMin() {
        HeapItem result = items[0];
        items[0] = items[--count];
        int index = 0;
        while (true) {
            int left = 2 * index + 1, right = left + 1, smallest = index;
            if (left < count && smaller(items[left], items[smallest])) smallest = left;
            if (right < count && smaller(items[right], items[smallest])) smallest = right;
            if (smallest == index) break;
            swapItems(index, smallest); index = smallest;
        }
        cout << "Heap after extractMin(): "; display();
        return result;
    }
};

void dijkstra(Graph& graph, int start, int destination) {
    int distance[VERTICES], previous[VERTICES];
    bool completed[VERTICES] = {};
    for (int i = 0; i < VERTICES; i++) { distance[i] = INT_MAX; previous[i] = -1; }
    distance[start] = 0;
    MinHeap heap;
    heap.insert(0, start);

    while (!heap.empty()) {
        HeapItem item = heap.extractMin();
        int current = item.vertex;
        if (item.distance > distance[current] || completed[current]) continue;
        completed[current] = true;
        for (int i = 0; i < graph.adj[current].count; i++) {
            Edge edge = graph.adj[current].edges[i];
            if (!completed[edge.to] && distance[current] != INT_MAX &&
                distance[current] + edge.weight < distance[edge.to]) {
                distance[edge.to] = distance[current] + edge.weight;
                previous[edge.to] = current;
                heap.insert(distance[edge.to], edge.to);
            }
        }
    }

    cout << "\nA. SHORTEST DISTANCES FROM SOURCE\n";
    line('-');
    cout << left << setw(9) << "Vertex" << setw(34) << "Location" << "Distance\n";
    line('-');
    for (int i = 0; i < VERTICES; i++) {
        cout << left << setw(9) << i << setw(34) << graph.names[i];
        if (distance[i] == INT_MAX) cout << "Unreachable\n";
        else cout << distance[i] << " km\n";
    }
    line('-');

    cout << "\nB. SHORTEST PATH\n";
    cout << "Source      : " << start << " - " << graph.names[start] << '\n';
    cout << "Destination : " << destination << " - " << graph.names[destination] << '\n';
    if (distance[destination] == INT_MAX) cout << "Path        : Unreachable\nTotal       : -1 km\n";
    else {
        int path[VERTICES], pathLength = 0;
        for (int vertex = destination; vertex != -1 && pathLength < VERTICES; vertex = previous[vertex])
            path[pathLength++] = vertex;
        cout << "Path        : ";
        for (int i = pathLength - 1; i >= 0; i--)
            cout << path[i] << (i ? " -> " : "\n");
        cout << "Total       : " << distance[destination] << " km\n";
    }
    cout << "\nTime Complexity: O((V + E) log V) using an adjacency list and binary min-heap.\n";
}

void runDijkstraPart() {
    heading("PART 4 - DIJKSTRA SHORTEST PATH USING BINARY MIN-HEAP");
    cout << "Objective: Find shortest distances and a shortest path from source to destination.\n";
    cout << "The min-heap always extracts the vertex with the smallest tentative distance.\n\n";
    Graph graph = createCityGraph();
    int start = RR % VERTICES;
    int destination = (RR + 3) % VERTICES;
    cout << "Personalized Source      = RR mod 7 = " << start << '\n';
    cout << "Personalized Destination = (RR + 3) mod 7 = " << destination << "\n\n";
    dijkstra(graph, start, destination);
}

// -------------------- PART 5: TOPOLOGICAL SORT --------------------
class Dependency {
    static const int COURSES = 6;
    string names[COURSES] = {
        "Programming Fundamentals", "Object Oriented Programming", "Database Systems",
        "Data Structures", "Algorithms", "Software Engineering"
    };
    int matrix[COURSES][COURSES];
public:
    Dependency() {
        for (int i = 0; i < COURSES; i++)
            for (int j = 0; j < COURSES; j++) matrix[i][j] = 0;
        addEdge(0, 1); addEdge(0, 2); addEdge(1, 3);
        addEdge(2, 5); addEdge(3, 4); addEdge(4, 5); addEdge(1, 5);
    }
    void addEdge(int from, int to) { matrix[from][to] = 1; }
    void display() const {
        line('-');
        cout << "Directed prerequisite edges:\n";
        for (int i = 0; i < COURSES; i++)
            for (int j = 0; j < COURSES; j++)
                if (matrix[i][j]) cout << names[i] << " -> " << names[j] << '\n';
        line('-');
    }
    bool topologicalSort() const {
        int indegree[COURSES] = {};
        for (int i = 0; i < COURSES; i++)
            for (int j = 0; j < COURSES; j++) if (matrix[i][j]) indegree[j]++;
        int queue[COURSES], front = 0, rear = 0;
        for (int i = 0; i < COURSES; i++) if (indegree[i] == 0) queue[rear++] = i;
        int processed = 0;
        cout << "Topological Order:\n";
        while (front < rear) {
            int current = queue[front++];
            cout << "  " << processed + 1 << ". " << names[current] << '\n';
            processed++;
            for (int next = 0; next < COURSES; next++) {
                if (matrix[current][next]) {
                    indegree[next]--;
                    if (indegree[next] == 0) queue[rear++] = next;
                }
            }
        }
        if (processed < COURSES) {
            cout << "Cycle detected: no valid topological ordering exists.\n";
            return false;
        }
        cout << "Result: A valid topological ordering exists.\n";
        return true;
    }
    void addReverseEdge() { addEdge(1, 0); }
};

void runTopologicalPart() {
    heading("PART 5 - TOPOLOGICAL SORTING AND CYCLE DETECTION");
    cout << "Objective: Arrange courses according to prerequisite dependencies.\n";
    cout << "Algorithm: Kahn's Algorithm using indegree values and a queue.\n\n";
    Dependency dependencies;
    cout << "A. ORIGINAL DIRECTED ACYCLIC GRAPH (DAG)\n";
    dependencies.display();
    cout << "B. TOPOLOGICAL SORT OF ORIGINAL GRAPH\n";
    dependencies.topologicalSort();
    cout << "\nC. CYCLE DETECTION DEMONSTRATION\n";
    cout << "Adding reverse edge: Object Oriented Programming -> Programming Fundamentals\n";
    dependencies.addReverseEdge();
    dependencies.display();
    dependencies.topologicalSort();
}

void showPersonalizedParameters() {
    heading("PERSONALIZED ASSIGNMENT PARAMETERS");
    cout << left << setw(34) << "Roll Number" << ROLL << '\n';
    cout << left << setw(34) << "RR" << RR << '\n';
    cout << left << setw(34) << "T" << T << '\n';
    cout << left << setw(34) << "U" << U << '\n';
    cout << left << setw(34) << "Hash Table Size = 11 + (RR mod 5)" << TABLE_SIZE << '\n';
    cout << left << setw(34) << "Hash Function" << "(ASCII Sum + RR) mod Table Size\n";
    cout << left << setw(34) << "BST Key Formula" << "(RR + 13 * i) mod 100\n";
    cout << left << setw(34) << "Graph Start Vertex = RR mod 7" << RR % VERTICES << '\n';
    cout << left << setw(34) << "Graph Destination = (RR + 3) mod 7" << (RR + 3) % VERTICES << '\n';
    cout << "\nGenerated BST keys: ";
    for (int i = 0; i < 10; i++) cout << (RR + 13 * i) % 100 << ' ';
    cout << '\n';
}

void runAllParts() {
    runHashingPart(); pauseScreen();
    runBSTPart(); pauseScreen();
    runGraphPart(); pauseScreen();
    runDijkstraPart(); pauseScreen();
    runTopologicalPart(); pauseScreen();
    showPersonalizedParameters();
    heading("ASSIGNMENT 4 COMPLETED");
    cout << "All five practical parts have been executed successfully.\n";
}

int main() {
    banner();
    while (true) {
        heading("MAIN MENU");
        cout << "[1] Run All Parts Automatically\n";
        cout << "[2] Part 1 - Hash Tables\n";
        cout << "[3] Part 2 - Binary Search Tree\n";
        cout << "[4] Part 3 - Graph, BFS and DFS\n";
        cout << "[5] Part 4 - Dijkstra with Binary Min-Heap\n";
        cout << "[6] Part 5 - Topological Sorting and Cycle Detection\n";
        cout << "[7] Show Personalized Parameters\n";
        cout << "[0] Exit\n";
        line('-');
        int choice = readInt("Enter your choice: ", 0, 7);
        if (choice == 0) {
            cout << "Thank you. Assignment 4 program closed.\n";
            break;
        }
        switch (choice) {
            case 1: runAllParts(); break;
            case 2: runHashingPart(); break;
            case 3: runBSTPart(); break;
            case 4: runGraphPart(); break;
            case 5: runDijkstraPart(); break;
            case 6: runTopologicalPart(); break;
            case 7: showPersonalizedParameters(); break;
        }
        pauseScreen();
    }
    return 0;
}
