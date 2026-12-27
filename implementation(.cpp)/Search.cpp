// Member C: sequential search and binary search (Chapter 6).
#include "BookingSearch.h"

// O(n): compare each element in turn
int SequenceSearch(const string &matricNo, const Booking arr[], int n, int start){
    for(int i=start;i<n;i++){
        if(arr[i].matricNo==matricNo){
            return i;
        }
    }
    return -1;
}

// O(log n): halve the search range each time
int BinarySearch(const string &bookingID, const Booking arr[], int n){
    int LEFT=0;
    int RIGHT=n-1;

    while(LEFT<=RIGHT){
        int MIDDLE=(LEFT+RIGHT)/2;

        if(arr[MIDDLE].bookingID==bookingID){
            return MIDDLE;
        }
        else if(bookingID<arr[MIDDLE].bookingID){
            RIGHT=MIDDLE-1;
        }
        else{
            LEFT=MIDDLE+1;
        }
    }
    return -1;
}
