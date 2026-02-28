/*
 * DSA IMPLEMENTATIONS FOR INVENTORY MANAGEMENT SYSTEM
 * ====================================================
 * This file demonstrates various Data Structures and Algorithms
 * used in our Medical Shop Inventory System
 */

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <unordered_map>
#include <algorithm>
#include <ctime>
#include <sstream>
using namespace std;

// ========== 1. PRODUCT CLASS ==========
class Product {
public:
    int id;
    string name;
    string category;
    int quantity;
    double price;
    time_t expiryDate;
    string batchNo;
    
    Product(int i, string n, string c, int q, double p, time_t e, string b) {
        id = i;
        name = n;
        category = c;
        quantity = q;
        price = p;
        expiryDate = e;
        batchNo = b;
    }
    
    // Check if product is expired
    bool isExpired() {
        time_t now = time(nullptr);
        return expiryDate < now;
    }
    
    // Get days until expiry
    int daysUntilExpiry() {
        time_t now = time(nullptr);
        return difftime(expiryDate, now) / (60 * 60 * 24);
    }
};

// ========== 2. LINKED LIST FOR BATCH TRACKING ==========
struct BatchNode {
    string batchNo;
    time_t expiryDate;
    int quantity;
    BatchNode* next;
    
    BatchNode(string b, time_t e, int q) {
        batchNo = b;
        expiryDate = e;
        quantity = q;
        next = nullptr;
    }
};

class BatchLinkedList {
private:
    BatchNode* head;
    
public:
    BatchLinkedList() : head(nullptr) {}
    
    // Insert in sorted order by expiry date (Earliest first)
    void insertSorted(string batchNo, time_t expiryDate, int quantity) {
        BatchNode* newNode = new BatchNode(batchNo, expiryDate, quantity);
        
        // If list is empty or new node expires earlier than head
        if (!head || expiryDate < head->expiryDate) {
            newNode->next = head;
            head = newNode;
            return;
        }
        
        // Find the correct position
        BatchNode* current = head;
        while (current->next && current->next->expiryDate < expiryDate) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
    
    // Get earliest expiring batch
    BatchNode* getEarliestBatch() {
        return head;
    }
    
    // Remove a batch
    bool removeBatch(string batchNo) {
        if (!head) return false;
        
        if (head->batchNo == batchNo) {
            BatchNode* temp = head;
            head = head->next;
            delete temp;
            return true;
        }
        
        BatchNode* current = head;
        while (current->next && current->next->batchNo != batchNo) {
            current = current->next;
        }
        
        if (current->next) {
            BatchNode* temp = current->next;
            current->next = current->next->next;
            delete temp;
            return true;
        }
        return false;
    }
    
    // Display all batches
    void displayBatches() {
        BatchNode* current = head;
        while (current) {
            cout << "Batch: " << current->batchNo 
                 << ", Expires: " << ctime(&current->expiryDate)
                 << ", Quantity: " << current->quantity << endl;
            current = current->next;
        }
    }
    
    ~BatchLinkedList() {
        while (head) {
            BatchNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ========== 3. MIN HEAP FOR EXPIRY PRIORITY QUEUE ==========
class ExpiryMinHeap {
private:
    vector<Product> heap;
    
    int parent(int i) { return (i - 1) / 2; }
    int leftChild(int i) { return 2 * i + 1; }
    int rightChild(int i) { return 2 * i + 2; }
    
    void heapifyUp(int i) {
        while (i > 0 && heap[parent(i)].expiryDate > heap[i].expiryDate) {
            swap(heap[i], heap[parent(i)]);
            i = parent(i);
        }
    }
    
    void heapifyDown(int i) {
        int smallest = i;
        int left = leftChild(i);
        int right = rightChild(i);
        
        if (left < heap.size() && heap[left].expiryDate < heap[smallest].expiryDate)
            smallest = left;
        
        if (right < heap.size() && heap[right].expiryDate < heap[smallest].expiryDate)
            smallest = right;
        
        if (smallest != i) {
            swap(heap[i], heap[smallest]);
            heapifyDown(smallest);
        }
    }
    
public:
    void insert(Product p) {
        heap.push_back(p);
        heapifyUp(heap.size() - 1);
    }
    
    Product getEarliestExpiry() {
        if (heap.empty()) throw runtime_error("Heap is empty");
        return heap[0];
    }
    
    Product extractEarliestExpiry() {
        if (heap.empty()) throw runtime_error("Heap is empty");
        
        Product earliest = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        
        if (!heap.empty())
            heapifyDown(0);
        
        return earliest;
    }
    
    vector<Product> getExpiringInDays(int days) {
        vector<Product> result;
        time_t now = time(nullptr);
        time_t future = now + (days * 24 * 60 * 60);
        
        for (Product p : heap) {
            if (p.expiryDate <= future && !p.isExpired()) {
                result.push_back(p);
            }
        }
        return result;
    }
    
    int size() { return heap.size(); }
};

// ========== 4. HASH MAP FOR FAST PRODUCT LOOKUP ==========
class ProductHashMap {
private:
    static const int TABLE_SIZE = 100;
    vector<pair<int, Product>> table[TABLE_SIZE];
    
    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }
    
public:
    void insert(int id, Product p) {
        int index = hashFunction(id);
        table[index].push_back({id, p});
    }
    
    Product* find(int id) {
        int index = hashFunction(id);
        for (auto& pair : table[index]) {
            if (pair.first == id) {
                return &pair.second;
            }
        }
        return nullptr;
    }
    
    bool remove(int id) {
        int index = hashFunction(id);
        auto& vec = table[index];
        for (auto it = vec.begin(); it != vec.end(); ++it) {
            if (it->first == id) {
                vec.erase(it);
                return true;
            }
        }
        return false;
    }
    
    vector<Product> getAllProducts() {
        vector<Product> all;
        for (int i = 0; i < TABLE_SIZE; i++) {
            for (auto& pair : table[i]) {
                all.push_back(pair.second);
            }
        }
        return all;
    }
};

// ========== 5. STACK FOR UNDO OPERATIONS ==========
class UndoStack {
private:
    stack<string> actions;
    stack<Product> deletedProducts; // For undo delete
    
public:
    void pushAction(string action, Product p) {
        actions.push(action);
        if (action.find("DELETE") != string::npos) {
            deletedProducts.push(p);
        }
    }
    
    pair<string, Product> popAction() {
        if (actions.empty()) return {"", Product(0, "", "", 0, 0, 0, "")};
        
        string action = actions.top();
        actions.pop();
        
        Product p(0, "", "", 0, 0, 0, "");
        if (action.find("DELETE") != string::npos && !deletedProducts.empty()) {
            p = deletedProducts.top();
            deletedProducts.pop();
        }
        
        return {action, p};
    }
    
    bool isEmpty() {
        return actions.empty();
    }
};

// ========== 6. QUICK SORT IMPLEMENTATION ==========
class ProductSorter {
private:
    static int partition(vector<Product>& arr, int low, int high, string key, bool ascending) {
        Product pivot = arr[high];
        int i = low - 1;
        
        for (int j = low; j < high; j++) {
            bool condition;
            
            if (key == "expiryDate") {
                condition = ascending ? 
                    (arr[j].expiryDate < pivot.expiryDate) : 
                    (arr[j].expiryDate > pivot.expiryDate);
            } else if (key == "price") {
                condition = ascending ? 
                    (arr[j].price < pivot.price) : 
                    (arr[j].price > pivot.price);
            } else if (key == "quantity") {
                condition = ascending ? 
                    (arr[j].quantity < pivot.quantity) : 
                    (arr[j].quantity > pivot.quantity);
            } else { // name
                condition = ascending ? 
                    (arr[j].name < pivot.name) : 
                    (arr[j].name > pivot.name);
            }
            
            if (condition) {
                i++;
                swap(arr[i], arr[j]);
            }
        }
        swap(arr[i + 1], arr[high]);
        return i + 1;
    }
    
public:
    static void quickSort(vector<Product>& arr, int low, int high, string key, bool ascending) {
        if (low < high) {
            int pi = partition(arr, low, high, key, ascending);
            quickSort(arr, low, pi - 1, key, ascending);
            quickSort(arr, pi + 1, high, key, ascending);
        }
    }
    
    static void sortProducts(vector<Product>& products, string key, bool ascending) {
        if (!products.empty()) {
            quickSort(products, 0, products.size() - 1, key, ascending);
        }
    }
};

// ========== 7. BINARY SEARCH TREE FOR CATEGORY MANAGEMENT ==========
class CategoryBST {
private:
    struct CategoryNode {
        string category;
        vector<Product> products;
        CategoryNode* left;
        CategoryNode* right;
        
        CategoryNode(string cat) : category(cat), left(nullptr), right(nullptr) {}
    };
    
    CategoryNode* root;
    
    CategoryNode* insert(CategoryNode* node, string category) {
        if (!node) return new CategoryNode(category);
        
        if (category < node->category)
            node->left = insert(node->left, category);
        else if (category > node->category)
            node->right = insert(node->right, category);
        
        return node;
    }
    
    CategoryNode* search(CategoryNode* node, string category) {
        if (!node || node->category == category)
            return node;
        
        if (category < node->category)
            return search(node->left, category);
        
        return search(node->right, category);
    }
    
    void inorderTraversal(CategoryNode* node, vector<string>& result) {
        if (node) {
            inorderTraversal(node->left, result);
            result.push_back(node->category);
            inorderTraversal(node->right, result);
        }
    }
    
public:
    CategoryBST() : root(nullptr) {}
    
    void addCategory(string category) {
        root = insert(root, category);
    }
    
    void addProductToCategory(string category, Product p) {
        CategoryNode* node = search(root, category);
        if (!node) {
            addCategory(category);
            node = search(root, category);
        }
        node->products.push_back(p);
    }
    
    vector<Product> getProductsInCategory(string category) {
        CategoryNode* node = search(root, category);
        if (node) return node->products;
        return vector<Product>();
    }
    
    vector<string> getAllCategories() {
        vector<string> result;
        inorderTraversal(root, result);
        return result;
    }
};

// ========== 8. GRAPH FOR PRODUCT RECOMMENDATIONS ==========
class ProductRecommendationGraph {
private:
    unordered_map<int, vector<int>> adjacencyList; // Product ID -> Related Product IDs
    
public:
    void addRelation(int productId1, int productId2) {
        adjacencyList[productId1].push_back(productId2);
        adjacencyList[productId2].push_back(productId1);
    }
    
    vector<int> getRecommendations(int productId) {
        vector<int> recommendations;
        if (adjacencyList.find(productId) != adjacencyList.end()) {
            recommendations = adjacencyList[productId];
        }
        return recommendations;
    }
    
    // BFS to find related products within certain depth
    vector<int> getRelatedProductsBFS(int startProduct, int maxDepth) {
        vector<int> result;
        unordered_map<int, bool> visited;
        queue<pair<int, int>> q; // (productId, depth)
        
        q.push({startProduct, 0});
        visited[startProduct] = true;
        
        while (!q.empty()) {
            auto current = q.front();
            q.pop();
            
            int productId = current.first;
            int depth = current.second;
            
            if (depth > 0) result.push_back(productId);
            
            if (depth < maxDepth) {
                for (int neighbor : adjacencyList[productId]) {
                    if (!visited[neighbor]) {
                        visited[neighbor] = true;
                        q.push({neighbor, depth + 1});
                    }
                }
            }
        }
        
        return result;
    }
};

// ========== 9. DEMONSTRATION FUNCTION ==========
int main() {
    cout << "=========================================" << endl;
    cout << "DSA IMPLEMENTATIONS FOR INVENTORY SYSTEM" << endl;
    cout << "=========================================" << endl << endl;
    
    // 1. Create some products
    time_t now = time(nullptr);
    vector<Product> products;
    
    products.push_back(Product(1, "Paracetamol", "Medicine", 100, 25.99, now + (30*24*60*60), "B001"));
    products.push_back(Product(2, "Amoxicillin", "Medicine", 50, 89.99, now + (60*24*60*60), "B002"));
    products.push_back(Product(3, "Milk", "Dairy", 30, 54.50, now + (10*24*60*60), "B003"));
    products.push_back(Product(4, "Bread", "Grocery", 25, 35.00, now + (5*24*60*60), "B004"));
    
    // 2. Demonstrate Min Heap
    cout << "1. MIN HEAP - Priority Queue by Expiry:" << endl;
    ExpiryMinHeap heap;
    for (Product p : products) {
        heap.insert(p);
    }
    Product earliest = heap.getEarliestExpiry();
    cout << "   Earliest expiring product: " << earliest.name 
         << " (in " << earliest.daysUntilExpiry() << " days)" << endl << endl;
    
    // 3. Demonstrate Hash Map
    cout << "2. HASH MAP - O(1) Product Lookup:" << endl;
    ProductHashMap map;
    for (Product p : products) {
        map.insert(p.id, p);
    }
    Product* found = map.find(2);
    if (found) {
        cout << "   Found product ID 2: " << found->name << endl << endl;
    }
    
    // 4. Demonstrate Linked List
    cout << "3. LINKED LIST - Batch Tracking:" << endl;
    BatchLinkedList batches;
    batches.insertSorted("BATCH1", now + (30*24*60*60), 100);
    batches.insertSorted("BATCH2", now + (15*24*60*60), 75);
    batches.insertSorted("BATCH3", now + (45*24*60*60), 50);
    cout << "   Batches sorted by expiry (earliest first):" << endl;
    batches.displayBatches();
    cout << endl;
    
    // 5. Demonstrate Quick Sort
    cout << "4. QUICK SORT - Sorting Products:" << endl;
    cout << "   Products before sorting:" << endl;
    for (Product p : products) {
        cout << "   - " << p.name << " (₹" << p.price << ")" << endl;
    }
    
    ProductSorter::sortProducts(products, "price", true);
    
    cout << "   Products after sorting by price (ascending):" << endl;
    for (Product p : products) {
        cout << "   - " << p.name << " (₹" << p.price << ")" << endl;
    }
    cout << endl;
    
    // 6. Demonstrate Binary Search Tree
    cout << "5. BINARY SEARCH TREE - Category Management:" << endl;
    CategoryBST categories;
    categories.addCategory("Medicine");
    categories.addCategory("Dairy");
    categories.addCategory("Grocery");
    
    vector<string> allCategories = categories.getAllCategories();
    cout << "   All categories (inorder traversal): ";
    for (string cat : allCategories) {
        cout << cat << " ";
    }
    cout << endl << endl;
    
    // 7. Demonstrate Stack for Undo
    cout << "6. STACK - Undo Functionality:" << endl;
    UndoStack undoStack;
    cout << "   Pushing DELETE action for product 1" << endl;
    undoStack.pushAction("DELETE:1", products[0]);
    cout << "   Undo stack size: " << (!undoStack.isEmpty() ? "1" : "0") << " action" << endl << endl;
    
    // 8. Demonstrate Graph
    cout << "7. GRAPH - Product Recommendations:" << endl;
    ProductRecommendationGraph graph;
    graph.addRelation(1, 2); // Paracetamol related to Amoxicillin
    graph.addRelation(1, 4); // Paracetamol related to Bread
    graph.addRelation(2, 3); // Amoxicillin related to Milk
    
    vector<int> recommendations = graph.getRecommendations(1);
    cout << "   Products related to Paracetamol: ";
    for (int id : recommendations) {
        cout << id << " ";
    }
    cout << endl;
    
    cout << "\n=========================================" << endl;
    cout << "ALL DSA CONCEPTS DEMONSTRATED SUCCESSFULLY" << endl;
    cout << "=========================================" << endl;
    
    return 0;
}