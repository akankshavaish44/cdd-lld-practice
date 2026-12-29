#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

class Vehicle {
public:
    string licenseplate;
    int spaceoccupy;
    int ratePerUnitPerMinute;

    Vehicle(string plate, int spaces, int rate) {
        licenseplate = plate;
        spaceoccupy = spaces;
        ratePerUnitPerMinute = rate;
    }
};

class Car : public Vehicle {
public:
    Car(string plate) : Vehicle(plate, 4, 20) {}
};

class Motorcycle : public Vehicle {
public:
    Motorcycle(string plate) : Vehicle(plate, 2, 10) {}
};

class Largevehicle : public Vehicle {
public:
    Largevehicle(string plate) : Vehicle(plate, 6, 40) {}
};

class ParkingLot {
private:
    struct ParkingRecord {
        string licensePlate;
        int reservedunit;
        int entrymin;
        int ratePerUnitPerMinute;
        int startIndex;
    };

    unordered_map<int, ParkingRecord> bookings;
    vector<int> occupiedBy;  // Each entry is 0 (free) or a booking ID.
    int nextbookingid = 1;

    int findFreeBlock(int requiredUnits) {
        int consecutiveFree = 0;
        int totalUnits = static_cast<int>(occupiedBy.size());

        for (int i = 0; i < totalUnits; ++i) {
            if (occupiedBy[i] != 0) {
                consecutiveFree = 0;
                continue;
            }

            ++consecutiveFree;
            if (consecutiveFree == requiredUnits) {
                return i - requiredUnits + 1;
            }
        }

        return -1;
    }

public:
    int availablespace;

    ParkingLot(int capacity) {
        occupiedBy = vector<int>(capacity, 0);
        availablespace = capacity;
    }

    pair<int, int> park(Vehicle& vehicle, int entryminute) {
        int requiredunit = vehicle.spaceoccupy;
        if (requiredunit > availablespace) {
            return {0, 0};
        }

        int startIndex = findFreeBlock(requiredunit);
        if (startIndex == -1) {
            return {0, 0};
        }

        int bookingID = nextbookingid;
        bookings[bookingID] = {
            vehicle.licenseplate, requiredunit, entryminute,
            vehicle.ratePerUnitPerMinute, startIndex
        };

        for (int i = startIndex; i < startIndex + requiredunit; ++i) {
            occupiedBy[i] = bookingID;
        }

        ++nextbookingid;
        availablespace -= requiredunit;
        return {bookingID, requiredunit};
    }

    long long unpark(int bookingID, int exitmin) {
        auto booking = bookings.find(bookingID);
        if (booking == bookings.end()) {
            return 0;
        }

        ParkingRecord record = booking->second;
        if (exitmin < record.entrymin) {
            return 0;
        }

        long long minutes = static_cast<long long>(exitmin) - record.entrymin;
        long long charges = minutes * record.reservedunit * record.ratePerUnitPerMinute;

        int endIndex = record.startIndex + record.reservedunit;
        for (int i = record.startIndex; i < endIndex; ++i) {
            occupiedBy[i] = 0;
        }

        availablespace += record.reservedunit;
        bookings.erase(booking);
        return charges;
    }
};

int main() {
    ParkingLot lot(12);
    Car carA("KA01AB1234");
    Motorcycle bike("KA02CD5678");
    Car carB("KA03EF9012");
    Car carC("KA04GH3456");

    lot.park(carA, 600);                   // Units 1 to 4
    auto bikeBooking = lot.park(bike, 600); // Units 5 to 6
    auto carBBooking = lot.park(carB, 600); // Units 7 to 10

    long long bikeFee = lot.unpark(bikeBooking.first, 610);
    cout << "Bike fee: " << bikeFee << '\n';
    cout << "Free units: " << lot.availablespace << '\n';

    auto carAttempt = lot.park(carC, 610);
    cout << "Car attempt: {" << carAttempt.first << ", " << carAttempt.second << "}\n";

    lot.unpark(carBBooking.first, 615);
    auto carBooking = lot.park(carC, 615);
    cout << "Car booking after car B leaves: {" << carBooking.first
         << ", " << carBooking.second << "}\n";
    return 0;
}