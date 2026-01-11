#ifndef RIDER_H
#define RIDER_H

#include <string>
#include <vector>
#include "Ride.h"
#include "HashMap.h"
#include "Dijkstra.h"
#include "AStar.h"
using namespace std;

class Driver;

class Rider {
private:
    int riderId;
    string name;
    int currentNode;
    vector<int> rideHistory;
    double totalSpent;
    
public:
    Rider();
    Rider(int id, string name, int startNode);
    
    int getRiderId() const;
    string getName() const;
    int getCurrentNode() const;
    double getTotalSpent() const;
    vector<int> getRideHistory() const;
    
    void setCurrentNode(int nodeId);
    void addRideToHistory(int rideId);
    void addSpending(double amount);
    
    void display() const;
    void requestRide(int destNode, HashMap<int, Driver>& drivers, HashMap<int, Ride>& rides, Dijkstra& dijkstra, AStar& astar, HashMap<string, vector<int>>& routeCache, int& nextRideId);
    void viewMyRideHistory(const HashMap<int, Ride>& rides) const;
    void viewMySpending() const;
};

#endif