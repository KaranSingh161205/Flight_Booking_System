#include "Flight.cpp"
#include "SeatException.cpp"
#include <iostream>
#include <string>
using namespace std;

void runSampleTest(Flight& f) {
    cout << "\n>>> Running Sample Test Cases <<<\n";
    try {
        f.bookTicket("P101", "Aarav Sharma", "3A");
        f.bookTicket("P102", "Priya Verma", "4C");
        f.bookTicket("P103", "Rohan Mehta", "1A");
        f.displaySeatMap();

        f.upgradeSeat("3A", "1B");
        f.upgradeSeat("P102");

        f.bookTicket("P104", "Neha Gupta", "1B");
    } catch (SeatException e) {
        cout << "[Exception Caught] " << e.getMessage() << "\n";
    }

    f.displaySeatMap();
    f.displayPassengers();
    f.saveToFile();
}

int main() {
    Flight flight("AI-202", "JAI -> DEL");
    int choice;

    do {
        cout << "\n====== FLIGHT SEAT & UPGRADE MANAGER ======\n";
        cout << "1. View Seat Map\n";
        cout << "2. Book a Seat\n";
        cout << "3. Upgrade by Seat Number\n";
        cout << "4. Upgrade by Passenger ID (Auto)\n";
        cout << "5. View Passenger List\n";
        cout << "6. Run Sample Demo\n";
        cout << "7. Save Bookings to File (flight_bookings.txt)\n";
        cout << "8. Read Saved File\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;
        if (cin.fail()) {
            cout << "Invalid input! Please enter a number (1-9).\n";
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
            continue;
        }
        cin.ignore(1000, '\n');

        try {
            switch (choice) {
                case 1:
                    flight.displaySeatMap();
                    break;

                case 2: {
                    string id, name, seat;
                    cout << "Enter Passenger ID (e.g. P101): ";
                    getline(cin, id);
                    cout << "Enter Passenger Name: ";
                    getline(cin, name);
                    cout << "Enter Seat Number (e.g. 3A): ";
                    getline(cin, seat);
                    flight.bookTicket(id, name, seat);
                    break;
                }

                case 3: {
                    string oldSeat, newSeat;
                    cout << "Enter Current Economy Seat (e.g. 3A): ";
                    getline(cin, oldSeat);
                    cout << "Enter Target Business Seat (e.g. 1B): ";
                    getline(cin, newSeat);
                    flight.upgradeSeat(oldSeat, newSeat);
                    break;
                }

                case 4: {
                    string id;
                    cout << "Enter Passenger ID: ";
                    getline(cin, id);
                    flight.upgradeSeat(id);
                    break;
                }

                case 5:
                    flight.displayPassengers();
                    break;

                case 6:
                    runSampleTest(flight);
                    break;

                case 7:
                    flight.saveToFile();
                    break;

                case 8:
                    flight.readFromFile();
                    break;

                case 9:
                    cout << "Exiting program. Thank you!\n";
                    break;

                default:
                    cout << "Invalid choice! Select between 1 and 9.\n";
            }
        } catch (SeatException e) {
            cout << "[Error] " << e.getMessage() << "\n";
        }

    } while (choice != 9);

    return 0;
}