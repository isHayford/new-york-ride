# New York Ride — Simple Ride-Sharing Simulator (C++)

##  Overview
**New York Ride** is a simplified simulation of a ride-sharing system inspired by Uber and Lyft.  
The program manages drivers and riders, handles ride requests and cancellations, and assigns the closest available driver using the **Haversine formula** for real-world distance calculation.

This project was originally a class assignment, but I **expanded it further** to include additional features such as driver removal by rating threshold and ride tracking.

---

## Features
- Store and manage driver and rider data using **C++ `std::list`**.
- Support **ride requests** and **cancellations** from both riders and drivers.
- Automatically assign the **closest driver** with the matching vehicle type.
- Calculate real-world distances using the **Haversine formula**.
- Validate rider and driver states (e.g., `Available`, `On_the_way_to_pickup`, `During_the_trip`).
- Handle input errors for invalid phone numbers and account states.
- **Extended features added by me:**
  - Remove drivers with ratings below a chosen threshold.
  - Search and monitor active rides or specific users.

---

## Tech Stack
- **Language:** C++
- **Libraries:** `<list>`, `<fstream>`, `<cmath>`
- **Concepts Used:** Linked Lists, File I/O, Operator Overloading, OOP, Algorithms

---

##  Example Command
```bash
nyride.exe drivers.txt riders.txt output0.txt output1.txt output2.txt 301-144-6533 request