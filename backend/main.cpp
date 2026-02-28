#include "inventory.h"
#include <iostream>
#include <string>
#include <map>  // ADD THIS LINE
#include <cstring>  // ADD THIS LINE
#include <cstdlib>  // ADD THIS LINE

using namespace std;

// Global inventory manager
InventoryManager inventory;

// Function to send HTTP response
void sendResponse(string content, string contentType = "text/html") {
    cout << "HTTP/1.1 200 OK\r\n";
    cout << "Content-Type: " << contentType << "\r\n";
    cout << "Access-Control-Allow-Origin: *\r\n";
    cout << "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n";
    cout << "Access-Control-Allow-Headers: Content-Type\r\n";
    cout << "Content-Length: " << content.length() << "\r\n";
    cout << "\r\n";
    cout << content;
}

// Function to parse query string
map<string, string> parseQueryString(string query) {
    map<string, string> params;
    stringstream ss(query);
    string pair;
    
    while (getline(ss, pair, '&')) {
        size_t eq = pair.find('=');
        if (eq != string::npos) {
            string key = pair.substr(0, eq);
            string value = pair.substr(eq + 1);
            params[key] = value;
        }
    }
    return params;
}

// Generate JSON response for products
string productsToJson(vector<Product> products) {
    string json = "[";
    for (size_t i = 0; i < products.size(); i++) {
        Product p = products[i];
        json += "{";
        json += "\"id\":" + to_string(p.id) + ",";
        json += "\"name\":\"" + p.name + "\",";
        json += "\"category\":\"" + p.category + "\",";
        json += "\"quantity\":" + to_string(p.quantity) + ",";
        json += "\"price\":" + to_string(p.price) + ",";
        json += "\"expiryDate\":\"" + p.expiryDate + "\",";
        json += "\"batchNo\":\"" + p.batchNo + "\",";
        json += "\"manufacturer\":\"" + p.manufacturer + "\"";
        json += "}";
        if (i < products.size() - 1) json += ",";
    }
    json += "]";
    return json;
}

int main() {
    // For CGI, we need to get environment variables
    char* query_string = getenv("QUERY_STRING");
    string queryString = query_string ? query_string : "";
    
    char* request_method = getenv("REQUEST_METHOD");
    string requestMethod = request_method ? request_method : "";
    
    char* content_length_str = getenv("CONTENT_LENGTH");
    string contentLength = content_length_str ? content_length_str : "";
    
    // Parse POST data if any
    string postData;
    if (requestMethod == "POST" && !contentLength.empty()) {
        int len = stoi(contentLength);
        char* buffer = new char[len + 1];
        cin.read(buffer, len);
        buffer[len] = '\0';
        postData = buffer;
        delete[] buffer;
    }
    
    // Parse parameters
    map<string, string> params;
    if (requestMethod == "GET") {
        params = parseQueryString(queryString);
    } else if (requestMethod == "POST") {
        params = parseQueryString(postData);
    }
    
    // Handle different actions
    string action = params["action"];
    
    if (action == "login") {
        string username = params["username"];
        string password = params["password"];
        string role;
        
        if (authenticate(username, password, role)) {
            sendResponse("{\"success\":true,\"role\":\"" + role + "\"}");
        } else {
            sendResponse("{\"success\":false,\"message\":\"Invalid credentials\"}");
        }
    }
    else if (action == "getProducts") {
        vector<Product> products = inventory.getAllProducts();
        sendResponse(productsToJson(products), "application/json");
    }
    else if (action == "getExpiringSoon") {
        int days = params.count("days") ? stoi(params["days"]) : 30;
        vector<Product> products = inventory.getExpiringInDays(days);
        sendResponse(productsToJson(products), "application/json");
    }
    else if (action == "search") {
        string query = params["query"];
        vector<Product> products = inventory.searchProducts(query);
        sendResponse(productsToJson(products), "application/json");
    }
    else if (action == "addProduct") {
        // Check if user is admin (simplified)
        string username = params["username"];
        string password = params["password"];
        string role;
        
        if (!authenticate(username, password, role) || role != "admin") {
            sendResponse("{\"success\":false,\"message\":\"Unauthorized\"}");
            return 0;
        }
        
        Product p(
            0, // id will be auto-assigned
            params["name"],
            params["category"],
            stoi(params["quantity"]),
            stod(params["price"]),
            params["expiryDate"],
            params["batchNo"],
            params["manufacturer"]
        );
        
        int id = inventory.addProduct(p, true);  // FIXED: added true parameter
        sendResponse("{\"success\":true,\"id\":" + to_string(id) + "}");
    }
    else if (action == "deleteProduct") {
        // Check if user is admin
        string username = params["username"];
        string password = params["password"];
        string role;
        
        if (!authenticate(username, password, role) || role != "admin") {
            sendResponse("{\"success\":false,\"message\":\"Unauthorized\"}");
            return 0;
        }
        
        int id = stoi(params["id"]);
        bool success = inventory.deleteProduct(id);
        sendResponse("{\"success\":" + string(success ? "true" : "false") + "}");
    }
    else if (action == "getStatistics") {
        map<string, int> stats = inventory.getStatistics();  // FIXED: added return type
        string json = "{";
        json += "\"total\":" + to_string(stats["total"]) + ",";
        json += "\"expired\":" + to_string(stats["expired"]) + ",";
        json += "\"expiringSoon\":" + to_string(stats["expiringSoon"]) + ",";
        json += "\"fresh\":" + to_string(stats["fresh"]);
        json += "}";
        sendResponse(json, "application/json");
    }
    else if (action == "undo") {
        string username = params["username"];
        string password = params["password"];
        string role;
        
        if (!authenticate(username, password, role) || role != "admin") {
            sendResponse("{\"success\":false,\"message\":\"Unauthorized\"}");
            return 0;
        }
        
        bool success = inventory.undo();
        sendResponse("{\"success\":" + string(success ? "true" : "false") + "}");
    }
    else {
        // For testing without a web server, just return a simple message
        sendResponse("<html><body><h1>Inventory Manager API</h1><p>Server is running. Use action parameter.</p></body></html>");
    }
    
    return 0;
}