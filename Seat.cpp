#ifndef SEAT_CPP
#define SEAT_CPP

#include "SeatException.cpp"
#include <string>
using namespace std;

class Seat {
private:
    string seatNo;
    string cabin;
    double fare;
    bool isBooked;
    string passengerId;

public:
    Seat(string sNo = "", string cType = "Economy", double price = 5500) {
        this->seatNo = sNo;
        this->cabin = cType;
        this->fare = price;
        this->isBooked = false;
        this->passengerId = "";
    }

    void setDetails(string sNo, string cType, double price);

    inline string getSeatNo() const { return seatNo; }
    inline string getCabin() const { return cabin; }
    inline double getFare() const { return fare; }
    inline bool getBookedStatus() const { return isBooked; }
    inline string getPassengerId() const { return passengerId; }

    void bookSeat(string pId);
    void freeSeat();
};

void Seat::setDetails(string sNo, string cType, double price) {
    this->seatNo = sNo;
    this->cabin = cType;
    this->fare = price;
    this->isBooked = false;
    this->passengerId = "";
}

void Seat::bookSeat(string pId) {
    if (isBooked == true) {
        throw SeatException("Seat " + seatNo + " is already booked!");
    }
    isBooked = true;
    passengerId = pId;
}

void Seat::freeSeat() {
    isBooked = false;
    passengerId = "";
}

#endif