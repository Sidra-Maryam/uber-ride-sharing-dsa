#include "Rider.h"
#include "Driver.h"
#include <iomanip>
using namespace std;

Rider::Rider() : riderId(-1), name(""), currentNode(0), totalSpent(0.0) {}

Rider::Rider(int id, string riderName, int startNode) 
    : riderId(id), name(riderName), currentNode(startNode), totalSpent(0.0) {}

int Rider::getRiderId() const { return riderId; }
string Rider::getName() const { return name; }
int Rider::getCurrentNode() const { return currentNode; }
double Rider::getTotalSpent() const { return totalSpent; }
vector<int> Rider::getRideHistory() const { return rideHistory; }

void Rider::setCurrentNode(int nodeId) { currentNode = nodeId; }
void Rider::addRideToHistory(int rideId) { rideHistory.push_back(rideId); }
void Rider::addSpending(double amount) { totalSpent += amount; }

void Rider::display() const {
    cout << "Rider #" << riderId << ": " << name << "\n";
    cout << "  Location: Node " << currentNode << "\n";
    cout << "  Rides: " << rideHistory.size() << " | Spent: $" 
         << fixed << setprecision(2) << totalSpent << "\n";
}

void Rider::requestRide(int destNode, HashMap<int, Driver>& drivers, HashMap<int, Ride>& rides, Dijkstra& dijkstra, AStar& astar, HashMap<string, vector<int>>& routeCache, int& nextRideId) {
    if (drivers.empty()) {
        cout << "No drivers available.\n";
        return;
    }
    
    vector<int> availableNodes;
    for (auto it = drivers.begin(); it != drivers.end(); ++it) {
        if ((*it).value.getStatus() == AVAILABLE) {
            availableNodes.push_back((*it).value.getCurrentNode());
        }
    }
    
    if (availableNodes.empty()) {
        cout << "No drivers available.\n";
        return;
    }
    
    int nearestNode = dijkstra.findNearestNode(currentNode, availableNodes);
    int chosenDriverId = -1;
    
    for (auto it = drivers.begin(); it != drivers.end(); ++it) {
        if ((*it).value.getCurrentNode() == nearestNode && (*it).value.getStatus() == AVAILABLE) {
            chosenDriverId = (*it).key;
            break;
        }
    }
    
    if (chosenDriverId == -1) {
        cout << "No drivers available.\n";
        return;
    }
    
    Driver& driver = drivers.get(chosenDriverId);
    
    cout << "\nDriver: " << driver.getName() << " (ID: " << driver.getDriverId() << ")\n";
    cout << "Driver at Node " << driver.getCurrentNode() << " | You at Node " << currentNode << "\n";

    driver.setStatus(EN_ROUTE);
    AStarResult toPickup = astar.findPath(driver.getCurrentNode(), currentNode);
    vector<int> pickupRoute = astar.reconstructPath(currentNode, toPickup.parents);
    double timeToPickup = pickupRoute.size() > 0 ? astar.calculatePathTime(pickupRoute) : 0.0;
    cout << "Pickup ETA: " << fixed << setprecision(1) << timeToPickup << " min\n";

    Ride ride(nextRideId, riderId, driver.getDriverId(), currentNode, destNode);
    rides.insert(nextRideId, ride);

    driver.setCurrentNode(currentNode);
    driver.setStatus(BUSY);
    Ride& activeRide = rides.get(nextRideId);
    activeRide.setStatus(IN_PROGRESS);

    string routeKey = to_string(currentNode) + "," + to_string(destNode);
    vector<int> rideRoute;
    
    if (routeCache.contains(routeKey)) {
        rideRoute = routeCache.get(routeKey);
        cout << "Using cached route\n";
    } else {
        AStarResult toDest = astar.findPath(currentNode, destNode);
        rideRoute = astar.reconstructPath(destNode, toDest.parents);
        routeCache.insert(routeKey, rideRoute);
    }

    if (rideRoute.empty()) {
        cout << "No route found.\n";
        return;
    }
    
    double rideDist = astar.calculatePathDistance(rideRoute);
    double rideTime = astar.calculatePathTime(rideRoute);
    
    activeRide.setRoute(rideRoute);
    activeRide.setDistance(rideDist);
    activeRide.setDuration(rideTime);
    activeRide.calculateFare(5.0, 2.0, 0.5);

    cout << "\n===== RIDE #" << nextRideId << " =====\n";
    cout << "Distance: " << rideDist << " km | Time: " << rideTime << " min\n";
    cout << "Fare: $" << fixed << setprecision(2) << activeRide.getFare() << "\n";
    
    nextRideId++;
}

void Rider::viewMyRideHistory(const HashMap<int, Ride>& rides) const {
    cout << "\n===== MY RIDE HISTORY =====\n";
    if (rideHistory.empty()) {
        cout << "No rides yet.\n";
        return;
    }
    
    for (int rideId : rideHistory) {
        if (rides.contains(rideId)) {
            const Ride& ride = rides.get(rideId);
            cout << "Ride #" << ride.getRideId() << " | Driver: " << ride.getDriverId()<< " | " << fixed << setprecision(1) << ride.getDistance() << " km"<< " | $" << setprecision(2) << ride.getFare() << "\n";
        }
    }
}

void Rider::viewMySpending() const {
    cout << "\n===== MY SPENDING =====\n";
    cout << "Rides: " << rideHistory.size() << " | Spent: $" << fixed << setprecision(2) << totalSpent << "\n";
    cout << "Location: Node " << currentNode << "\n";
}