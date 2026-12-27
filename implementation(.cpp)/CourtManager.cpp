#include "CourtManager.h"
#include "BookingList.h"
#include <iomanip>

// Constructor
CourtManager::CourtManager()
{
    // Initialize all courts as open
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            open[i][j] = true;
        }
    }

    // Initialize booking dates
    bookingDates[0] = "2026-12-1"; // sunday
    bookingDates[1] = "2026-12-2"; // monday
    bookingDates[2] = "2026-12-3"; // tuesday
    bookingDates[3] = "2026-12-4"; // wednesday
    bookingDates[4] = "2026-12-5"; // thursday
    bookingDates[5] = "2026-12-6"; // friday
    bookingDates[6] = "2026-12-7"; // saturday
    bookingDates[7] = "2026-12-8"; // sunday

    // Initialize weekday time slots
    weekdaySlots[0] = "08:00";
    weekdaySlots[1] = "09:00";
    weekdaySlots[2] = "10:00";
    weekdaySlots[3] = "11:00";
    weekdaySlots[4] = "12:00";
    weekdaySlots[5] = "13:00";
    weekdaySlots[6] = "14:00";
    weekdaySlots[7] = "15:00";
    weekdaySlots[8] = "16:00";
    weekdaySlots[9] = "17:00";
    weekdaySlots[10] = "18:00";
    weekdaySlots[11] = "19:00";
    weekdaySlots[12] = "20:00";
    weekdaySlots[13] = "21:00";
    weekdaySlots[14] = "22:00";

    // Initialize weekend time slots
    weekendSlots[0] = "08:00";
    weekendSlots[1] = "09:00";
    weekendSlots[2] = "10:00";
    weekendSlots[3] = "11:00";
    weekendSlots[4] = "12:00";
    weekendSlots[5] = "14:00";
    weekendSlots[6] = "15:00";
    weekendSlots[7] = "16:00";
    weekendSlots[8] = "17:00";
    weekendSlots[9] = "18:00";
}

// Validate hall and court numbers
bool CourtManager::isValidCourt(int hall, int courtNo)
{
    return ((hall >= 1) && (hall <= 2) && (courtNo >= 1) && (courtNo <= 4));
}

// Set court maintenance status
void CourtManager::setMaintenance(int hall, int courtNo, bool maintenance)
{
    if (!isValidCourt(hall, courtNo))
    {
        cout << "Invalid hall or court number." << endl;
        return;
    }

    open[hall - 1][courtNo - 1] = !maintenance;
}

// Check whether a court is open
bool CourtManager::isOpen(int hall, int courtNo)
{
    if (!isValidCourt(hall, courtNo))
    {
        return false;
    }

    return open[hall - 1][courtNo - 1];
}

// Display all court statuses
void CourtManager::displayCourtStatus()
{
    cout << "\n===== COURT STATUS =====" << endl;

    for (int i = 0; i < 2; i++)
    {
        cout << "Hall " << i + 1 << endl;

        for (int j = 0; j < 4; j++)
        {
            cout << "Court " << j + 1 << ": ";

            if (open[i][j])
            {
                cout << "Open" << endl;
            }
            else
            {
                cout << "Maintenance" << endl;
            }
        }

        cout << endl;
    }
}

// Validate booking date using sequential search
bool CourtManager::isValidDate(string date)
{
    for (int i = 0; i < 8; i++)
    {
        if (bookingDates[i] == date)
        {
            return true;
        }
    }

    return false;
}

// Check whether the selected date is a weekend
bool CourtManager::isWeekend(string date)
{
    return (date == bookingDates[0] || date == bookingDates[6] || date == bookingDates[7]);
}

// Validate booking time using sequential search
bool CourtManager::isValidTime(string date, string startTime)
{
    if (!isValidDate(date))
    {
        return false;
    }

    if (isWeekend(date))
    {
        for (int i = 0; i < 10; i++)
        {
            if (weekendSlots[i] == startTime)
            {
                return true;
            }
        }
    }
    else
    {
        for (int i = 0; i < 15; i++)
        {
            if (weekdaySlots[i] == startTime)
            {
                return true;
            }
        }
    }

    return false;
}

// Display permitted booking dates
void CourtManager::displayBookingDates()
{
    cout << "\n===== BOOKING DATES =====" << endl;

    for (int i = 0; i < 8; i++)
    {
        cout << bookingDates[i];

        if (isWeekend(bookingDates[i]))
        {
            cout << " (Weekend)";
        }
        else
        {
            cout << " (Weekday)";
        }

        cout << endl;
    }
}

// Display court availability timetable
void CourtManager::showTimetable(string date, BookingList &bookingList)
{
    if (!isValidDate(date))
    {
        cout << "Invalid booking date." << endl;
        return;
    }

    int totalSlots;
    string *slots;

    // Select the appropriate time array
    if (isWeekend(date))
    {
        slots = weekendSlots;
        totalSlots = 10;
    }
    else
    {
        slots = weekdaySlots;
        totalSlots = 15;
    }

    cout << "\n===== COURT AVAILABILITY =====" << endl;
    cout << "Date: " << date << endl;

    if (isWeekend(date))
    {
        cout << "Day Type: Weekend" << endl;
    }
    else
    {
        cout << "Day Type: Weekday" << endl;
    }

    cout << "\nA = Available" << endl;
    cout << "B = Booked" << endl;
    cout << "M = Maintenance" << endl;

    cout << endl;

    // Display time column heading
    cout << left << setw(15) << "Time";

    // Display court column headings
    for (int hall = 1; hall <= 2; hall++)
    {
        for (int court = 1; court <= 4; court++)
        {
            string heading = "H" + to_string(hall) + "C" + to_string(court);
            cout << setw(7) << heading;
        }
    }

    cout << endl;

    // Traverse the selected time array
    for (int i = 0; i < totalSlots; i++)
    {
        string startTime = slots[i];
        string endTime = startTime.substr(0, 2) + ":50";
        string timeRange = startTime + "-" + endTime;

        cout << setw(15) << timeRange;

        // Traverse all courts
        for (int hall = 1; hall <= 2; hall++)
        {
            for (int court = 1; court <= 4; court++)
            {
                string status;

                if (!isOpen(hall, court))
                {
                    status = "M";
                }
                else if (bookingList.isSlotTaken(hall, court, date, startTime))
                {
                    status = "B";
                }
                else
                {
                    status = "A";
                }

                cout << setw(7) << status;
            }
        }

        cout << endl;
    }
}

// Display court usage statistics
void CourtManager::showUsageStatistics(string date, BookingList &bookingList)
{
    // Validate booking date
    if (!isValidDate(date))
    {
        cout << "Invalid booking date." << endl;
        return;
    }

    int totalSlots;
    string *slots;

    // Select weekday or weekend time array
    if (isWeekend(date))
    {
        slots = weekendSlots;
        totalSlots = 10;
    }
    else
    {
        slots = weekdaySlots;
        totalSlots = 15;
    }

    // Initialize statistics arrays
    int booked[2][4] = {};
    int available[2][4] = {};
    int maintenance[2][4] = {};

    int totalBooked = 0;
    int totalAvailable = 0;
    int totalMaintenance = 0;

    // Traverse all halls and courts
    for (int hall = 1; hall <= 2; hall++)
    {
        for (int court = 1; court <= 4; court++)
        {
            // Traverse all time slots
            for (int i = 0; i < totalSlots; i++)
            {
                // Check maintenance status
                if (!isOpen(hall, court))
                {
                    maintenance[hall - 1][court - 1]++;
                    totalMaintenance++;
                }

                // Check booking status
                else if (bookingList.isSlotTaken(
                    hall, court, date, slots[i]))
                {
                    booked[hall - 1][court - 1]++;
                    totalBooked++;
                }

                // Count available slots
                else
                {
                    available[hall - 1][court - 1]++;
                    totalAvailable++;
                }
            }
        }
    }

    // Calculate total scheduled slots
    int totalScheduled = totalSlots * 2 * 4;

    // Calculate total open slots
    int openSlots = totalScheduled - totalMaintenance;

    // Calculate booking utilization
    double utilization = 0.0;

    if (openSlots > 0)
    {
        utilization = (double)totalBooked / openSlots * 100;
    }

    // Display statistics heading
    cout << "\n===== COURT USAGE STATISTICS =====" << endl;
    cout << "Date: " << date << endl;

    cout << endl;

    cout << left
         << setw(12) << "Court"
         << setw(12) << "Booked"
         << setw(12) << "Available"
         << setw(15) << "Maintenance"
         << endl;

    // Display statistics for each court
    for (int hall = 1; hall <= 2; hall++)
    {
        for (int court = 1; court <= 4; court++)
        {
            string courtName = "H" + to_string(hall) + "C" + to_string(court);

            cout << setw(12) << courtName
                 << setw(12) << booked[hall - 1][court - 1]
                 << setw(12) << available[hall - 1][court - 1]
                 << setw(15) << maintenance[hall - 1][court - 1]
                 << endl;
        }
    }

    // Display overall statistics
    cout << "\nTotal Scheduled Slots: " << totalScheduled << endl;
    cout << "Total Booked Slots: " << totalBooked << endl;
    cout << "Total Available Slots: " << totalAvailable << endl;
    cout << "Total Maintenance Slots: " << totalMaintenance << endl;

    cout << fixed << setprecision(2);
    cout << "Booking Utilization: " << utilization << "%" << endl;

}