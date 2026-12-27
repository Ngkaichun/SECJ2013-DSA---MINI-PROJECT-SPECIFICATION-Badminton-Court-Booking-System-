#ifndef COURTMANAGER_H
#define COURTMANAGER_H

#include <iostream>
#include <string>
using namespace std;

class BookingList;

class CourtManager
{
    private:
        bool open[2][4];

        string bookingDates[8];
        bool weekendFlags[8];
        string weekdaySlots[15];
        string weekendSlots[10];

        bool isValidCourt(int hall, int courtNo);
        bool isWeekend(string date);

    public:
        // Constructor
        CourtManager();

        // Court management
        void setMaintenance(int hall, int courtNo, bool maintenance);
        bool isOpen(int hall, int courtNo);
        void displayCourtStatus();

        // Date and time management
        bool isValidDate(string date);
        bool isValidTime(string date, string startTime);
        void displayBookingDates();

        // Court timetable
        void showTimetable(string date, BookingList &bookingList);

        void showUsageStatistics(string date, BookingList &bookingList);
};

#endif