#ifndef DRIVER_H
#define DRIVER_H

#include <string>
#include "Ride.h"
#include "HashMap.h"
#include "Rider.h"
using namespace std;

enum DriverStatus {
    AVAILABLE,
    EN_ROUTE,
    BUSY,
    OFFLINE
};

class Driver {
private:
    int driverId;
    string name;
    int currentNode;
    DriverStatus status;
    double totalEarnings;
    double rating;
    int totalRides;
    
public:
    Driver();
    Driver(int id, string name, int startNode);
    
    int getDriverId() const;
    string getName() const;
    int getCurrentNode() const;
    DriverStatus getStatus() const;
    double getTotalEarnings() const;
    double getRating() const;
    int getTotalRides() const;
    
    void setCurrentNode(int nodeId);
    void setStatus(DriverStatus newStatus);
    void setRating(double newRating);
    void addEarnings(double amount);
    void completeRide();
    
    bool isAvailable() const;
    string getStatusString() const;
    void display() const;
    void viewAssignedRides(const HashMap<int, Ride>& rides) const;
    void completeMyRide(int rideId, HashMap<int, Ride>& rides, HashMap<int, Rider>& riders);
    void viewMyEarnings() const;
};

#endif