#ifndef EDGE_H
#define EDGE_H

struct Edge {
    int to;
    double distance, time;
    
    Edge() : to(-1), distance(0.0), time(0.0) {}
    Edge(int to, double distance, double time) : to(to), distance(distance), time(time) {}
};

#endif