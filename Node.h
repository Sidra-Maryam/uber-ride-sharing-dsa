#ifndef NODE_H
#define NODE_H

#include <string>
using namespace std;

enum NodeType { ROAD, BUILDING, RESTRICTED, HIGHWAY, PARK };
enum CityZone { DOWNTOWN, RESIDENTIAL, INDUSTRIAL, SUBURBS };

struct Node {
    int id, x, y;
    NodeType type;
    CityZone zone;
    
    Node() : id(-1), x(0), y(0), type(ROAD), zone(DOWNTOWN) {}
    Node(int id, int x, int y, NodeType type, CityZone zone) 
        : id(id), x(x), y(y), type(type), zone(zone) {}
    
    bool isAccessible() const { return (type == ROAD || type == HIGHWAY); }
};

#endif