#ifndef INVENTORY_H
#define INVENTORY_H

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <map>  // ADD THIS LINE

using namespace std;

// Product Structure
struct Product {
    int id;
    string name;
    string category;
    int quantity;
    double price;
    string expiryDate;
    string batchNo;
    string manufacturer;
    
    Product() {}
    
    Product(int i, string n, string c, int q, double p, string e, string b, string m) {
        id = i;
        name = n;
        category = c;
        quantity = q;
        price = p;
        expiryDate = e;
        batchNo = b;
        manufacturer = m;
    }
};

// User Structure
struct User {
    string username;
    string password;
    string role; // "admin" or "user"
};

// ========== DSA IMPLEMENTATIONS ==========

// 1. NODE FOR LINKED LIST (Batch tracking)
struct BatchNode {
    string batchNo;
    string expiryDate;
    int quantity;
    BatchNode* next;
    
    BatchNode(string b, string e, int q) {
        batchNo = b;
        expiryDate = e;
        quantity = q;
        next = nullptr;
    }
};

// 2. LINKED LIST CLASS for product batches
class BatchList {
private:
    BatchNode* head;
    
public:
    BatchList() { head = nullptr; }
    
    // Insert in sorted order by expiry date
    void insertSorted(string batchNo, string expiryDate, int quantity) {
        BatchNode* newNode = new BatchNode(batchNo, expiryDate, quantity);
        
        if (!head || expiryDate < head->expiryDate) {
            newNode->next = head;
            head = newNode;
            return;
        }
        
        BatchNode* current = head;
        while (current->next && current->next->expiryDate < expiryDate) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
    
    // Get earliest expiry batch
    BatchNode* getEarliestBatch() {
        return head;
    }
    
    // Remove a batch
    void removeBatch(string batchNo) {
        if (!head) return;
        
        if (head->batchNo == batchNo) {
            BatchNode* temp = head;
            head = head->next;
            delete temp;
            return;
        }
        
        BatchNode* current = head;
        while (current->next && current->next->batchNo != batchNo) {
            current = current->next;
        }
        
        if (current->next) {
            BatchNode* temp = current->next;
            current->next = current->next->next;
            delete temp;
        }
    }
    
    ~BatchList() {
        while (head) {
            BatchNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// 3. MIN HEAP for expiry tracking
class ExpiryHeap {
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
        if (heap.empty()) return Product();
        return heap[0];
    }
    
    vector<Product> getExpiringInDays(int days) {
        vector<Product> result;
        time_t now = time(nullptr);
        tm* today = localtime(&now);
        
        for (Product p : heap) {
            // Parse expiry date
            int year, month, day;
            sscanf(p.expiryDate.c_str(), "%d-%d-%d", &year, &month, &day);
            
            tm expiry = {0};
            expiry.tm_year = year - 1900;
            expiry.tm_mon = month - 1;
            expiry.tm_mday = day;
            
            time_t expiryTime = mktime(&expiry);
            double diff = difftime(expiryTime, now) / (60 * 60 * 24);
            
            if (diff >= 0 && diff <= days) {
                result.push_back(p);
            }
        }
        return result;
    }
    
    vector<Product> getAll() {
        return heap;
    }
};

// 4. HASH MAP for fast lookup
class HashMap {
private:
    static const int TABLE_SIZE = 100;
    vector<pair<int, Product>> table[TABLE_SIZE];
    
    int hash(int key) {
        return key % TABLE_SIZE;
    }
    
public:
    void insert(int id, Product p) {
        int index = hash(id);
        table[index].push_back({id, p});
    }
    
    Product* find(int id) {
        int index = hash(id);
        for (auto& pair : table[index]) {
            if (pair.first == id) {
                return &pair.second;
            }
        }
        return nullptr;
    }
    
    void remove(int id) {
        int index = hash(id);
        auto& vec = table[index];
        for (auto it = vec.begin(); it != vec.end(); ++it) {
            if (it->first == id) {
                vec.erase(it);
                return;
            }
        }
    }
    
    vector<Product> getAll() {
        vector<Product> result;
        for (int i = 0; i < TABLE_SIZE; i++) {
            for (auto& pair : table[i]) {
                result.push_back(pair.second);
            }
        }
        return result;
    }
};

// 5. STACK for undo operations
class ActionStack {
private:
    vector<string> stack;
    
public:
    void push(string action) {
        stack.push_back(action);
    }
    
    string pop() {
        if (stack.empty()) return "";
        string action = stack.back();
        stack.pop_back();
        return action;
    }
    
    bool isEmpty() {
        return stack.empty();
    }
};

// 6. QUICK SORT implementation
class Sorter {
public:
    static int partition(vector<Product>& arr, int low, int high, string key, bool asc) {
        Product pivot = arr[high];
        int i = low - 1;
        
        for (int j = low; j < high; j++) {
            bool condition;
            if (key == "expiryDate") {
                condition = asc ? (arr[j].expiryDate < pivot.expiryDate) : 
                                  (arr[j].expiryDate > pivot.expiryDate);
            } else if (key == "name") {
                condition = asc ? (arr[j].name < pivot.name) : 
                                  (arr[j].name > pivot.name);
            } else if (key == "price") {
                condition = asc ? (arr[j].price < pivot.price) : 
                                  (arr[j].price > pivot.price);
            } else {
                condition = asc ? (arr[j].quantity < pivot.quantity) : 
                                  (arr[j].quantity > pivot.quantity);
            }
            
            if (condition) {
                i++;
                swap(arr[i], arr[j]);
            }
        }
        swap(arr[i + 1], arr[high]);
        return i + 1;
    }
    
    static void quickSort(vector<Product>& arr, int low, int high, string key, bool asc) {
        if (low < high) {
            int pi = partition(arr, low, high, key, asc);
            quickSort(arr, low, pi - 1, key, asc);
            quickSort(arr, pi + 1, high, key, asc);
        }
    }
};

// 7. MAIN INVENTORY MANAGER CLASS
class InventoryManager {
private:
    HashMap productMap;
    ExpiryHeap expiryHeap;
    ActionStack actionStack;
    vector<Product> allProducts;
    int nextId;
    bool recordAction;  // ADD THIS LINE
    
    string getCurrentDate() {
        time_t now = time(nullptr);
        tm* ltm = localtime(&now);
        char buffer[11];
        sprintf(buffer, "%d-%02d-%02d", 1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday);
        return string(buffer);
    }
    
public:
    InventoryManager() {
        nextId = 1;
        recordAction = true;  // ADD THIS LINE
        loadFromFile();
    }
    
    void loadFromFile() {
        ifstream file("../data/products.txt");
        if (!file.is_open()) return;
        
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string token;
            vector<string> tokens;
            
            while (getline(ss, token, '|')) {
                tokens.push_back(token);
            }
            
            if (tokens.size() >= 8) {
                Product p(
                    stoi(tokens[0]),
                    tokens[1],
                    tokens[2],
                    stoi(tokens[3]),
                    stod(tokens[4]),
                    tokens[5],
                    tokens[6],
                    tokens[7]
                );
                addProduct(p, false);
                if (p.id >= nextId) nextId = p.id + 1;
            }
        }
        file.close();
    }
    
    void saveToFile() {
        ofstream file("../data/products.txt");
        vector<Product> all = getAllProducts();
        
        for (Product p : all) {
            file << p.id << "|" 
                 << p.name << "|"
                 << p.category << "|"
                 << p.quantity << "|"
                 << p.price << "|"
                 << p.expiryDate << "|"
                 << p.batchNo << "|"
                 << p.manufacturer << endl;
        }
        file.close();
    }
    
    int addProduct(Product p, bool record = true) {  // FIXED: added parameter name
        if (p.id == 0) {
            p.id = nextId++;
        }
        
        productMap.insert(p.id, p);
        expiryHeap.insert(p);
        allProducts.push_back(p);
        
        if (record) {  // FIXED: using parameter name
            actionStack.push("ADD:" + to_string(p.id));
            saveToFile();
        }
        
        return p.id;
    }
    
    bool deleteProduct(int id) {
        Product* p = productMap.find(id);
        if (p) {
            if (recordAction) {
                actionStack.push("DELETE:" + to_string(id));
            }
            
            productMap.remove(id);
            
            // Remove from allProducts
            auto it = find_if(allProducts.begin(), allProducts.end(), 
                              [id](Product& p) { return p.id == id; });
            if (it != allProducts.end()) {
                allProducts.erase(it);
            }
            
            // Rebuild heap
            expiryHeap = ExpiryHeap();
            for (Product& prod : allProducts) {
                expiryHeap.insert(prod);
            }
            
            saveToFile();
            return true;
        }
        return false;
    }
    
    bool undo() {
        if (actionStack.isEmpty()) return false;
        
        string action = actionStack.pop();
        if (action.substr(0, 3) == "ADD") {
            int id = stoi(action.substr(4));
            deleteProduct(id);
        } else if (action.substr(0, 6) == "DELETE") {
            // Undo delete would need product data - simplified version
            // In real app, you'd store the full product
        }
        return true;
    }
    
    vector<Product> getAllProducts() {
        return productMap.getAll();
    }
    
    vector<Product> getExpiringInDays(int days) {
        return expiryHeap.getExpiringInDays(days);
    }
    
    Product* findProduct(int id) {
        return productMap.find(id);
    }
    
    vector<Product> searchProducts(string query) {
        vector<Product> result;
        for (Product p : allProducts) {
            if (p.name.find(query) != string::npos ||
                p.batchNo.find(query) != string::npos ||
                p.manufacturer.find(query) != string::npos) {
                result.push_back(p);
            }
        }
        return result;
    }
    
    vector<Product> getProductsByCategory(string category) {
        vector<Product> result;
        for (Product p : allProducts) {
            if (p.category == category) {
                result.push_back(p);
            }
        }
        return result;
    }
    
    void sortProducts(string key, bool asc) {
        Sorter::quickSort(allProducts, 0, allProducts.size() - 1, key, asc);
    }
    
    map<string, int> getStatistics() {
        map<string, int> stats;
        string today = getCurrentDate();
        
        stats["total"] = allProducts.size();
        stats["expired"] = 0;
        stats["expiringSoon"] = 0;
        stats["fresh"] = 0;
        
        for (Product p : allProducts) {
            if (p.expiryDate < today) {
                stats["expired"]++;
            } else {
                // Check if expiring within 30 days
                time_t now = time(nullptr);
                
                int year, month, day;
                sscanf(p.expiryDate.c_str(), "%d-%d-%d", &year, &month, &day);
                
                tm expiry = {0};
                expiry.tm_year = year - 1900;
                expiry.tm_mon = month - 1;
                expiry.tm_mday = day;
                
                time_t expiryTime = mktime(&expiry);
                double diff = difftime(expiryTime, now) / (60 * 60 * 24);
                
                if (diff <= 30) {
                    stats["expiringSoon"]++;
                } else {
                    stats["fresh"]++;
                }
            }
        }
        
        return stats;
    }
};

// ========== USER AUTHENTICATION ==========

vector<User> users = {
    {"admin", "admin123", "admin"},
    {"user", "user123", "user"}
};

bool authenticate(string username, string password, string& role) {
    for (User u : users) {
        if (u.username == username && u.password == password) {
            role = u.role;
            return true;
        }
    }
    return false;
}

#endif