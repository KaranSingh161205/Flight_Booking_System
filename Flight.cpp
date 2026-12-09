#ifndef FLIGHT_CPP
#define FLIGHT_CPP

#include "Seat.cpp"
#include "Passenger.cpp"
#include "SeatException.cpp"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
using namespace std;

class Flight {
private:
    string flightCode;
    string route;
    Seat seatGrid[6][4];
    Passenger passengers[24];
    int passengerCount;

    string toUpperCase(string s) const {
        for (int i = 0; i < (int)s.length(); i++) {
            if (s[i] >= 'a' && s[i] <= 'z') {
                s[i] = s[i] - 32;
            }
        }
        return s;
    }

    Seat* findSeat(string sNo) {
        sNo = toUpperCase(sNo);
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 4; j++) {
                if (seatGrid[i][j].getSeatNo() == sNo) {
                    return &seatGrid[i][j];
                }
            }
        }
        return NULL;
    }

    int findPassengerIndex(string pId) const {
        pId = toUpperCase(pId);
        for (int i = 0; i < passengerCount; i++) {
            if (passengers[i].getId() == pId) {
                return i;
            }
        }
        return -1;
    }

    Seat* findEmptyBusinessSeat() {
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 4; j++) {
                if (seatGrid[i][j].getBookedStatus() == false) {
                    return &seatGrid[i][j];
                }
            }
        }
        return NULL;
    }

public:
    Flight(string code, string rt) {
        this->flightCode = code;
        this->route = rt;
        this->passengerCount = 0;

        char cols[4] = {'A', 'B', 'C', 'D'};
        for (int i = 0; i < 6; i++) {
            string cabin = (i < 2) ? "Business" : "Economy";
            double fare = (i < 2) ? 15000 : 5500;

            for (int j = 0; j < 4; j++) {
                string sNo = to_string(i + 1) + cols[j];
                seatGrid[i][j].setDetails(sNo, cabin, fare);
            }
        }
    }

    void displaySeatMap() const {
        cout << "\n==============================================\n";
        cout << "  FLIGHT: " << flightCode << "  |  ROUTE: " << route << "\n";
        cout << "==============================================\n";
        cout << "Legend: [1A] Available   [XX] Booked\n\n";

        cout << "--- BUSINESS CLASS (Rs. 15000) ---\n";
        for (int i = 0; i < 6; i++) {
            if (i == 2) {
                cout << "\n--- ECONOMY CLASS (Rs. 5500) ---\n";
            }

            cout << "Row " << (i + 1) << " : ";
            for (int j = 0; j < 4; j++) {
                if (j == 2) {
                    cout << "   ";
                }

                if (seatGrid[i][j].getBookedStatus() == true) {
                    cout << "[ XX ] ";
                } else {
                    cout << "[ " << seatGrid[i][j].getSeatNo() << " ] ";
                }
            }
            cout << "\n";
        }
        cout << "==============================================\n";
    }

    void displayPassengers() const {
        cout << "\n--- PASSENGER LIST (" << flightCode << ") ---\n";
        cout << "Total Active Bookings: " << Passenger::getTotalBookings() << "\n";

        if (passengerCount == 0) {
            cout << "No bookings found.\n";
            return;
        }

        cout << left << setw(10) << "ID"
             << setw(20) << "Name"
             << setw(10) << "Seat"
             << setw(12) << "Paid (Rs.)" << "\n";
        cout << "------------------------------------------------\n";

        for (int i = 0; i < passengerCount; i++) {
            cout << left << setw(10) << passengers[i].getId()
                 << setw(20) << passengers[i].getName()
                 << setw(10) << passengers[i].getSeatNo()
                 << passengers[i].getPaidAmount() << "\n";
        }
    }

    void bookTicket(string pId, string pName, string sNo) {
        pId = toUpperCase(pId);

        if (findPassengerIndex(pId) != -1) {
            throw SeatException("Passenger ID " + pId + " already exists!");
        }

        Seat* seat = findSeat(sNo);
        if (seat == NULL) {
            throw SeatException("Invalid seat number: " + toUpperCase(sNo));
        }

        seat->bookSeat(pId);
        passengers[passengerCount] = Passenger(pId, pName, seat->getSeatNo(), seat->getFare());
        passengerCount++;
        Passenger::incrementBookings();

        cout << "Success! Seat " << seat->getSeatNo() << " (" << seat->getCabin()
             << ") booked for " << pName << ". Fare: Rs. " << seat->getFare() << "\n";
    }

    void upgradeSeat(string currentSeatNo, string targetSeatNo) {
        Seat* currSeat = findSeat(currentSeatNo);
        Seat* targetSeat = findSeat(targetSeatNo);

        if (currSeat == NULL || targetSeat == NULL) {
            throw SeatException("Invalid seat number entered.");
        }
        if (currSeat->getBookedStatus() == false) {
            throw SeatException("Seat " + currSeat->getSeatNo() + " is empty!");
        }
        if (currSeat->getCabin() == "Business") {
            throw SeatException("Seat " + currSeat->getSeatNo() + " is already in Business Class.");
        }
        if (targetSeat->getCabin() != "Business") {
            throw SeatException("Target seat " + targetSeat->getSeatNo() + " is not Business Class.");
        }
        if (targetSeat->getBookedStatus() == true) {
            throw SeatException("Target seat " + targetSeat->getSeatNo() + " is already booked!");
        }

        string pId = currSeat->getPassengerId();
        int idx = findPassengerIndex(pId);
        double fareDiff = targetSeat->getFare() - currSeat->getFare();

        currSeat->freeSeat();
        targetSeat->bookSeat(pId);
        passengers[idx].updateSeat(targetSeat->getSeatNo(), fareDiff);

        cout << "Upgraded " << passengers[idx].getName() << " from "
             << currSeat->getSeatNo() << " to " << targetSeat->getSeatNo()
             << " | Extra Fare Paid: Rs. " << fareDiff << "\n";
    }

    void upgradeSeat(string pId) {
        int idx = findPassengerIndex(pId);
        if (idx == -1) {
            throw SeatException("Passenger ID " + toUpperCase(pId) + " not found!");
        }

        Seat* currSeat = findSeat(passengers[idx].getSeatNo());
        if (currSeat->getCabin() == "Business") {
            throw SeatException(passengers[idx].getName() + " is already in Business Class.");
        }

        Seat* freeBusSeat = findEmptyBusinessSeat();
        if (freeBusSeat == NULL) {
            throw SeatException("No empty Business Class seats available!");
        }

        upgradeSeat(currSeat->getSeatNo(), freeBusSeat->getSeatNo());
    }

    void saveToFile() const {
        ofstream fout("flight_bookings.txt", ios::out);
        if (!fout) {
            throw SeatException("Unable to open flight_bookings.txt for writing!");
        }

        fout << "================================================\n";
        fout << "  FLIGHT MANIFEST: " << flightCode << " (" << route << ")\n";
        fout << "  Total Bookings: " << Passenger::getTotalBookings() << "\n";
        fout << "================================================\n";

        if (passengerCount == 0) {
            fout << "No passengers booked yet.\n";
        } else {
            fout << left << setw(10) << "ID"
                 << setw(20) << "Name"
                 << setw(10) << "Seat"
                 << setw(12) << "Paid (Rs.)" << "\n";
            fout << "------------------------------------------------\n";

            for (int i = 0; i < passengerCount; i++) {
                fout << left << setw(10) << passengers[i].getId()
                     << setw(20) << passengers[i].getName()
                     << setw(10) << passengers[i].getSeatNo()
                     << passengers[i].getPaidAmount() << "\n";
            }
        }

        fout.close();
        cout << "Saved passenger manifest to 'flight_bookings.txt' successfully.\n";
    }

    void readFromFile() const {
        ifstream fin("flight_bookings.txt", ios::in);
        if (!fin) {
            throw SeatException("No saved file found! Save bookings first (Option 7).");
        }

        cout << "\n>>> Reading from 'flight_bookings.txt' <<<\n";
        string line;
        while (getline(fin, line)) {
            cout << line << "\n";
        }
        fin.close();
    }
};

#endif