#ifndef RIDE_H
#define RIDE_H

#include <string>
#include <vector>
using namespace std;

enum RideStatus {
    PENDING,
    IN_PROGRESS,
    COMPLETED,
    CANCELLED
};

class Ride {
private:
    int rideId;
    int riderId;
    int driverId;
    int pickupNode;
    int destinationNode;
    RideStatus status;
    double fare;
    double distance;
    double duration;
    vector<int> route;
    string requestTime;
    string pickupTime;
    string dropoffTime;
    
public:
    Ride();
    Ride(int rideId, int riderId, int driverId, int pickup, int destination);
    
    int getRideId() const;
    int getRiderId() const;
    int getDriverId() const;
    int getPickupNode() const;
    int getDestinationNode() const;
    RideStatus getStatus() const;
    double getFare() const;
    double getDistance() const;
    double getDuration() const;
    vector<int> getRoute() const;
    
    void setStatus(RideStatus newStatus);
    void setFare(double amount);
    void setDistance(double dist);
    void setDuration(double time);
    void setRoute(const vector<int>& path);
    void setPickupTime(string time);
    void setDropoffTime(string time);
    void calculateFare(double baseFare, double perKmRate, double perMinRate);
    
    string getStatusString() const;
    bool isCompleted() const;
    bool isActive() const;
    void display() const;
    void displayDetailed() const;
};

#endif