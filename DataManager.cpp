#include "DataManager.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <iostream>
using namespace std;

void DataManager::saveAppState(int nextDriver, int nextRider, int nextRide) {
	ofstream fs("app_state.txt");
	if (fs) {
		fs << nextDriver << " " << nextRider << " " << nextRide << "\n";
		fs.close();
	}
}

void DataManager::loadAppState(int& nextDriver, int& nextRider, int& nextRide) {
	ifstream fs("app_state.txt");
	if (fs) {
		fs >> nextDriver >> nextRider >> nextRide;
		fs.close();
	} else {
		nextDriver = 1;
		nextRider = 1;
		nextRide = 1;
	}
}

void DataManager::saveUserAccounts(HashMap<string, UserAccount>& accounts) {
	ofstream fa("user_accounts.csv");
	if (fa) {
		fa << "username,password,userId,userType\n";
		for (auto it = accounts.begin(); it != accounts.end(); ++it) {
			auto& entry = *it;
			UserAccount& acc = entry.value;
			fa << acc.username << "," << acc.password << "," 
			   << acc.userId << "," << acc.userType << "\n";
		}
		fa.close();
	}
}

void DataManager::loadUserAccounts(HashMap<string, UserAccount>& accounts) {
	ifstream fa("user_accounts.csv");
	if (!fa) return;
    
	string line;
	getline(fa, line);
	while (getline(fa, line)) {
		stringstream ss(line);
		string tok;
		vector<string> cols;
		while (getline(ss, tok, ',')) cols.push_back(tok);
		if (cols.size() >= 4) {
			UserAccount acc(cols[0], cols[1], stoi(cols[2]), cols[3]);
			accounts.insert(cols[0], acc);
		}
	}
	fa.close();
}

void DataManager::saveDrivers(HashMap<int, Driver>& drivers) {
	ofstream fd("drivers.csv");
	if (fd) {
		fd << "id,name,node,status,earnings,rating,rides\n";
		for (auto it = drivers.begin(); it != drivers.end(); ++it) {
			auto& entry = *it;
			Driver& d = entry.value;
			fd << d.getDriverId() << "," << d.getName() << "," << d.getCurrentNode() << "," 
			   << d.getStatus() << "," << d.getTotalEarnings() << "," 
			   << d.getRating() << "," << d.getTotalRides() << "\n";
		}
		fd.close();
	}
}

void DataManager::loadDrivers(HashMap<int, Driver>& drivers) {
	ifstream fd("drivers.csv");
	if (!fd) return;
    
	string line;
	getline(fd, line);
	while (getline(fd, line)) {
		stringstream ss(line);
		string tok;
		vector<string> cols;
		while (getline(ss, tok, ',')) cols.push_back(tok);
		if (cols.size() >= 7) {
			int id = stoi(cols[0]);
			Driver d(id, cols[1], stoi(cols[2]));
			d.setStatus((DriverStatus)stoi(cols[3]));
			d.addEarnings(stod(cols[4]));
			d.setRating(stod(cols[5]));
			int totalRides = stoi(cols[6]);
			for (int i = 0; i < totalRides; i++) d.completeRide();
			drivers.insert(id, d);
		}
	}
	fd.close();
}

void DataManager::saveRiders(HashMap<int, Rider>& riders) {
	ofstream fr("riders.csv");
	if (fr) {
		fr << "id,name,node,rides,spent\n";
		for (auto it = riders.begin(); it != riders.end(); ++it) {
			auto& entry = *it;
			Rider& r = entry.value;
			fr << r.getRiderId() << "," << r.getName() << "," << r.getCurrentNode() << "," 
			   << r.getRideHistory().size() << "," << r.getTotalSpent() << "\n";
		}
		fr.close();
	}
}

void DataManager::loadRiders(HashMap<int, Rider>& riders) {
	ifstream fr("riders.csv");
	if (!fr) return;
    
	string line;
	getline(fr, line);
	while (getline(fr, line)) {
		stringstream ss(line);
		string tok;
		vector<string> cols;
		while (getline(ss, tok, ',')) cols.push_back(tok);
		if (cols.size() >= 5) {
			int id = stoi(cols[0]);
			Rider r(id, cols[1], stoi(cols[2]));
			r.addSpending(stod(cols[4]));
			riders.insert(id, r);
		} else if (cols.size() >= 3) {
			// Backward compatibility for older rider.csv format: id,name,node
			int id = stoi(cols[0]);
			Rider r(id, cols[1], stoi(cols[2]));
			r.addSpending(0.0);
			riders.insert(id, r);
		}
	}
	fr.close();
}

void DataManager::saveRides(HashMap<int, Ride>& rides) {
	ofstream fride("rides.csv");
	if (fride) {
		fride << "rideId,riderId,driverId,pickup,destination,status,distance,duration,fare,route\n";
		for (auto it = rides.begin(); it != rides.end(); ++it) {
			auto& entry = *it;
			Ride& r = entry.value;
			fride << r.getRideId() << "," << r.getRiderId() << "," << r.getDriverId() << "," 
				  << r.getPickupNode() << "," << r.getDestinationNode() << "," << r.getStatus() << "," 
				  << r.getDistance() << "," << r.getDuration() << "," << r.getFare() << ",";
            
			vector<int> route = r.getRoute();
			for (size_t i = 0; i < route.size(); i++) {
				fride << route[i];
				if (i < route.size() - 1) fride << ";";
			}
			fride << "\n";
		}
		fride.close();
	}
}

void DataManager::loadRides(HashMap<int, Ride>& rides, HashMap<int, Rider>& riders, HashMap<int, Driver>& drivers) {
	ifstream fride("rides.csv");
	if (!fride) return;
    
	string line;
	getline(fride, line);
	while (getline(fride, line)) {
		stringstream ss(line);
		string tok;
		vector<string> cols;
		while (getline(ss, tok, ',')) cols.push_back(tok);
		if (cols.size() >= 10) {
			int rideId = stoi(cols[0]);
			Ride r(rideId, stoi(cols[1]), stoi(cols[2]), stoi(cols[3]), stoi(cols[4]));
			r.setStatus((RideStatus)stoi(cols[5]));
			r.setDistance(stod(cols[6]));
			r.setDuration(stod(cols[7]));
            
			vector<int> route;
			stringstream routeSS(cols[9]);
			string nodeStr;
			while (getline(routeSS, nodeStr, ';')) {
				if (!nodeStr.empty()) route.push_back(stoi(nodeStr));
			}
			r.setRoute(route);
			r.calculateFare(5.0, 2.0, 0.5);
            
			rides.insert(rideId, r);

			// Rebuild rider history from rides data so display/spending works after reload
			int riderId = r.getRiderId();
			if (riders.contains(riderId)) {
				riders.get(riderId).addRideToHistory(rideId);
			}

			// Rebuild driver stats/state from ride data
			int driverId = r.getDriverId();
			if (drivers.contains(driverId)) {
				Driver& d = drivers.get(driverId);
				if (r.getStatus() == COMPLETED) {
					d.addEarnings(r.getFare());
					d.completeRide();
					d.setCurrentNode(r.getDestinationNode());
				} else if (r.getStatus() == IN_PROGRESS) {
					d.setStatus(BUSY);
					d.setCurrentNode(r.getPickupNode());
				} else if (r.getStatus() == PENDING) {
					d.setStatus(EN_ROUTE);
					d.setCurrentNode(r.getPickupNode());
				}
			} else {
				cerr << "Warning: ride " << rideId << " references missing driver " << driverId << "\n";
			}
		}
	}
	fride.close();
}

void DataManager::saveRouteCache(HashMap<string, vector<int>>& cache) {
	ofstream fc("routes_cache.txt");
	if (fc) {
		for (auto it = cache.begin(); it != cache.end(); ++it) {
			auto& entry = *it;
			fc << entry.key << ":";
			for (size_t i = 0; i < entry.value.size(); i++) {
				fc << entry.value[i];
				if (i < entry.value.size() - 1) fc << ";";
			}
			fc << "\n";
		}
		fc.close();
	}
}

void DataManager::loadRouteCache(HashMap<string, vector<int>>& cache) {
	ifstream fc("routes_cache.txt");
	if (!fc) return;
    
	string line;
	while (getline(fc, line)) {
		size_t colonPos = line.find(':');
		if (colonPos != string::npos) {
			string key = line.substr(0, colonPos);
			string routeStr = line.substr(colonPos + 1);
            
			vector<int> route;
			stringstream ss(routeStr);
			string nodeStr;
			while (getline(ss, nodeStr, ';')) {
				if (!nodeStr.empty()) route.push_back(stoi(nodeStr));
			}
			cache.insert(key, route);
		}
	}
	fc.close();
}
