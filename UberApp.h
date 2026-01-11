#ifndef UBERAPP_H
#define UBERAPP_H

#include <string>
#include <cctype>
#include "Graph.h"
#include "Dijkstra.h"
#include "AStar.h"
#include "Driver.h"
#include "Rider.h"
#include "Ride.h"
#include "HashMap.h"
#include "UserAccount.h"
using namespace std;

class UberApp {
private:
    CityGraph cityMap;
    Dijkstra dijkstra;
    AStar astar;
    HashMap<int, Driver> drivers;
    HashMap<int, Rider> riders;
    HashMap<int, Ride> rides;
    HashMap<string, UserAccount> userAccounts;
    HashMap<string, vector<int>> routeCache;
    
    int nextDriverId, nextRiderId, nextRideId;
    string currentUsername, currentUserType;
    int currentUserId;
    
    void printHeader();
    void printLoginMenu();
    void printMainMenu();
    
    bool loginDriver();
    bool loginRider();
    void registerDriver();
    void registerRider();
    void logout();
    
    void saveData();
    void loadAppState();
    void loadUserAccounts();
    void loadData();
    
    int readInt(const string& prompt);
    string readLine(const string& prompt);
    bool isValidUsername(const string& username);
    
public:
    UberApp();
    ~UberApp();
    void run();
};

#endif