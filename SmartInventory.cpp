#include <iostream>
#include <iomanip>
#include <string>
#include <stack>
#include <map>

using namespace std;

struct Product {
    int id;
    string name;
    int quantity;
    double price;
};

struct Action {
    string type;       // "ADD" or "DELETE"
    Product product;
};

class SmartInventory {
private:
    map<int, Product> inventory;
    stack<Action> undoStack;
    stack<Action> redoStack;

    void clearRedoStack() {
        while (!redoStack.empty()) {
            redoStack.pop();
        }
    }

public:
    // Add a product. Duplicate IDs and invalid values are rejected.
    void addProduct(int id, const string& name, int qty, double price) {
        if (inventory.find(id) != inventory.end()) {
            cout << "--> Product ID already exists!\n";
            return;
        }
        if (id <= 0 || name.empty() || qty < 0 || price < 0) {
            cout << "--> Invalid product data!\n";
            return;
        }

        Product p = {id, name, qty, price};
        inventory[id] = p;
        undoStack.push({"ADD", p});
        clearRedoStack();

        cout << "--> Added Product: " << name << " successfully.\n";
    }

    // Delete a product by its ID.
    void deleteProduct(int id) {
        auto it = inventory.find(id);
        if (it == inventory.end()) {
            cout << "--> Product not found!\n";
            return;
        }

        Product p = it->second;
        inventory.erase(it);
        undoStack.push({"DELETE", p});
        clearRedoStack();

        cout << "--> Deleted Product ID: " << id << " successfully.\n";
    }

    // Display all products in ascending ID order.
    void displayInventory() const {
        cout << "\n--- Current Inventory ---\n";
        if (inventory.empty()) {
            cout << "Inventory is empty.\n";
        }

        for (const auto& entry : inventory) {
            const Product& p = entry.second;
            cout << "ID: " << p.id
                 << " | Name: " << p.name
                 << " | Qty: " << p.quantity
                 << " | Price: " << fixed << setprecision(2) << p.price
                 << "\n";
        }
        cout << "-------------------------\n\n";
    }

    // Undo the most recent successful ADD or DELETE operation.
    void undo() {
        if (undoStack.empty()) {
            cout << "--> Nothing to Undo!\n";
            return;
        }

        Action action = undoStack.top();
        undoStack.pop();

        if (action.type == "ADD") {
            inventory.erase(action.product.id);
            cout << "--> Undo: Removed product " << action.product.name << "\n";
        } else if (action.type == "DELETE") {
            inventory[action.product.id] = action.product;
            cout << "--> Undo: Restored product " << action.product.name << "\n";
        }

        redoStack.push(action);
    }

    // Redo the most recently undone operation.
    void redo() {
        if (redoStack.empty()) {
            cout << "--> Nothing to Redo!\n";
            return;
        }

        Action action = redoStack.top();
        redoStack.pop();

        if (action.type == "ADD") {
            inventory[action.product.id] = action.product;
            cout << "--> Redo: Added product " << action.product.name << "\n";
        } else if (action.type == "DELETE") {
            inventory.erase(action.product.id);
            cout << "--> Redo: Deleted product " << action.product.name << "\n";
        }

        undoStack.push(action);
    }
};

int main() {
    SmartInventory store;

    cout << "=== SMART INVENTORY MANAGEMENT SYSTEM ===\n\n";

    cout << "[1] Add products\n";
    store.addProduct(1, "Laptop", 10, 15000.0);
    store.addProduct(2, "Mouse", 50, 300.0);

    cout << "\n[2] Display inventory\n";
    store.displayInventory();

    cout << "[3] Delete Mouse\n";
    store.deleteProduct(2);
    store.displayInventory();

    cout << "[4] Undo deletion\n";
    store.undo();
    store.displayInventory();

    cout << "[5] Redo deletion\n";
    store.redo();
    store.displayInventory();

    cout << "[6] Exceptional case: delete missing ID\n";
    store.deleteProduct(99);

    cout << "\n=== END OF DEMONSTRATION ===\n";
    return 0;
}
