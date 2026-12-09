#ifndef PASSENGER_CPP
#define PASSENGER_CPP

#include <string>
using namespace std;

class Passenger {
private:
    string id;
    string name;
    string seatNo;
    double paidAmount;
    static int totalBookings;

public:
    Passenger(string pId = "", string pName = "", string sNo = "None", double amt = 0) {
        this->id = pId;
        this->name = pName;
        this->seatNo = sNo;
        this->paidAmount = amt;
    }

    ~Passenger() {}

    string getId() const { return id; }
    string getName() const { return name; }
    string getSeatNo() const { return seatNo; }
    double getPaidAmount() const { return paidAmount; }

    void updateSeat(string newSeat, double extraAmt) {
        seatNo = newSeat;
        paidAmount = paidAmount + extraAmt;
    }

    static void incrementBookings() {
        totalBookings++;
    }

    static int getTotalBookings() {
        return totalBookings;
    }
};

int Passenger::totalBookings = 0;

#endif