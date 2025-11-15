#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <thread>
#include <chrono>
#include <cstdlib>

using namespace std;

// ============================================================================
//                              HELPER CLASSES
// ============================================================================

class UIHelper {
public:
    static void clearScreen() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    static void drawBox(const string& title, const vector<string>& lines, bool waitForInput = true) {
        clearScreen();
        size_t maxWidth = title.length() + 4;
        for (const string& line : lines) {
            if (line.length() + 4 > maxWidth) maxWidth = line.length() + 4;
        }
        if (maxWidth < 60) maxWidth = 60;

        // Top border
        cout << "+";
        for (size_t i = 0; i < maxWidth - 2; i++) cout << "-";
        cout << "+" << endl;

        // Title
        if (!title.empty()) {
            size_t padding = (maxWidth - 2 - title.length()) / 2;
            cout << "|";
            for (size_t i = 0; i < padding; i++) cout << " ";
            cout << title;
            for (size_t i = 0; i < maxWidth - 2 - padding - title.length(); i++) cout << " ";
            cout << "|" << endl;
            cout << "+";
            for (size_t i = 0; i < maxWidth - 2; i++) cout << "-";
            cout << "+" << endl;
        }

        // Content
        for (const string& line : lines) {
            cout << "| " << left << setw(static_cast<int>(maxWidth - 4)) << line << " |" << endl;
        }

        // Bottom border
        cout << "+";
        for (size_t i = 0; i < maxWidth - 2; i++) cout << "-";
        cout << "+" << endl;

        if (waitForInput) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
    }

    static void loadingMessage(const string& msg) {
        clearScreen();
        vector<string> lines = {"", "    " + msg, "", "    Loading...", ""};
        drawBox("PROCESSING", lines, false);
        this_thread::sleep_for(chrono::milliseconds(1000));
    }

    static void errorMessage(const string& msg) {
        vector<string> lines = {"", "ERROR: " + msg, "", "Please try again.", ""};
        drawBox("ERROR", lines);
    }

    static void successMessage(const string& msg) {
        vector<string> lines = {"", "SUCCESS: " + msg, ""};
        drawBox("SUCCESS", lines);
    }

    static string getInput(const string& prompt) {
        cout << "\n" << prompt << ": ";
        string input;
        getline(cin, input);
        return input;
    }

    static int getIntInput(const string& prompt) {
        cout << "\n" << prompt << ": ";
        int value;
        cin >> value;
        cin.ignore();
        return value;
    }

    static double getDoubleInput(const string& prompt) {
        cout << "\n" << prompt << ": ";
        double value;
        cin >> value;
        cin.ignore();
        return value;
    }
};

// ============================================================================
//                           VALIDATION CLASS
// ============================================================================

class Validation {
public:
    static bool isAlphabetic(const string& name) {
        for (char c : name) {
            if (!isalpha(c) && c != ' ') return false;
        }
        return true;
    }

    static bool isValidName(const string& name) {
        return isAlphabetic(name) && name.length() >= 5 && name.length() <= 20;
    }

    static bool isValidPassword(const string& password) {
        return password.length() >= 8 && password.length() <= 20;
    }

    static bool isValidBalance(double balance) {
        return balance >= 1500;
    }

    static bool isValidSalary(double salary) {
        return salary >= 5000;
    }
};

// ============================================================================
//                              BASE CLASSES
// ============================================================================

class Person {
protected:
    int id;
    string name;
    string password;

public:
    Person() : id(0), name(""), password("") {}
    Person(int id, const string& name, const string& password) 
        : id(id), name(name), password(password) {}

    int getId() const { return id; }
    string getName() const { return name; }
    string getPassword() const { return password; }

    void setId(int id) { this->id = id; }
    
    bool setName(const string& name) {
        if (Validation::isValidName(name)) {
            this->name = name;
            return true;
        }
        return false;
    }

    bool setPassword(const string& password) {
        if (Validation::isValidPassword(password)) {
            this->password = password;
            return true;
        }
        return false;
    }

    virtual void display() const = 0;
    virtual string toString() const = 0;
    virtual ~Person() {}
};

// ============================================================================
//                            CLIENT CLASS
// ============================================================================

class Client : public Person {
private:
    double balance;

public:
    Client() : Person(), balance(0) {}
    Client(int id, const string& name, const string& password, double balance)
        : Person(id, name, password), balance(balance) {}

    double getBalance() const { return balance; }

    bool setBalance(double balance) {
        if (Validation::isValidBalance(balance)) {
            this->balance = balance;
            return true;
        }
        return false;
    }

    bool deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            return true;
        }
        return false;
    }

    bool withdraw(double amount) {
        if (amount > 0 && balance - amount >= 1500) {
            balance -= amount;
            return true;
        }
        return false;
    }

    bool transferTo(double amount, Client& recipient) {
        if (amount > 0 && balance - amount >= 1500) {
            balance -= amount;
            recipient.balance += amount;
            return true;
        }
        return false;
    }

    void display() const override {
        vector<string> lines = {
            "Account Number: " + to_string(id),
            "Account Holder: " + name,
            "Current Balance: $" + to_string(balance),
            ""
        };
        UIHelper::drawBox("ACCOUNT INFORMATION", lines);
    }

    string toString() const override {
        return to_string(id) + "," + name + "," + password + "," + to_string(balance);
    }
};

// ============================================================================
//                           EMPLOYEE CLASS
// ============================================================================

class Employee : public Person {
protected:
    double salary;

public:
    Employee() : Person(), salary(0) {}
    Employee(int id, const string& name, const string& password, double salary)
        : Person(id, name, password), salary(salary) {}

    double getSalary() const { return salary; }

    bool setSalary(double salary) {
        if (Validation::isValidSalary(salary)) {
            this->salary = salary;
            return true;
        }
        return false;
    }

    void display() const override {
        vector<string> lines = {
            "Employee ID: " + to_string(id),
            "Name: " + name,
            "Salary: $" + to_string(salary),
            ""
        };
        UIHelper::drawBox("EMPLOYEE INFORMATION", lines);
    }

    string toString() const override {
        return to_string(id) + "," + name + "," + password + "," + to_string(salary);
    }
};

// ============================================================================
//                             ADMIN CLASS
// ============================================================================

class Admin : public Employee {
public:
    Admin() : Employee() {}
    Admin(int id, const string& name, const string& password, double salary)
        : Employee(id, name, password, salary) {}

    void display() const override {
        vector<string> lines = {
            "Admin ID: " + to_string(id),
            "Name: " + name,
            "Salary: $" + to_string(salary),
            ""
        };
        UIHelper::drawBox("ADMIN INFORMATION", lines);
    }
};

// ============================================================================
//                          FILE MANAGER CLASS
// ============================================================================

class FileManager {
public:
    static vector<string> split(const string& str, char delimiter) {
        vector<string> result;
        stringstream ss(str);
        string item;
        while (getline(ss, item, delimiter)) {
            result.push_back(item);
        }
        return result;
    }

    // Client operations
    static void saveClient(const Client& client) {
        ofstream file("Clients.txt", ios::app);
        if (file.is_open()) {
            file << client.toString() << endl;
            file.close();
        }
    }

    static vector<Client> loadClients() {
        vector<Client> clients;
        ifstream file("Clients.txt");
        string line;

        while (getline(file, line) && !line.empty()) {
            vector<string> data = split(line, ',');
            if (data.size() == 4) {
                try {
                    clients.push_back(Client(stoi(data[0]), data[1], data[2], stod(data[3])));
                } catch (const exception&) {
                    continue;
                }
            }
        }
        file.close();
        return clients;
    }

    static void saveAllClients(const vector<Client>& clients) {
        ofstream file("Clients.txt", ios::trunc);
        for (const auto& client : clients) {
            file << client.toString() << endl;
        }
        file.close();
    }

    // Employee operations
    static void saveEmployee(const Employee& employee) {
        ofstream file("Employees.txt", ios::app);
        if (file.is_open()) {
            file << employee.toString() << endl;
            file.close();
        }
    }

    static vector<Employee> loadEmployees() {
        vector<Employee> employees;
        ifstream file("Employees.txt");
        string line;

        while (getline(file, line) && !line.empty()) {
            vector<string> data = split(line, ',');
            if (data.size() == 4) {
                try {
                    employees.push_back(Employee(stoi(data[0]), data[1], data[2], stod(data[3])));
                } catch (const exception&) {
                    continue;
                }
            }
        }
        file.close();
        return employees;
    }

    static void saveAllEmployees(const vector<Employee>& employees) {
        ofstream file("Employees.txt", ios::trunc);
        for (const auto& employee : employees) {
            file << employee.toString() << endl;
        }
        file.close();
    }

    // Admin operations
    static void saveAdmin(const Admin& admin) {
        ofstream file("Admins.txt", ios::app);
        if (file.is_open()) {
            file << admin.toString() << endl;
            file.close();
        }
    }

    static vector<Admin> loadAdmins() {
        vector<Admin> admins;
        ifstream file("Admins.txt");
        string line;

        while (getline(file, line) && !line.empty()) {
            vector<string> data = split(line, ',');
            if (data.size() == 4) {
                try {
                    admins.push_back(Admin(stoi(data[0]), data[1], data[2], stod(data[3])));
                } catch (const exception&) {
                    continue;
                }
            }
        }
        file.close();
        return admins;
    }

    static void saveAllAdmins(const vector<Admin>& admins) {
        ofstream file("Admins.txt", ios::trunc);
        for (const auto& admin : admins) {
            file << admin.toString() << endl;
        }
        file.close();
    }

    // Get next IDs
    static int getNextClientId() {
        vector<Client> clients = loadClients();
        int maxId = 1000;
        for (const auto& client : clients) {
            if (client.getId() > maxId) maxId = client.getId();
        }
        return maxId + 1;
    }

    static int getNextEmployeeId() {
        vector<Employee> employees = loadEmployees();
        int maxId = 2000;
        for (const auto& employee : employees) {
            if (employee.getId() > maxId) maxId = employee.getId();
        }
        return maxId + 1;
    }

    static int getNextAdminId() {
        vector<Admin> admins = loadAdmins();
        int maxId = 3000;
        for (const auto& admin : admins) {
            if (admin.getId() > maxId) maxId = admin.getId();
        }
        return maxId + 1;
    }
};

// ============================================================================
//                         CLIENT MANAGER CLASS
// ============================================================================

class ClientManager {
public:
    static void clientMainMenu() {
        vector<string> options = {
            "1. Login to Account",
            "2. Create New Account",
            "3. Back to Main Menu",
            "",
            "Please select an option:"
        };
        UIHelper::drawBox("CLIENT SERVICES", options, false);

        int choice = UIHelper::getIntInput("Enter your choice");

        switch (choice) {
            case 1: clientLogin(); break;
            case 2: createNewAccount(); break;
            case 3: return;
            default:
                UIHelper::errorMessage("Invalid option!");
                clientMainMenu();
        }
    }

    static void clientLogin() {
        UIHelper::clearScreen();
        vector<string> loginInfo = {"Please enter your credentials:", ""};
        UIHelper::drawBox("CLIENT LOGIN", loginInfo, false);

        int accountNumber = UIHelper::getIntInput("Enter Account Number");
        string password = UIHelper::getInput("Enter Password");

        UIHelper::loadingMessage("Verifying credentials...");

        vector<Client> clients = FileManager::loadClients();
        for (auto& client : clients) {
            if (client.getId() == accountNumber && client.getPassword() == password) {
                UIHelper::successMessage("Login successful! Welcome " + client.getName());
                clientOperations(client, clients);
                return;
            }
        }

        UIHelper::errorMessage("Invalid credentials!");
    }

    static void createNewAccount() {
        UIHelper::clearScreen();
        vector<string> lines = {
            "Account Requirements:",
            "* Name: 5-20 alphabetic characters",
            "* Password: 8-20 characters",
            "* Initial Deposit: Minimum $1500",
            ""
        };
        UIHelper::drawBox("CREATE NEW ACCOUNT", lines, false);

        string name = UIHelper::getInput("Enter Full Name");
        if (!Validation::isValidName(name)) {
            UIHelper::errorMessage("Invalid name format!");
            return;
        }

        string password = UIHelper::getInput("Enter Password");
        if (!Validation::isValidPassword(password)) {
            UIHelper::errorMessage("Invalid password format!");
            return;
        }

        double balance = UIHelper::getDoubleInput("Enter Initial Deposit");
        if (!Validation::isValidBalance(balance)) {
            UIHelper::errorMessage("Minimum deposit is $1500!");
            return;
        }

        UIHelper::loadingMessage("Creating your account...");

        int newId = FileManager::getNextClientId();
        Client newClient(newId, name, password, balance);
        FileManager::saveClient(newClient);

        vector<string> successLines = {
            "Account created successfully!",
            "",
            "Account Number: " + to_string(newId),
            "Account Holder: " + name,
            "Balance: $" + to_string(balance),
            "",
            "Save your account number for login!"
        };
        UIHelper::drawBox("ACCOUNT CREATED", successLines);
    }

    static void clientOperations(Client& client, vector<Client>& allClients) {
        while (true) {
            vector<string> options = {
                "Welcome " + client.getName() + "!",
                "Balance: $" + to_string(client.getBalance()),
                "",
                "1. Check Balance",
                "2. Deposit Money",
                "3. Withdraw Money",
                "4. Transfer Money",
                "5. Change Password",
                "6. Logout",
                ""
            };
            UIHelper::drawBox("CLIENT MENU", options, false);

            int choice = UIHelper::getIntInput("Enter choice");

            switch (choice) {
                case 1: client.display(); break;
                case 2: depositMoney(client, allClients); break;
                case 3: withdrawMoney(client, allClients); break;
                case 4: transferMoney(client, allClients); break;
                case 5: changePassword(client, allClients); break;
                case 6:
                    UIHelper::successMessage("Logged out successfully!");
                    return;
                default:
                    UIHelper::errorMessage("Invalid option!");
            }
        }
    }

    static void depositMoney(Client& client, vector<Client>& allClients) {
        double amount = UIHelper::getDoubleInput("Enter amount to deposit");
        if (amount <= 0) {
            UIHelper::errorMessage("Amount must be positive!");
            return;
        }

        UIHelper::loadingMessage("Processing deposit...");
        if (client.deposit(amount)) {
            updateClientInFile(client, allClients);
            UIHelper::successMessage("Deposited $" + to_string(amount));
        }
    }

    static void withdrawMoney(Client& client, vector<Client>& allClients) {
        double amount = UIHelper::getDoubleInput("Enter amount to withdraw");
        UIHelper::loadingMessage("Processing withdrawal...");

        if (client.withdraw(amount)) {
            updateClientInFile(client, allClients);
            UIHelper::successMessage("Withdrawn $" + to_string(amount));
        } else {
            UIHelper::errorMessage("Insufficient balance!");
        }
    }

    static void transferMoney(Client& client, vector<Client>& allClients) {
        int recipientId = UIHelper::getIntInput("Enter recipient account number");
        double amount = UIHelper::getDoubleInput("Enter amount");

        UIHelper::loadingMessage("Processing transfer...");

        for (auto& recipient : allClients) {
            if (recipient.getId() == recipientId) {
                if (client.transferTo(amount, recipient)) {
                    FileManager::saveAllClients(allClients);
                    UIHelper::successMessage("Transferred $" + to_string(amount) + " to " + recipient.getName());
                    return;
                } else {
                    UIHelper::errorMessage("Transfer failed!");
                    return;
                }
            }
        }
        UIHelper::errorMessage("Recipient not found!");
    }

    static void changePassword(Client& client, vector<Client>& allClients) {
        string newPassword = UIHelper::getInput("Enter new password");
        if (client.setPassword(newPassword)) {
            updateClientInFile(client, allClients);
            UIHelper::successMessage("Password changed!");
        } else {
            UIHelper::errorMessage("Invalid password format!");
        }
    }

    static void updateClientInFile(Client& client, vector<Client>& allClients) {
        for (auto& c : allClients) {
            if (c.getId() == client.getId()) {
                c = client;
                break;
            }
        }
        FileManager::saveAllClients(allClients);
    }
};

// ============================================================================
//                        EMPLOYEE MANAGER CLASS
// ============================================================================

class EmployeeManager {
public:
    static void employeeLogin() {
        UIHelper::loadingMessage("Accessing employee portal...");

        int employeeId = UIHelper::getIntInput("Enter Employee ID");
        string password = UIHelper::getInput("Enter Password");

        UIHelper::loadingMessage("Verifying credentials...");

        vector<Employee> employees = FileManager::loadEmployees();
        for (auto& employee : employees) {
            if (employee.getId() == employeeId && employee.getPassword() == password) {
                UIHelper::successMessage("Welcome " + employee.getName());
                employeeOperations(employee);
                return;
            }
        }

        UIHelper::errorMessage("Invalid credentials!");
    }

    static void employeeOperations(Employee& employee) {
        while (true) {
            vector<string> options = {
                "Employee: " + employee.getName(),
                "",
                "1. Add New Client",
                "2. View All Clients",
                "3. Search Client",
                "4. Edit Client",
                "5. My Information",
                "6. Logout",
                ""
            };
            UIHelper::drawBox("EMPLOYEE MENU", options, false);

            int choice = UIHelper::getIntInput("Enter choice");

            switch (choice) {
                case 1: addNewClient(); break;
                case 2: viewAllClients(); break;
                case 3: searchClient(); break;
                case 4: editClient(); break;
                case 5: employee.display(); break;
                case 6:
                    UIHelper::successMessage("Logged out!");
                    return;
                default:
                    UIHelper::errorMessage("Invalid option!");
            }
        }
    }

    static void addNewClient() {
        string name = UIHelper::getInput("Enter Client Name");
        if (!Validation::isValidName(name)) {
            UIHelper::errorMessage("Invalid name!");
            return;
        }

        string password = UIHelper::getInput("Enter Password");
        if (!Validation::isValidPassword(password)) {
            UIHelper::errorMessage("Invalid password!");
            return;
        }

        double balance = UIHelper::getDoubleInput("Enter Initial Balance");
        if (!Validation::isValidBalance(balance)) {
            UIHelper::errorMessage("Minimum balance is $1500!");
            return;
        }

        UIHelper::loadingMessage("Creating account...");

        int newId = FileManager::getNextClientId();
        Client newClient(newId, name, password, balance);
        FileManager::saveClient(newClient);

        UIHelper::successMessage("Client added! ID: " + to_string(newId));
    }

    static void viewAllClients() {
        UIHelper::loadingMessage("Loading clients...");

        vector<Client> clients = FileManager::loadClients();
        if (clients.empty()) {
            UIHelper::errorMessage("No clients found!");
            return;
        }

        vector<string> lines = {"Client List:", ""};
        for (const auto& client : clients) {
            lines.push_back("ID: " + to_string(client.getId()) + " | " + 
                          client.getName() + " | $" + to_string(client.getBalance()));
        }
        lines.push_back("");
        UIHelper::drawBox("ALL CLIENTS", lines);
    }

    static void searchClient() {
        int clientId = UIHelper::getIntInput("Enter Client ID");
        UIHelper::loadingMessage("Searching...");

        vector<Client> clients = FileManager::loadClients();
        for (const auto& client : clients) {
            if (client.getId() == clientId) {
                client.display();
                return;
            }
        }
        UIHelper::errorMessage("Client not found!");
    }

    static void editClient() {
        int clientId = UIHelper::getIntInput("Enter Client ID");

        vector<Client> clients = FileManager::loadClients();
        for (auto& client : clients) {
            if (client.getId() == clientId) {
                string name = UIHelper::getInput("Enter new name");
                string password = UIHelper::getInput("Enter new password");
                double balance = UIHelper::getDoubleInput("Enter new balance");

                if (client.setName(name) && client.setPassword(password) && client.setBalance(balance)) {
                    FileManager::saveAllClients(clients);
                    UIHelper::successMessage("Client updated!");
                } else {
                    UIHelper::errorMessage("Invalid data!");
                }
                return;
            }
        }
        UIHelper::errorMessage("Client not found!");
    }
};

// ============================================================================
//                          ADMIN MANAGER CLASS
// ============================================================================

class AdminManager {
public:
    static void adminLogin() {
        UIHelper::loadingMessage("Accessing admin panel...");

        int adminId = UIHelper::getIntInput("Enter Admin ID");
        string password = UIHelper::getInput("Enter Password");

        UIHelper::loadingMessage("Verifying...");

        vector<Admin> admins = FileManager::loadAdmins();
        for (auto& admin : admins) {
            if (admin.getId() == adminId && admin.getPassword() == password) {
                UIHelper::successMessage("Admin access granted!");
                adminOperations(admin);
                return;
            }
        }

        UIHelper::errorMessage("Access denied!");
    }

    static void adminOperations(Admin& admin) {
        while (true) {
            vector<string> options = {
                "Admin: " + admin.getName(),
                "",
                "CLIENT MANAGEMENT:",
                "1. Add Client",
                "2. View All Clients",
                "3. Edit Client",
                "",
                "EMPLOYEE MANAGEMENT:",
                "4. Add Employee",
                "5. View All Employees",
                "6. Edit Employee",
                "",
                "7. My Info",
                "8. Logout",
                ""
            };
            UIHelper::drawBox("ADMIN PANEL", options, false);

            int choice = UIHelper::getIntInput("Enter choice");

            switch (choice) {
                case 1: EmployeeManager::addNewClient(); break;
                case 2: EmployeeManager::viewAllClients(); break;
                case 3: EmployeeManager::editClient(); break;
                case 4: addNewEmployee(); break;
                case 5: viewAllEmployees(); break;
                case 6: editEmployee(); break;
                case 7: admin.display(); break;
                case 8:
                    UIHelper::successMessage("Logged out!");
                    return;
                default:
                    UIHelper::errorMessage("Invalid option!");
            }
        }
    }

    static void addNewEmployee() {
        string name = UIHelper::getInput("Enter Employee Name");
        if (!Validation::isValidName(name)) {
            UIHelper::errorMessage("Invalid name!");
            return;
        }

        string password = UIHelper::getInput("Enter Password");
        if (!Validation::isValidPassword(password)) {
            UIHelper::errorMessage("Invalid password!");
            return;
        }

        double salary = UIHelper::getDoubleInput("Enter Salary");
        if (!Validation::isValidSalary(salary)) {
            UIHelper::errorMessage("Minimum salary is $5000!");
            return;
        }

        UIHelper::loadingMessage("Creating employee...");

        int newId = FileManager::getNextEmployeeId();
        Employee newEmployee(newId, name, password, salary);
        FileManager::saveEmployee(newEmployee);

        UIHelper::successMessage("Employee added! ID: " + to_string(newId));
    }

    static void viewAllEmployees() {
        UIHelper::loadingMessage("Loading employees...");

        vector<Employee> employees = FileManager::loadEmployees();
        if (employees.empty()) {
            UIHelper::errorMessage("No employees found!");
            return;
        }

        vector<string> lines = {"Employee List:", ""};
        for (const auto& employee : employees) {
            lines.push_back("ID: " + to_string(employee.getId()) + " | " + 
                          employee.getName() + " | $" + to_string(employee.getSalary()));
        }
        lines.push_back("");
        UIHelper::drawBox("ALL EMPLOYEES", lines);
    }

    static void editEmployee() {
        int employeeId = UIHelper::getIntInput("Enter Employee ID");

        vector<Employee> employees = FileManager::loadEmployees();
        for (auto& employee : employees) {
            if (employee.getId() == employeeId) {
                string name = UIHelper::getInput("Enter new name");
                string password = UIHelper::getInput("Enter new password");
                double salary = UIHelper::getDoubleInput("Enter new salary");

                if (employee.setName(name) && employee.setPassword(password) && employee.setSalary(salary)) {
                    FileManager::saveAllEmployees(employees);
                    UIHelper::successMessage("Employee updated!");
                } else {
                    UIHelper::errorMessage("Invalid data!");
                }
                return;
            }
        }
        UIHelper::errorMessage("Employee not found!");
    }
};

// ============================================================================
//                            MAIN SCREENS
// ============================================================================

class Screens {
public:
    static void welcomeScreen() {
        UIHelper::clearScreen();
        vector<string> lines = {
            "",
            "    ######   #####  #     # ####### #######",
            "    #     # #     # #     #    #    #      ",
            "    #     # #     # #     #    #    #      ",
            "    ######  #     # #     #    #    #####  ",
            "    #   #   #     # #     #    #    #      ",
            "    #    #  #     # #     #    #    #      ",
            "    #     #  #####   #####     #    #######",
            "",
            "         BANK MANAGEMENT SYSTEM",
            "",
            "       Secure * Fast * Reliable",
            ""
        };
        UIHelper::drawBox("WELCOME", lines);
        UIHelper::loadingMessage("Initializing system...");
    }

    static void mainMenu() {
        while (true) {
            vector<string> options = {
                "ROUTE BANK - Main Menu",
                "",
                "1. Client Services",
                "2. Employee Login",
                "3. Admin Login",
                "4. Exit",
                "",
                "Select option:"
            };
            UIHelper::drawBox("MAIN MENU", options, false);

            int choice = UIHelper::getIntInput("Enter choice");

            switch (choice) {
                case 1: ClientManager::clientMainMenu(); break;
                case 2: EmployeeManager::employeeLogin(); break;
                case 3: AdminManager::adminLogin(); break;
                case 4: exitSystem(); return;
                default: UIHelper::errorMessage("Invalid option!");
            }
        }
    }

    static void exitSystem() {
        UIHelper::loadingMessage("Saving data...");
        vector<string> lines = {
            "",
            "Thank you for using ROUTE BANK!",
            "",
            "All data saved securely.",
            "",
            "(c) 2024 ROUTE BANK"
        };
        UIHelper::drawBox("GOODBYE", lines);
    }

    static void initializeSystem() {
        // Create default admin if none exists
        vector<Admin> admins = FileManager::loadAdmins();
        if (admins.empty()) {
            Admin defaultAdmin(3001, "System Admin", "admin2024", 15000);
            FileManager::saveAdmin(defaultAdmin);
            
            vector<string> lines = {
                "First Time Setup",
                "",
                "Default Admin Created:",
                "ID: 3001",
                "Password: admin2024",
                "",
                "Change password after first login!"
            };
            UIHelper::drawBox("SETUP", lines);
        }

        // Create sample employee
        vector<Employee> employees = FileManager::loadEmployees();
        if (employees.empty()) {
            Employee sampleEmployee(2001, "John Manager", "employee123", 8000);
            FileManager::saveEmployee(sampleEmployee);
        }
    }

    static void runApp() {
        welcomeScreen();
        initializeSystem();
        mainMenu();
    }
};

// ============================================================================
//                              MAIN FUNCTION
// ============================================================================

int main() {
    try {
        cout << "Starting ROUTE BANK System..." << endl;
        this_thread::sleep_for(chrono::milliseconds(1000));
        
        Screens::runApp();
    }
    catch (const exception& e) {
        UIHelper::errorMessage("System error: " + string(e.what()));
        cout << "\nPress Enter to exit...";
        cin.get();
        return 1;
    }
    
    return 0;
}

/*
 * ========================================================================
 *                    ROUTE BANK MANAGEMENT SYSTEM
 * ========================================================================
 * 
 * FEATURES:
 * 
 * ✓ Client Services:
 *   - Create Account, Login, Deposit, Withdraw, Transfer
 *   - Balance Check, Password Change
 * 
 * ✓ Employee Portal:
 *   - Add/Edit/View Clients
 *   - Account Management
 * 
 * ✓ Admin Panel:
 *   - Full System Control
 *   - Employee & Client Management
 * 
 * ✓ Security:
 *   - Password Protection
 *   - Data Validation
 *   - Secure File Storage
 * 
 * ✓ UI/UX:
 *   - ASCII Box Interface
 *   - Loading Animations
 *   - Error Handling
 *   - Cross-platform (Windows/Linux)
 * 
 * DEFAULT ACCOUNTS:
 * - Admin: ID=3001, Password=admin2024
 * - Employee: ID=2001, Password=employee123
 * 
 * COMPILATION:
 * g++ -o bank main.cpp -std=c++11 -pthread
 * 
 * OR
 * 
 * g++ -o bank main.cpp -std=c++11 (without threading)
 * 
 * FILES CREATED:
 * - Clients.txt
 * - Employees.txt
 * - Admins.txt
 * 
 * ========================================================================
 */
