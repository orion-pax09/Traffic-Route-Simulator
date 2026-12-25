# 🚦 Traffic Route Simulator

An interactive traffic and road network management system built using **C++ and a web-based dashboard**. The project simulates a city's road network, manages junctions and roads, and provides route-finding and traffic management operations.

Developed as a collaborative university project, combining Data Structures and Algorithms with a graphical user interface.

## 📸 Project Preview

![Traffic Route Simulator Dashboard](docs/screenshots/dashboard.png)

*Interactive dashboard displaying junctions, roads, vehicles, and routes.*

## ✨ Features

### 🛣️ Network Management
- Add and remove junctions.
- Connect junctions by creating roads.
- Remove existing roads.
- Open and close roads.
- Update road distance and speed limits.
- View network information and statistics.
- Undo the last network operation.

### 🧭 Route Algorithms
- **Dijkstra's Algorithm:** Find the shortest route between junctions.
- **BFS:** Explore reachable junctions.
- **DFS:** Explore the road network.
- **Alternative Route:** Find another route while avoiding a selected road.
- Calculate total route distance.
- Estimate travel time.
- Display detailed route information.
- Check network connectivity.

### 🚑 Vehicle Management
- Register vehicles.
- Assign routes to vehicles.
- Move vehicles between junctions.
- Manage junction queues.
- View vehicle information and status.

### 🚦 Traffic & Congestion Management
- Install and control traffic signals.
- Emergency signal override.
- Manage road capacity.
- Record vehicle entry and exit.
- Monitor road congestion and alerts.
- Find congestion-aware routes.

### 📊 Simulation & Reports
- Monitor vehicle statistics.
- View waiting vehicles and junction statistics.
- Track travel records.
- Display simulation time.

## 🧠 Data Structures & Algorithms

The project applies the following concepts:

| Concept | Application |
|---|---|
| Graphs | Representing junctions and roads |
| Linked Lists | Managing graph connections |
| Hash Tables | Searching junctions |
| Stacks | Undo operations |
| BFS | Reachability analysis |
| DFS | Network exploration |
| Dijkstra | Shortest path calculation |
| Queues | Managing waiting vehicles |

## 🛠️ Technologies Used

- **C++** – Core application and backend logic
- **HTML, CSS, JavaScript** – Web dashboard
- **GCC / G++** – Compilation
- **Winsock (`ws2_32`)** – Windows socket support
- **Git & GitHub** – Version control and collaboration

## ⚙️ Installation & Run Instructions

### Prerequisites

- Windows
- Visual Studio Code (or another code editor)
- GCC/G++ compiler with C++17 support
- PowerShell

### 1. Clone the Repository

```bash
git clone YOUR_GITHUB_REPOSITORY_URL
```

### 2. Open the Project

Open the project folder in VS Code and open a PowerShell terminal.

### 3. Compile the Web Dashboard

Run the following command:

```powershell
g++ -std=c++17 -Wall -Wextra -Iinclude web_backend.cpp (Get-ChildItem src -Filter *.cpp | Where-Object { $_.Name -ne "main.cpp" } | ForEach-Object { $_.FullName }) -lws2_32 -o TrafficRouteWeb.exe
```

### 4. Start the Server

```powershell
.\TrafficRouteWeb.exe
```

### 5. Open the Dashboard

Open your browser and visit:

```text
http://localhost:8080
```

The Traffic Route Simulator dashboard should now be accessible locally.

**To stop the server:** Press `Ctrl + C` in the terminal.

**Note:** Recompile the application whenever you make changes to the C++ backend source files.

## 👥 Contributors

This project was developed collaboratively.

- **Muhammad Hamza Khan** – C++ backend, data structures and algorithms, and route-finding functionality.
- **Samir Husayn** – Web dashboard, GUI and backend contributions.

*Update the contribution descriptions to accurately reflect each person's work.*

## 🚀 Project Status

<badge color="success">Available on GitHub</badge> <badge color="secondary">Local execution</badge>

The project currently runs locally through a web server at `localhost:8080`. It has not yet been deployed publicly.

---

**Built as part of our Software Engineering journey, applying Data Structures and Algorithms to a practical traffic simulation problem.**
