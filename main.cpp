#include "UberApp.h"
#include <iostream>
using namespace std;

int main() {
    try {
        UberApp app;
        app.run();
    } catch (...) {
        cerr << "Error: An unexpected error occurred!" << endl;
        return 1;
    }
    return 0;
}