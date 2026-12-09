# Flight Seat Map Selection & Upgrade Manager

A console-based Object-Oriented Programming (OOP) mini-project written in C++ that simulates an airline cabin seat booking and class-upgrade system. Built strictly around the **Rajasthan Technical University (RTU) 3CS4-06: Object Oriented Programming** syllabus.

---

## Project Details
- **Student Name:** Karan Singh
- **Roll Number:** 25EACIT012
- **Branch:** Information Technology (II Year – III Semester)
- **College:** Arya College of Engineering, Jaipur
- **Subject:** Object Oriented Programming (3CS4-06)

---

## Features
- **Visual Cabin Seat Map:** Displays a 24-seat aircraft layout (`6 rows × 4 columns`) divided into **Business Class** (Rows 1–2, Rs. 15,000) and **Economy Class** (Rows 3–6, Rs. 5,500) with real-time `[XX]` booked indicators.
- **Seat Booking & Validation:** Prevents duplicate passenger IDs, invalid seat numbers, and double-booking of already occupied seats.
- **Overloaded Class Upgrades:**
  - **Manual Target Upgrade (`upgradeSeat(currentSeat, targetSeat)`):** Moves an Economy passenger to a chosen Business seat and calculates the fare difference (Rs. 9,500).
  - **Auto-Assign Upgrade (`upgradeSeat(passengerId)`):** Finds the first available Business Class seat using the passenger's ID and upgrades them automatically.
- **Passenger Manifest:** Displays all active bookings along with total booking counts tracked via static class members.
- **Persistent File Storage:** Saves and reads the formatted flight manifest from `flight_bookings.txt`.
- **Built-in Demo Mode:** Includes an automated test runner (`Option 6`) to demonstrate bookings, upgrades, exception handling, and file saving in one click.

---

## Folder Structure
The project is organized into five `.cpp` modules without separate header files:

```text
FlightSeatManager/
├── SeatException.cpp   # Custom exception class for booking & upgrade errors
├── Seat.cpp            # Seat class managing seat number, cabin, fare, and status
├── Passenger.cpp       # Passenger class with static booking counter and destructor
├── Flight.cpp          # Core flight logic, 2D seat grid, overloaded upgrades, & file I/O
└── main.cpp            # Menu-driven console interface and sample test runner
