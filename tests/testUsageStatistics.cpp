#include "CourtManager.h"
#include "BookingList.h"
#include <cassert>
#include <sstream>

void checkStatistics(CourtManager &manager, BookingList &list,
                     string date, int scheduled, int booked,
                     int available, int maintenance, string utilization)
{
    ostringstream output;
    streambuf *original = cout.rdbuf(output.rdbuf());
    manager.showUsageStatistics(date, list);
    cout.rdbuf(original);
    string result = output.str();
    cout << result;
    assert(result.find("Total Scheduled Slots: " + to_string(scheduled) + "\n") != string::npos);
    assert(result.find("Total Booked Slots: " + to_string(booked) + "\n") != string::npos);
    assert(result.find("Total Available Slots: " + to_string(available) + "\n") != string::npos);
    assert(result.find("Total Maintenance Slots: " + to_string(maintenance) + "\n") != string::npos);
    assert(result.find("Booking Utilization: " + utilization + "%") != string::npos);
}

int main()
{
    CourtManager manager;
    BookingList list;
    checkStatistics(manager, list, "2026-12-2", 120, 0, 120, 0, "0.00");
    cout << "Test 1 passed.\n";

    Booking a = {"B0001", "A25CS0001", "Ali", "0123456789", 1, 1, "2026-12-2", "09:00"};
    Booking b = a;
    b.bookingID = "B0002";
    b.startTime = "10:00";
    Booking c = a;
    c.bookingID = "B0003";
    c.hall = 2;
    c.courtNo = 3;
    c.startTime = "11:00";
    list.InsertNode(a);
    list.InsertNode(b);
    list.InsertNode(c);
    manager.setMaintenance(1, 3, true);
    checkStatistics(manager, list, "2026-12-2", 120, 3, 102, 15, "2.86");
    cout << "Test 2 passed.\n";

    checkStatistics(manager, list, "2026-12-1", 80, 0, 70, 10, "0.00");
    cout << "Test 3 passed.\n";

    for (int hall = 1; hall <= 2; hall++)
        for (int court = 1; court <= 4; court++)
            manager.setMaintenance(hall, court, true);
    checkStatistics(manager, list, "2026-12-2", 120, 0, 0, 120, "0.00");
    cout << "Test 4 passed.\n";

    ostringstream output;
    streambuf *original = cout.rdbuf(output.rdbuf());
    manager.showUsageStatistics("2026-12-9", list);
    cout.rdbuf(original);
    cout << output.str();
    assert(output.str().find("Invalid booking date.") != string::npos);
    cout << "Test 5 passed.\nAll tests passed.\n";
}