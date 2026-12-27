// Singly linked list of bookings, kept in ascending bookingID order.
#ifndef BOOKINGLIST_H
#define BOOKINGLIST_H
 
#include <string>
#include "Booking.h"
using namespace std;
 
class BookingNode
{
    public:
        Booking data;           // booking record
        BookingNode* next;      // pointer to next node
};
 
class BookingList
{
    private:
        BookingNode* head;  // pointer to the first node in the list
        int count;          // number of bookings in the list
 
    public:
        BookingList();
        ~BookingList();
        bool IsEmpty() const;
        int getCount() const;
 
        // Insert in ascending bookingID order; returns the new node
        BookingNode* InsertNode(const Booking &b);
 
        // Position (starting at 1) of the booking, or 0 if not found.
        // The booking found is passed back through b.
        int FindNode(const string &bookingID, Booking &b) const;
 
        // Remove the booking; returns its former position, or 0 if not found.
        // The deleted booking is passed back through b (needed for undo).
        int DeleteNode(const string &bookingID, Booking &b);
 
        void DisplayList() const;
        void DisplayByStudent(const string &matricNo) const;
 
        // Booking rule checks
        bool isSlotTaken(int hall, int courtNo, const string &date, const string &startTime) const;
        int countByStudent(const string &matricNo, const string &date) const;
 
        // Copy all bookings into arr (for searching and sorting); returns n
        int toArray(Booking arr[]) const;
 
        // Next unused ID, e.g. "B0007"
        string generateNextID() const;
};
 
#endif