#ifndef SEAT_EXCEPTION_CPP
#define SEAT_EXCEPTION_CPP

#include <string>
using namespace std;

class SeatException {
    string message;

public:
    SeatException(string msg) {
        this->message = msg;
    }

    string getMessage() const {
        return message;
    }
};

#endif