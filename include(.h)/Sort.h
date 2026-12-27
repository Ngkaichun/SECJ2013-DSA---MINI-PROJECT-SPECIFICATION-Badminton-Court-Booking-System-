// Member C: sorting an array copy of the bookings. The linked list is not changed.
#ifndef SORT_H
#define SORT_H

#include "Booking.h"

// Keys for insertionSort
const int BY_NAME = 1;
const int BY_COURT = 2;

// Merge sort by date, then start time
void mergeSort(Booking arr[], int first, int last);
void merge(Booking arr[], int first, int mid, int last);

// Insertion sort by student name or by hall and court
void insertionSort(Booking arr[], int n, int key);

#endif
