#include "UberApp.h"
#include "DataManager.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
using namespace std;

UberApp::UberApp() : cityMap(500), dijkstra(cityMap), astar(cityMap) {
    nextDriverId = 1;
    nextRiderId = 1;
    nextRideId = 1;
    currentUserId = -1;

    cout << "\t\t \n========================================\n";
    cout << "\t\t       Loading City Map & System Data...\n";
    cout << "\t\t ========================================\n";

    ifstream mapFile("city_map.txt");
    if (!mapFile.is_open()) {
        cout << "WARNING: city_map.txt not found. Starting with empty map.\n";
    } else {
        string line;
        while (getline(mapFile, line)) {
            if (line.empty() || line[0] == '#') continue;
            stringstream ss(line);
            string f, t, w;
            if (getline(ss, f, ',') && getline(ss, t, ',') && getline(ss, w, ',')) {
                int from = stoi(f);
                int to = stoi(t);
                double weight = stod(w);
                if (!cityMap.hasNode(from)) cityMap.addNode(from, 0, 0, ROAD, DOWNTOWN);
                if (!cityMap.hasNode(to)) cityMap.addNode(to, 0, 0, ROAD, DOWNTOWN);
                cityMap.addEdge(from, to, weight, weight / 30.0, "STREET");
            }
        }
        mapFile.close();
    }

    DataManager::loadAppState(nextDriverId, nextRiderId, nextRideId);
    DataManager::loadUserAccounts(userAccounts);
    DataManager::loadDrivers(drivers);
    DataManager::loadRiders(riders);
        DataManager::loadRides(rides, riders, drivers);
    DataManager::loadRouteCache(routeCache);
    
    cout << "\t\t         -> System Ready.\n\t\t ========================================\n\n";
}

UberApp::~UberApp() {
    // Do not save here; saving should be explicit on logout/exit
}

void UberApp::printHeader() {
    cout << "\n  [][][]    [][][]    [][][][][]      [][][][][][][]    [][][][][][]    \n";
    cout << "  [][][]    [][][]    [][][][][][]    [][][][][][][]    [][][][][][][] \n";
    cout << "  [][][]    [][][]    [][]    [][]    [][]              [][]      [][]  \n";
    cout << "  [][][]    [][][]    [][][][][]      [][][][][][][]    [][][][][][][]  \n";
    cout << "  [][][]    [][][]    [][][][][]      [][][][][][][]    [][][][][][] \n";
    cout << "  [][][][][][][][]    [][]    [][]    [][]              [][]   [][]\n";
    cout << "  [][][][][][][][]    [][][][][][]    [][][][][][][]    [][]     [][]\n";
    cout << "  [][][][][][][][]    [][][][][]      [][][][][][][]    [][]       [][]\n\n";
    cout << "\n\t\t =====================================\n";
    cout << "\t\t    Your Ride, Your Way, Your App\n";
    cout << "\t\t  =====================================\n";
}

void UberApp::printLoginMenu() {
    cout << "\n===== LOGIN / REGISTER =====\n";
    cout << "1) Login as Driver\n";
    cout << "2) Login as Rider\n";
    cout << "3) Register as Driver\n";
    cout << "4) Register as Rider\n";
    cout << "0) Exit\n";
}

void UberApp::printMainMenu() {
    cout << "\n===== MAIN MENU (" << currentUserType << ": " << currentUsername << ") =====\n";
    if (currentUserType == "DRIVER") {
        cout << "1) View My Profile\n";
        cout << "2) Update My Location\n";
        cout << "3) View Assigned Rides\n";
        cout << "4) Complete Ride\n";
        cout << "5) View My Earnings\n";
        cout << "6) Show City Stats\n";
        cout << "7) Toggle Online/Offline\n";
        cout << "9) Logout and Save\n";
        cout << "0) Exit\n";
    } else {
        cout << "1) View My Profile\n";
        cout << "2) Update My Location\n";
        cout << "3) Request Ride\n";
        cout << "4) Ride History\n";
        cout << "5) View My Spending\n";
        cout << "6) Show City Stats\n";
        cout << "9) Logout and Save\n";
        cout << "0) Exit\n";
    }
}

int UberApp::readInt(const string& prompt) {
    int v;
    cout << prompt;
    while (!(cin >> v)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. " << prompt;
    }
    return v;
}

string UberApp::readLine(const string& prompt) {
    string s;
    cout << prompt;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, s);
    return s;
}

bool UberApp::isValidUsername(const string& username) {
    if (username.empty() || username.length() > 50) return false;
    for (char c : username) {
        if (!isalpha(c) && c != '_') return false;
    }
    return true;
}

bool UberApp::loginDriver() {
    string u = readLine("Enter username: ");
    if (!isValidUsername(u)) {
        cout << "Invalid username. Use only letters and underscores.\n";
        return false;
    }
    cout << "Enter password: "; 
    string p; 
    cin >> p;
    if (userAccounts.contains(u)) {
        UserAccount& acc = userAccounts.get(u);
        if (acc.password == p && acc.userType == "DRIVER") {
            currentUsername = u; 
            currentUserType = "DRIVER"; 
            currentUserId = acc.userId;
            cout << "Welcome back, " << u << "!\n";
            return true;
        }
    }
    cout << "Invalid credentials.\n";
    return false;
}

bool UberApp::loginRider() {
    string u = readLine("Enter username: ");
    if (!isValidUsername(u)) {
        cout << "Invalid username. Use only letters and underscores.\n";
        return false;
    }
    cout << "Enter password: "; 
    string p; 
    cin >> p;
    if (userAccounts.contains(u)) {
        UserAccount& acc = userAccounts.get(u);
        if (acc.password == p && acc.userType == "RIDER") {
            currentUsername = u; 
            currentUserType = "RIDER"; 
            currentUserId = acc.userId;
            cout << "Welcome back, " << u << "!\n";
            return true;
        }
    }
    cout << "Invalid credentials.\n";
    return false;
}

void UberApp::registerDriver() {
    string u = readLine("Choose username: ");
    if (!isValidUsername(u)) {
        cout << "Invalid username. Use only letters and underscores.\n";
        return;
    }
    if (userAccounts.contains(u)) { 
        cout << "Username exists!\n"; 
        return; 
    }
    cout << "Choose password: "; 
    string p; 
    cin >> p;
    string name = readLine("Full Name: ");
    int node = readInt("Starting Node (0-200): ");
    
    drivers.insert(nextDriverId, Driver(nextDriverId, name, node));
    userAccounts.insert(u, UserAccount(u, p, nextDriverId++, "DRIVER"));
    saveData();
    cout << "Driver registered! Please login.\n";
}

void UberApp::registerRider() {
    string u = readLine("Choose username: ");
    if (!isValidUsername(u)) {
        cout << "Invalid username. Use only letters and underscores.\n";
        return;
    }
    if (userAccounts.contains(u)) { 
        cout << "Username exists!\n"; 
        return; 
    }
    cout << "Choose password: "; 
    string p; 
    cin >> p;
    string name = readLine("Full Name: ");
    int node = readInt("Current Node (0-200): ");

    riders.insert(nextRiderId, Rider(nextRiderId, name, node));
    userAccounts.insert(u, UserAccount(u, p, nextRiderId++, "RIDER"));
    saveData();
    cout << "Rider registered! Please login.\n";
}

void UberApp::logout() {
    cout << "Saving data...\n";
    saveData();
    cout << "Logging out " << currentUsername << "...\n";
    currentUsername = ""; 
    currentUserType = ""; 
    currentUserId = -1;
}

void UberApp::run() {
    printHeader();
    bool running = true;
    while (running) {
        bool loggedIn = false;
        while (!loggedIn && running) {
            printLoginMenu();
            int c = readInt("Select an option: ");
            if (c == 1) loggedIn = loginDriver();
            else if (c == 2) loggedIn = loginRider();
            else if (c == 3) registerDriver();
            else if (c == 4) registerRider();
            else if (c == 0) {
                cout << "Saving data before exit...\n";
                saveData();
                running = false;
            }
        }

        while (loggedIn && running) {
            printMainMenu();
            int c = readInt("Select an option: ");
            if (currentUserType == "DRIVER") {
                if (c == 1) drivers.get(currentUserId).display();
                else if (c == 2) { 
                    int n = readInt("Enter new node location: "); 
                    drivers.get(currentUserId).setCurrentNode(n);
                    saveData();
                    cout << "Location updated and saved.\n";
                }
                else if (c == 3) drivers.get(currentUserId).viewAssignedRides(rides);
                else if (c == 4) { 
                    int rId = readInt("Enter Ride ID to complete: "); 
                    drivers.get(currentUserId).completeMyRide(rId, rides, riders); 
                }
                else if (c == 5) drivers.get(currentUserId).viewMyEarnings();
                else if (c == 6) cityMap.displayStats();
                else if (c == 7) {
                    Driver& drv = drivers.get(currentUserId);
                    if (drv.getStatus() == OFFLINE) {
                        drv.setStatus(AVAILABLE);
                        cout << "Status changed to ONLINE (AVAILABLE).\n";
                    } else {
                        drv.setStatus(OFFLINE);
                        cout << "Status changed to OFFLINE.\n";
                    }
                }
                else if (c == 9) { logout(); loggedIn = false; }
                else if (c == 0) { 
                    cout << "Saving data before exit...\n";
                    saveData();
                    running = false; 
                }
            } else {
                if (c == 1) riders.get(currentUserId).display();
                else if (c == 2) {
                    int n = readInt("Enter current node: ");
                    riders.get(currentUserId).setCurrentNode(n);
                    saveData();
                    cout << "Location updated and saved.\n";
                }
                else if (c == 3) { 
                    int d = readInt("Enter Destination Node: "); 
                    riders.get(currentUserId).requestRide(d, drivers, rides, dijkstra, astar, routeCache, nextRideId); 
                }
                else if (c == 4) riders.get(currentUserId).viewMyRideHistory(rides);
                else if (c == 5) riders.get(currentUserId).viewMySpending();
                else if (c == 6) cityMap.displayStats();
                else if (c == 9) { logout(); loggedIn = false; }
                else if (c == 0) { 
                    cout << "Saving data before exit...\n";
                    saveData();
                    running = false; 
                }
            }
        }
    }
    cout << "Thank you for using Uber.\n";
}

void UberApp::saveData() {
    DataManager::saveAppState(nextDriverId, nextRiderId, nextRideId);
    DataManager::saveUserAccounts(userAccounts);
    DataManager::saveDrivers(drivers);
    DataManager::saveRiders(riders);
    DataManager::saveRides(rides);
    DataManager::saveRouteCache(routeCache);
    cout << "Data successfully saved.\n";
}

void UberApp::loadAppState() {
    DataManager::loadAppState(nextDriverId, nextRiderId, nextRideId);
}

void UberApp::loadUserAccounts() {
    DataManager::loadUserAccounts(userAccounts);
}

void UberApp::loadData() {
    DataManager::loadDrivers(drivers);
    DataManager::loadRiders(riders);
        DataManager::loadRides(rides, riders, drivers);
}