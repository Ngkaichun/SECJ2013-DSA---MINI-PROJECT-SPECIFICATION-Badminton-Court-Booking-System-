// Member C: searching on an array copy of the bookings (made by BookingList::toArray).
#ifndef BOOKINGSEARCH_H
#define BOOKINGSEARCH_H

#include <string>
#include "Booking.h"
using namespace std;

// Sequential search by matric number, beginning at index start.
// Returns the index of the first match, or -1. Works on unsorted data.
int SequenceSearch(const string &matricNo, const Booking arr[], int n, int start = 0);

// Binary search by booking ID. arr must be in ascending bookingID order.
// Returns the index, or -1.
int BinarySearch(const string &bookingID, const Booking arr[], int n);

#endif
