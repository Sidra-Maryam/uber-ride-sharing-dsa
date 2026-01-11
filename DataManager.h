#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <string>
#include <vector>
#include "HashMap.h"
#include "Driver.h"
#include "Rider.h"
#include "Ride.h"
#include "UserAccount.h"
using namespace std;

class DataManager {
public:
    static void saveAppState(int nextDriver, int nextRider, int nextRide);
    static void loadAppState(int& nextDriver, int& nextRider, int& nextRide);

    static void saveUserAccounts(HashMap<string, UserAccount>& accounts);
    static void loadUserAccounts(HashMap<string, UserAccount>& accounts);

    static void saveDrivers(HashMap<int, Driver>& drivers);
    static void loadDrivers(HashMap<int, Driver>& drivers);

    static void saveRiders(HashMap<int, Rider>& riders);
    static void loadRiders(HashMap<int, Rider>& riders);

    static void saveRides(HashMap<int, Ride>& rides);
    static void loadRides(HashMap<int, Ride>& rides, HashMap<int, Rider>& riders, HashMap<int, Driver>& drivers);
    static void saveRouteCache(HashMap<string, vector<int>>& cache);
    static void loadRouteCache(HashMap<string, vector<int>>& cache);
};

#endif