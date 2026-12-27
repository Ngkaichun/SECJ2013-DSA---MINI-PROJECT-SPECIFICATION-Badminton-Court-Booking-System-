// Member A: the Book and Cancel flows. They check the booking rules and connect
// BookingList, CourtManager, UndoStack and WaitingQueue. The menus in main.cpp call these.
#ifndef BOOKINGFLOW_H
#define BOOKINGFLOW_H

#include <string>
#include "BookingList.h"
#include "CourtManager.h"
#include "UndoStack.h"
#include "WaitingQueue.h"
using namespace std;

// Result codes returned by makeBooking, so the menu can react
// (e.g. offer the waiting list when the result is SLOT_TAKEN)
const int BOOK_OK=0;              // booking created
const int INVALID_DATE_TIME=1;    // date not one of the booking dates, or time not a valid slot
const int COURT_CLOSED=2;         // court under maintenance
const int SLOT_TAKEN=3;           // already booked, the menu can offer the waiting list
const int LIMIT_REACHED=4;        // student already holds MAX_SLOTS_PER_DAY slots that day

// Book a slot. b must hold every field except bookingID, which is generated automatically.
// On BOOK_OK the new ID is written back into b.
int makeBooking(BookingList &bookings, CourtManager &courts, UndoStack &undo, Booking &b);

// Cancel a booking. matricNo = the student's matric number, or "" for the admin.
// Students can only cancel their own bookings. If someone is waiting for the freed
// slot, the slot is booked for the first student in the waiting list.
bool cancelBooking(BookingList &bookings, UndoStack &undo, WaitingQueue &waitQueue,
                   const string &bookingID, const string &matricNo);

#endif