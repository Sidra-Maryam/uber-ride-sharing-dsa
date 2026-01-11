<<<<<<< HEAD
\# 🚗 Uber Ride-Sharing System - DSA Project



A C++ implementation of a ride-sharing system similar to Uber, demonstrating advanced Data Structures and Algorithms.



\## 🎯 Features



\- \*\*Custom Data Structures:\*\*

&nbsp; - HashMap with separate chaining

&nbsp; - LinkedList with iterators

&nbsp; - MinHeap (Binary Heap)

&nbsp; - Graph (Adjacency List)



\- \*\*Pathfinding Algorithms:\*\*

&nbsp; - Dijkstra's Algorithm

&nbsp; - A\* Algorithm with heuristic optimization



\- \*\*Functionality:\*\*

&nbsp; - Driver and Rider registration/login

&nbsp; - Intelligent driver matching

&nbsp; - Shortest path calculation

&nbsp; - Fare calculation

&nbsp; - Route caching

&nbsp; - Data persistence



\## 🛠️ Technologies



\- \*\*Language:\*\* C++17

\- \*\*Build System:\*\* CMake

\- \*\*Data Structures:\*\* All implemented from scratch

\- \*\*Algorithms:\*\* Dijkstra, A\*



\## 📦 Installation



\### Prerequisites

\- C++ Compiler (GCC 7+, Clang 5+, or MSVC 2017+)

\- CMake 3.10+



\### Build Instructions

```bash

\# Clone the repository

git clone https://github.com/YOUR\_USERNAME/uber-ride-sharing-dsa.git

cd uber-ride-sharing-dsa



\# Create build directory

mkdir build

cd build



\# Generate build files

cmake ..



\# Compile

cmake --build .



\# Run

./UberApp       # Linux/Mac

UberApp.exe     # Windows

```



\## 🎮 Usage



1\. \*\*Register as Driver or Rider\*\*

2\. \*\*Login with credentials\*\*

3\. \*\*Riders:\*\* Request rides by entering destination node

4\. \*\*Drivers:\*\* View and complete assigned rides

5\. \*\*Track:\*\* Earnings (drivers) and spending (riders)



\## 📊 Algorithms



\### Dijkstra's Algorithm

\- \*\*Purpose:\*\* Find shortest path from source to all nodes

\- \*\*Time Complexity:\*\* O((V + E) log V)

\- \*\*Use Case:\*\* Finding nearest available driver



\### A\* Algorithm

\- \*\*Purpose:\*\* Heuristic-based shortest path

\- \*\*Time Complexity:\*\* O((V + E) log V)

\- \*\*Heuristic:\*\* Euclidean distance × 1.5

\- \*\*Use Case:\*\* Calculating optimal ride routes



\## 📁 Project Structure

```

DSA\_Project\_/

├── AStar.h/cpp           # A\* algorithm implementation

├── Dijkstra.h/cpp        # Dijkstra's algorithm

├── Graph.h/cpp           # Graph data structure

├── HashMap.h             # Custom HashMap

├── LinkedList.h          # Custom LinkedList

├── MinHeap.h             # Binary MinHeap

├── Driver.h/cpp          # Driver class

├── Rider.h/cpp           # Rider class

├── Ride.h/cpp            # Ride class

├── UberApp.h/cpp         # Main application

├── DataManager.h         # Data persistence

├── InputValidator.h/cpp  # Input validation

├── main.cpp              # Entry point

├── CMakeLists.txt        # Build configuration

└── city\_map.txt          # City road network

```



\## 🎓 DSA Concepts Demonstrated



\- Hash Tables with collision handling

\- Priority Queues (MinHeap)

\- Graph traversal

\- Shortest path algorithms

\- Template programming

\- Iterator patterns

\- Time/Space complexity optimization





\## 📄 License



This project is for educational purposes.





=======
# uber-ride-sharing-dsa
DSA Project - Uber-like Ride Sharing System with Dijkstra &amp; A* algorithms
>>>>>>> 4ae4431ce615decbfdc96973c018ad16bd5bfe84
