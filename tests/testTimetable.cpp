#include "CourtManager.h"
#include "BookingList.h"
#include <cassert>
#include <sstream>

int main()
{
    CourtManager manager;
    BookingList bookingList;
    string weekday = "2026-12-2";
    string weekend = "2026-12-1";

    // Test 1: Date validation
    assert(manager.isValidDate(weekday));
    assert(manager.isValidDate(weekend));
    assert(manager.isValidDate("2026-12-8"));
    assert(!manager.isValidDate("2026-12-9"));
    cout << "Test 1: Date validation passed." << endl;

    // Test 2: Weekday time validation
    assert(manager.isValidTime(weekday, "08:00"));
    assert(manager.isValidTime(weekday, "13:00"));
    assert(manager.isValidTime(weekday, "22:00"));
    assert(!manager.isValidTime(weekday, "23:00"));
    assert(!manager.isValidTime(weekday, "09:30"));
    cout << "Test 2: Weekday time validation passed." << endl;

    // Test 3: Weekend time validation
    assert(manager.isValidTime(weekend, "08:00"));
    assert(manager.isValidTime(weekend, "12:00"));
    assert(manager.isValidTime(weekend, "14:00"));
    assert(manager.isValidTime(weekend, "18:00"));
    assert(!manager.isValidTime(weekend, "13:00"));
    assert(!manager.isValidTime(weekend, "19:00"));
    assert(!manager.isValidTime("2026-12-9", "08:00"));
    cout << "Test 3: Weekend time validation passed." << endl;

    // Test 4: Display booking dates
    manager.displayBookingDates();

    // Test 5: Prepare booked and maintenance courts
    Booking b = {"B0001", "A25CS0001", "Ali", "0123456789",
                 1, 2, weekday, "09:00"};
    bookingList.InsertNode(b);
    manager.setMaintenance(1, 3, true);
    assert(bookingList.isSlotTaken(1, 2, weekday, "09:00"));

    // Capture timetable output for automatic verification
    ostringstream output;
    streambuf* original = cout.rdbuf(output.rdbuf());
    manager.showTimetable(weekday, bookingList);
    cout.rdbuf(original);
    string weekdayOutput = output.str();
    cout << weekdayOutput;
    istringstream rows(weekdayOutput);
    string line;
    int count = 0;
    bool checked = false;
    while (getline(rows, line))
    {
        if (line.size() > 11 && line[2] == ':' && line[5] == '-')
        {
            count++;
            if (line.substr(0, 5) == "09:00")
            {
                istringstream row(line);
                string time, a, bStatus, m, status;
                row >> time >> a >> bStatus >> m;
                assert(a == "A" && bStatus == "B" && m == "M");
                for (int i = 0; i < 5; i++)
                {
                    row >> status;
                    assert(status == "A");
                }
                checked = true;
            }
        }
    }
    assert(checked && count == 15);
    cout << "Test 5: Weekday timetable and A/B/M passed." << endl;

    // Test 6: Weekend timetable
    output.str("");
    output.clear();
    original = cout.rdbuf(output.rdbuf());
    manager.showTimetable(weekend, bookingList);
    cout.rdbuf(original);
    cout << output.str();
    istringstream weekendRows(output.str());
    count = 0;
    while (getline(weekendRows, line))
    {
        if (line.size() > 11 && line[2] == ':' && line[5] == '-')
        {
            count++;
            assert(line.substr(0, 5) != "13:00");
        }
    }
    assert(count == 10);
    cout << "Test 6: Weekend timetable passed." << endl;

    // Test 7: Invalid date
    output.str("");
    output.clear();
    original = cout.rdbuf(output.rdbuf());
    manager.showTimetable("2026-12-9", bookingList);
    cout.rdbuf(original);
    cout << output.str();
    assert(output.str().find("Invalid booking date.") != string::npos);
    cout << "Test 7: Invalid date passed." << endl;
    cout << "All automated tests passed." << endl;
    return 0;
}