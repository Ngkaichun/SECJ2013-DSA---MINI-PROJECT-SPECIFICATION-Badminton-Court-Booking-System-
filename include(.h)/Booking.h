// Shared data structures and constants used by every module.
#ifndef BOOKING_H
#define BOOKING_H

#include <string>
using namespace std;

// Constants shared by all files
const int MAX_SLOTS_PER_DAY = 3;    // booking limit per student per day
const int MAX_BOOKINGS = 200;       // size of the arrays used for searching and sorting
const int ADMIN_PIN = 1234;         // fixed admin PIN
const int NUM_HALLS = 2;            // Sports Hall 1 and Sports Hall 2
const int COURTS_PER_HALL = 4;      // courts in each hall

// One booking = one court for one 50-minute slot
class Booking
{
    public:
        string bookingID;       // e.g. B0001
        string matricNo;        // e.g. A25CS0290
        string studentName;     // may contain spaces (read with getline)
        string phoneNo;         // e.g. 0123456789
        int hall;               // 1 or 2
        int courtNo;            // 1 to 4
        string date;            // YYYY-MM-DD
        string startTime;       // HH:MM, 24-hour; slot ends at HH:50
};

#endif