#define _CRT_SECURE_NO_WARNINGS 

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <sstream>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <stdexcept>
#include <algorithm>

using namespace std;


string generateId(const string& prefix, int counter) {
    return prefix + to_string(counter);
}

vector<string> readFile(const string& filename) {
    vector<string> lines;
    ifstream file(filename);
    string line;
    if (file.is_open()) {
        while (getline(file, line)) {
            if (!line.empty()) {
                lines.push_back(line);
            }
        }
    }
    return lines;
}


enum Role { ADMIN, USER };
enum TransactionType { INCOME, EXPENSE };
enum OrderStatus { PENDING, PAID, CANCELLED, PREPARING, READY };
const string USER_FILE = "users.txt";
const string MENU_FILE = "menu.txt";
const string STOCK_FILE = "stock.txt";
const string RECIPE_FILE = "recipes.txt";
const string ORDER_FILE = "orders.txt";
const string BUDGET_FILE = "budget.txt";
const string CURRENT_BUDGET_FILE = "current_budget.txt";


class Budget {
private:
    string id;
    time_t date;
    TransactionType type;
    double amount;
    string description;

public:
    Budget(const string& id, TransactionType type, double amount, const string& desc)
        : id(id), type(type), amount(amount), description(desc)
    {
        date = time(nullptr);
    }

    Budget(const string& id, time_t date, TransactionType type, double amount, const string& desc) : id(id), date(date), type(type), amount(amount), description(desc) {}

    string toFileString() const {
        return id + "|" + to_string(date) + "|" + (type == INCOME ? "INCOME" : "EXPENSE") + "|" + to_string(amount) + "|" + description;
    }

    double getAmount() const
    {
        return amount;
    }
    TransactionType getType() const
    {
        return type;
    }
    string getDateString() const {
        char buf[80];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&date));
        return buf;
    }
};

class Ingredient {
private:
    string id;
    string name;
    double unit_price;
    double current_stock;
    string unit_of_measure;

public:
    Ingredient(const string& id, const string& name, double price, double stock, const string& uom) : id(id), name(name), unit_price(price), current_stock(stock), unit_of_measure(uom) {}

    Ingredient(const string& id, const string& name, double price, double stock, const string& uom, bool active) : id(id), name(name), unit_price(price), current_stock(stock), unit_of_measure(uom) {}

    string toFileString() const {
        return id + "|" + name + "|" + to_string(unit_price) + "|" + to_string(current_stock) + "|" + unit_of_measure;
    }

    string getId() const 
    { 
        return id;
    }
    string getName() const 
    {
        return name;
    }
    double getCurrentStock() const
    {
        return current_stock; 
    }
    double getUnitPrice() const 
    {
        return unit_price; 
    } 

    double increaseStock(double amount) {
        current_stock += amount;
        return amount * unit_price;
    }

    bool decreaseStock(double amount) {
        if (current_stock >= amount) {
            current_stock -= amount;
            return true;
        }
        return false;
    }
};

class Food {
private:
    string id;
    string name;
    double price;
    string description;
    bool active_status;

public:
    Food(string id, const string name, double price, string description) {
        setId(id);
        setName(name);
        setPrice(price);
        setActiveStatus(true);
        setDescription(description);
    }

    Food(string id, const string name, double price, string description, bool status) {
        this->id = id; this->name = name; this->price = price; this->description = description; this->active_status = status;
    }

    string toFileString() const {
        return id + "|" + name + "|" + to_string(price) + "|" + description + "|" + to_string(active_status);
    }

    string getId() const 
    {
        return id;
    }
    string getName() const 
    {
        return name;
    }
    double getPrice() const 
    {
        return price;
    }
    string getDescription() const 
    {
        return description;
    } 
    bool getActiveStatus() const 
    {
        return active_status;
    }
    void setActiveStatus(bool status) 
    {
        active_status = status;
    }
    void setPrice(double price) {
        if (price > 0) this->price = price;
        else throw string("Error: Price can't be negative!");
    }
    void setId(string id) {
        if (id.size() >= 3) this->id = id;
        else throw string("Error: ID must consist of at least three characters!");
    }
    void setName(string name) {
        if (name.size() > 2) this->name = name;
        else throw string("Error: It's not as full as the text!");
    }
    void setDescription(string description) {
        if (description.size() > 10) this->description = description;
        else throw string("Error: Description is too short!");
    }
};

class User {
private:
    string id;
    string name;
    string email;
    string password_hash;
    Role role;

public:
    User(const string& id, const string& name, const string& email, const string& pass, Role role) : id(id), name(name), email(email), password_hash(pass), role(role) {}

    User(const string& id, const string& name, const string& email, const string& pass, const string& role_str) : id(id), name(name), email(email), password_hash(pass) {
        role = (role_str == "ADMIN") ? ADMIN : USER;
    }

    string toFileString() const {
        return id + "|" + name + "|" + email + "|" + password_hash + "|" + (role == ADMIN ? "ADMIN" : "USER");
    }

    string getId() const 
    {
        return id;
    }
    string getEmail() const 
    {
        return email;
    }
    bool isAdmin() const 
    {
        return role == ADMIN;
    }
    bool checkPassword(const string& password) const 
    {
        return password_hash == password;
    }
};

class Recipe {
private:
    string food_id;
    string ingredient_id;
    double required_amount;

public:
    Recipe(const string& fid, const string& iid, double amount) : food_id(fid), ingredient_id(iid), required_amount(amount) {}

    string toFileString() const {
        return food_id + "|" + ingredient_id + "|" + to_string(required_amount);
    }

    string getFoodId() const 
    {
        return food_id;
    }
    string getIngredientId() const 
    {
        return ingredient_id;
    }
    double getRequiredAmount() const 
    {
        return required_amount;
    }
};

class OrderDetail {
private:
    string food_id;
    double quantity;
    double current_price;

public:
    OrderDetail(const string& fid, double q, double p) : food_id(fid), quantity(q), current_price(p) {}

    string toFileString() const {
        return food_id + ";" + to_string(quantity) + ";" + to_string(current_price);
    }

    string getFoodId() const 
    {
        return food_id;
    }
    double getQuantity() const 
    {
        return quantity;
    }
    double getSubtotal() const 
    {
        return quantity * current_price;
    }
};

class Order {
private:
    string id;
    string user_id;
    double total_amount;
    OrderStatus status;
    time_t order_date;
    time_t ready_date;
    vector<OrderDetail> details;

public:
    Order(const string& id, const string& uid) : id(id), user_id(uid), total_amount(0.0), status(PENDING) {
        order_date = time(nullptr);
        ready_date = 0;
    }

    Order(const string& id, const string& uid, double total, const string& status_str, time_t o_date, time_t r_date, const vector<OrderDetail>& dets) : id(id), user_id(uid), total_amount(total), order_date(o_date), ready_date(r_date), details(dets) {
        if (status_str == "PENDING") status = PENDING;
        else if (status_str == "PAID") status = PAID;
        else if (status_str == "PREPARING") status = PREPARING;
        else if (status_str == "READY") status = READY;
        else status = CANCELLED;
    }

    string toFileString() const {
        string dets_str;
        for (const auto& det : details) {
            dets_str += det.toFileString() + "#";
        }
        if (!dets_str.empty()) dets_str.pop_back();

        string status_str = (status == PENDING) ? "PENDING" : (status == PAID ? "PAID" : (status == PREPARING ? "PREPARING" : (status == READY ? "READY" : "CANCELLED")));

        return id + "|" + user_id + "|" + to_string(total_amount) + "|" + status_str + "|" + to_string(order_date) + "|" + to_string(ready_date) + "|" + dets_str;
    }

    string getId() const 
    {
        return id;
    }
    string getUserId() const 
    {
        return user_id;
    }
    double getTotalAmount() const 
    {
        return total_amount;
    }
    OrderStatus getStatus() const 
    {
        return status;
    }
    const vector<OrderDetail>& getDetails() const 
    {
        return details;
    } 
    void setStatus(OrderStatus s) 
    {
        status = s;
    }
    void setReadyDate(time_t t) 
    {
        ready_date = t;
    }

    void addDetail(const OrderDetail& detail) {
        details.push_back(detail);
        total_amount += detail.getSubtotal();
    }

    string getOrderDateString() const {
        char buf[80];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&order_date));
        return buf;
    }

    string getReadyDateString() const {
        if (ready_date == 0) return "N/A";
        char buf[80];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&ready_date));
        return buf;
    }
};


class SystemManager {
private:
    map<string, User> users;
    map<string, Ingredient> stock;
    map<string, Food> menu;
    vector<Recipe> recipes;
    vector<Order> orders;
    vector<Budget> budget_log;
    double current_budget;
    int order_counter = 0;
    int budget_counter = 0;


    void saveAllData() {
        ofstream budget_out(BUDGET_FILE);
        for (const auto& log : budget_log) budget_out << log.toFileString() << endl;

        ofstream stock_out(STOCK_FILE);
        for (auto& pair : stock) stock_out << pair.second.toFileString() << endl;

        ofstream order_out(ORDER_FILE);
        for (const auto& order : orders) order_out << order.toFileString() << endl;

        ofstream budget_val_out(CURRENT_BUDGET_FILE);
        budget_val_out << fixed << setprecision(2) << current_budget << endl;
    }

    void loadAllData() {
        vector<string> budget_val_lines = readFile(CURRENT_BUDGET_FILE);
        current_budget = (!budget_val_lines.empty()) ? stod(budget_val_lines[0]) : 10000.0;

        vector<string> user_lines = readFile(USER_FILE);
        if (user_lines.empty()) {
            users.emplace("U1", User("U1", "Admin User", "admin@r.az", "adminpass", ADMIN));

        }
        else {
            for (const string& line : user_lines) {

                stringstream ss(line);

                string segment;

                vector<string> parts;

                while (getline(ss, segment, '|')) parts.push_back(segment);
                if (parts.size() == 5) users.emplace(parts[0], User(parts[0], parts[1], parts[2], parts[3], parts[4]));
            }
        }

        if (readFile(MENU_FILE).empty()) {
            menu.emplace("PZ01", Food("PZ01", "Pizza Margherita", 12.0, "Classic Italian pizza with fresh basil and mozzarella."));
            stock.emplace("ING101", Ingredient("ING101", "Cheese", 8.0, 50.0, "kg"));
            recipes.emplace_back("PZ01", "ING101", 0.200);
        }
        else {
        }

        order_counter = orders.size();
        budget_counter = budget_log.size();
    }

    void updateMenuStatus() {
        for (auto& pair : menu) {
            Food& food = pair.second;
            bool is_available = true;

            for (const auto& recipe : recipes) {
                if (recipe.getFoodId() == food.getId()) {
                    string ing_id = recipe.getIngredientId();
                    double required_amount = recipe.getRequiredAmount();

                    if (stock.count(ing_id) == 0 || stock.at(ing_id).getCurrentStock() < required_amount) {
                        is_available = false;
                        break;
                    }
                }
            }
            if (food.getActiveStatus() != is_available) {
                food.setActiveStatus(is_available);
                cout << "[AUTO-LOG] Food '" << food.getName() << "' status set to: " << (is_available ? "Active" : "Inactive") << endl;
            }
        }
    }

public:
    SystemManager() {
        loadAllData();
        updateMenuStatus();
    }


    User* login(const string& email, const string& password) {
        for (auto& pair : users) {
            if (pair.second.getEmail() == email && pair.second.checkPassword(password)) {
                return &pair.second;
            }
        }
        return nullptr;
    }

    bool signup(const string& name, const string& email, const string& password) {
        for (auto& pair : users) {
            if (pair.second.getEmail() == email) {
                return false;
            }
        }
        string new_id = "U" + to_string(users.size() + 1);
        users.emplace(new_id, User(new_id, name, email, password, USER));

        ofstream user_out(USER_FILE, ios::app);
        if (user_out.is_open()) {
            user_out << users.at(new_id).toFileString() << endl;
            return true;
        }
        return false;
    }


    void increaseStock(const string& ing_id, double amount) {
        try {
            if (stock.count(ing_id) == 0) throw runtime_error("Ingredient not found.");

            double expense_cost = stock.at(ing_id).getUnitPrice() * amount;
            if (current_budget < expense_cost) throw runtime_error("Insufficient budget for this purchase.");

            current_budget -= expense_cost;
            stock.at(ing_id).increaseStock(amount);

            string bud_id = generateId("BUD", ++budget_counter);
            budget_log.emplace_back(bud_id, EXPENSE, expense_cost, "Stock purchase: " + stock.at(ing_id).getName());

            cout << "[ADMIN] Stock updated. Expense: " << fixed << setprecision(2) << expense_cost << " AZN. Remaining Budget: " << current_budget << " AZN." << endl;
            updateMenuStatus();
            saveAllData();

        }
        catch (const runtime_error& e) {
            cout << "[ERROR] Budget/Stock operation failed: " << e.what() << endl;
        }
        catch (const exception& e) {
            cout << "[FATAL ERROR] An unexpected error occurred: " << e.what() << endl;
        }
    }

    void addNewFood(const string& id, const string& name, double price, const string& desc, const string& ing_id, double required_amount) {
        try {
            if (menu.count(id)) throw runtime_error("Food ID already exists.");
            if (stock.count(ing_id) == 0) throw runtime_error("Initial ingredient not found. Please add it first.");

            menu.emplace(id, Food(id, name, price, desc));
            recipes.emplace_back(id, ing_id, required_amount);

            ofstream menu_out(MENU_FILE, ios::app); menu_out << menu.at(id).toFileString() << endl;
            ofstream recipe_out(RECIPE_FILE, ios::app); recipe_out << recipes.back().toFileString() << endl;

            cout << "[ADMIN] New food '" << name << "' added with basic recipe." << endl;
            updateMenuStatus();
        }
        catch (const runtime_error& e) {
            cout << "[ERROR] Add Food operation failed: " << e.what() << endl;
        }
    }

    void showStatistics() {
        double total_income = 0.0;
        double total_expense = 0.0;
        for (const auto& log : budget_log) {
            if (log.getType() == INCOME) total_income += log.getAmount();
            else total_expense += log.getAmount();
        }
        cout << "\n*** RESTAURANT STATISTICS ***" << endl;
        cout << "Current Budget: " << fixed << setprecision(2) << current_budget << " AZN" << endl;
        cout << "Total Income: " << fixed << setprecision(2) << total_income << " AZN" << endl;
        cout << "Total Expense: " << fixed << setprecision(2) << total_expense << " AZN" << endl;

        cout << "\n*** STOCK STATUS ***" << endl;
        for (auto& pair : stock) {
            cout << pair.second.getName() << " (" << pair.first << "): " << fixed << setprecision(2) << pair.second.getCurrentStock() << " " << "kg" << endl;
        }
    }



    void showMenu() { 
        cout << "\n*** ACTIVE MENU ***" << endl;
        for (const auto& pair : menu) {
            if (pair.second.getActiveStatus()) {
                cout << pair.second.getId() << " - " << pair.second.getName()
                    << " (" << fixed << setprecision(2) << pair.second.getPrice() << " AZN) - "
                    << pair.second.getDescription() << endl;
            }
        }
    }

    Order* createOrder(const string& user_id, const string& food_id) {
        try {
            if (menu.count(food_id) == 0 || !menu.at(food_id).getActiveStatus()) throw runtime_error("Selected food is currently unavailable.");

            string new_id = generateId("ORD", ++order_counter);
            orders.emplace_back(new_id, user_id);
            Order& new_order = orders.back();

            OrderDetail detail(food_id, 1.0, menu.at(food_id).getPrice());
            new_order.addDetail(detail);

            cout << "[USER] Order created. ID: " << new_id << ". Total: " << fixed << setprecision(2) << new_order.getTotalAmount() << " AZN" << endl;
            return &new_order;

        }
        catch (const runtime_error& e) {
            cout << "[ERROR] Order creation failed: " << e.what() << endl;
            return nullptr;
        }
    }

    bool finalizeOrderPayment(const string& order_id) {
        try {
            auto it = find_if(orders.begin(), orders.end(), [&order_id](const Order& o) { return o.getId() == order_id; });
            if (it == orders.end() || it->getStatus() != PENDING) throw runtime_error("Order not found or already processed.");
            Order& order = *it;

            map<string, double> required_ingredients;
            for (const auto& detail : order.getDetails()) {
                for (const auto& recipe : recipes) {
                    if (recipe.getFoodId() == detail.getFoodId()) {
                        required_ingredients[recipe.getIngredientId()] += recipe.getRequiredAmount() * detail.getQuantity();
                    }
                }
            }

            bool all_stock_available = true;
            map<string, double> withdrawn_stock;

            for (map<string, double>::iterator req_it = required_ingredients.begin(); req_it != required_ingredients.end(); ++req_it) {
                string id = req_it->first; double amount = req_it->second;
                if (stock.count(id) == 0 || stock.at(id).getCurrentStock() < amount) {
                    all_stock_available = false;
                    break;
                }
                withdrawn_stock[id] = amount;
            }

            if (!all_stock_available) throw runtime_error("Insufficient stock to fulfill the order.");

            for (map<string, double>::iterator stock_it = withdrawn_stock.begin(); stock_it != withdrawn_stock.end(); ++stock_it) {
                stock.at(stock_it->first).decreaseStock(stock_it->second);
            }

            current_budget += order.getTotalAmount();
            string bud_id = generateId("BUD", ++budget_counter);
            budget_log.emplace_back(bud_id, INCOME, order.getTotalAmount(), "Order Sale #" + order_id);

            order.setStatus(PREPARING);
            order.setReadyDate(time(nullptr) + 60 * 15); 

            cout << "[PAYMENT SUCCESS] Order #" << order_id << " paid. Income added." << endl;
            cout << "Order will be READY around: " << order.getReadyDateString() << endl;

            updateMenuStatus();
            saveAllData();
            return true;

        }
        catch (const runtime_error& e) {
            cout << "[ERROR] Payment failed: " << e.what() << endl;
            return false;
        }
    }

    void showUserHistory(const string& user_id) {
        cout << "\n*** ORDER HISTORY for User " << user_id << " ***" << endl;
        bool found = false;
        for (const auto& order : orders) {
            if (order.getUserId() == user_id) {
                found = true;
                string status_str;
                if (order.getStatus() == PREPARING) status_str = "PREPARING (Ready around: " + order.getReadyDateString() + ")";
                else if (order.getStatus() == PAID) status_str = "PAID";
                else status_str = "PENDING/CANCELLED";

                cout << "ID: " << order.getId()
                    << ", Ordered: " << order.getOrderDateString()
                    << ", Total: " << fixed << setprecision(2) << order.getTotalAmount()
                    << ", Status: " << status_str << endl;
            }
        }
        if (!found) cout << "No order history found." << endl;
    }
};


void adminMenu(SystemManager& manager) {
    int choice;
    do {
        cout << "\n--- ADMIN PANEL ---" << endl;
        cout << "1. Add New Food/Recipe" << endl;
        cout << "2. Increase Stock" << endl;
        cout << "3. Show Statistics/Stock" << endl;
        cout << "0. Logout" << endl;
        cout << "Enter choice: ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); choice = -1; continue; }
        cin.ignore(10000, '\n');

        try {
            if (choice == 1) {
                string id, name, desc, ing_id; double price, amount;
                cout << "Food ID (e.g., PIZ01): "; getline(cin, id);
                cout << "Food Name: "; getline(cin, name);
                cout << "Price: "; if (!(cin >> price)) throw runtime_error("Invalid price."); cin.ignore();
                cout << "Description: "; getline(cin, desc);
                cout << "Main Ingredient ID (e.g., ING101): "; getline(cin, ing_id);
                cout << "Required Amount (kg/unit): "; if (!(cin >> amount)) throw runtime_error("Invalid amount."); cin.ignore();
                manager.addNewFood(id, name, price, desc, ing_id, amount);
            }
            else if (choice == 2) {
                string ing_id; double amount;
                cout << "Ingredient ID (e.g., ING101): "; getline(cin, ing_id);
                cout << "Amount to add (kg/unit): "; if (!(cin >> amount)) throw runtime_error("Invalid amount."); cin.ignore();
                manager.increaseStock(ing_id, amount);
            }
            else if (choice == 3) {
                manager.showStatistics();
            }
            else if (choice == 0) {
                cout << "Logging out." << endl;
            }
            else {
                cout << "Invalid choice." << endl;
            }
        }
        catch (const runtime_error& e) {
            cout << "[INPUT ERROR] " << e.what() << endl;
            cin.clear(); cin.ignore(10000, '\n');
        }

    } while (choice != 0);
}

void userMenu(SystemManager& manager, const string& user_id) {
    int choice;
    string food_id, order_id;
    Order* current_order = nullptr;

    do {
        cout << "\n--- USER PANEL ---" << endl;
        cout << "1. Show Menu" << endl;
        cout << "2. Create Order" << endl;
        cout << "3. Pay for Order" << endl;
        cout << "4. Show Order History" << endl;
        cout << "0. Logout" << endl;
        cout << "Enter choice: ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); choice = -1; continue; }
        cin.ignore(10000, '\n');

        if (choice == 1) {
            manager.showMenu();
        }
        else if (choice == 2) {
            manager.showMenu();
            cout << "Enter Food ID to order: "; getline(cin, food_id);
            current_order = manager.createOrder(user_id, food_id);
        }
        else if (choice == 3) {
            if (!current_order) {
                cout << "Enter Order ID to pay: "; getline(cin, order_id);
            }
            else {
                order_id = current_order->getId();
                current_order = nullptr;
            }
            if (!order_id.empty()) {
                manager.finalizeOrderPayment(order_id);
                order_id = "";
            }
            else {
                cout << "[INFO] No order created yet." << endl;
            }
        }
        else if (choice == 4) {
            manager.showUserHistory(user_id);
        }
        else if (choice == 0) {
            cout << "Logging out." << endl;
        }
        else {
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);
}

void authMenu(SystemManager& manager) {
    int choice;
    do {
        cout << "\n*** RESTAURANT MANAGEMENT SYSTEM ***" << endl;
        cout << "1. Sign In" << endl;
        cout << "2. Sign Up" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); choice = -1; continue; }
        cin.ignore(10000, '\n');

        if (choice == 1) {
            string email, password;
            cout << "Enter Email: "; getline(cin, email);
            cout << "Enter Password: "; getline(cin, password);
            User* currentUser = manager.login(email, password);
            if (currentUser) {
                cout << "Login successful. Welcome, " << currentUser->getEmail() << endl;
                if (currentUser->isAdmin()) {
                    adminMenu(manager);
                }
                else {
                    userMenu(manager, currentUser->getId());
                }
            }
            else {
                cout << "Login failed: Invalid email or password." << endl;
            }
        }
        else if (choice == 2) {
            string name, email, pass1, pass2;
            cout << "Enter Full Name: "; getline(cin, name);
            cout << "Enter Email: "; getline(cin, email);
            cout << "Enter Password: "; getline(cin, pass1);
            cout << "Confirm Password: "; getline(cin, pass2);

            if (pass1 != pass2) {
                cout << "Signup failed: Passwords do not match!" << endl;
            }
            else if (manager.signup(name, email, pass1)) {
                cout << "Signup successful. Please sign in." << endl;
            }
            else {
                cout << "Signup failed: User with this email already exists." << endl;
            }
        }
        else if (choice == 0) {
            cout << "Exiting program. Goodbye!" << endl;
        }
        else {
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);
}

int main() {
    SystemManager manager;
    authMenu(manager);
    
}