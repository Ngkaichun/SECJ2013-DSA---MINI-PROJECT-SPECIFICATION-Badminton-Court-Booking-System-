#include <iostream>
#include <string>
#include "BookingFlow.h"
using namespace std;
 
int makeBooking(BookingList &bookings, CourtManager &courts, UndoStack &undo, Booking &b){
    // 1. Date must be one of the 8 booking dates and the time a valid slot for that day
    if(!courts.isValidTime(b.date, b.startTime)){
        cout<<"Invalid date or time slot."<<endl;
        return INVALID_DATE_TIME;
    }
 
    // 2. Court must be open
    if(!courts.isOpen(b.hall, b.courtNo)){
        cout<<"Hall "<<b.hall<<" Court "<<b.courtNo<<" is under maintenance."<<endl;
        return COURT_CLOSED;
    }
 
    // 3. Slot must be free
    if(bookings.isSlotTaken(b.hall, b.courtNo, b.date, b.startTime)){
        cout<<"This slot is already booked."<<endl;
        return SLOT_TAKEN;
    }
 
    // 4. At most MAX_SLOTS_PER_DAY slots per student per day
    if(bookings.countByStudent(b.matricNo, b.date)>=MAX_SLOTS_PER_DAY){
        cout<<"You already have "<<MAX_SLOTS_PER_DAY<<" bookings on "<<b.date<<"."<<endl;
        return LIMIT_REACHED;
    }
 
    // All rules passed: create the booking
    b.bookingID=bookings.generateNextID();
    bookings.InsertNode(b);
    undo.push("BOOK", b);
 
    cout<<"Booking confirmed: "<<b.bookingID<<", Hall "<<b.hall<<" Court "<<b.courtNo
        <<", "<<b.date<<" "<<b.startTime<<"-"<<b.startTime.substr(0,2)<<":50"<<endl;
    return BOOK_OK;
}
 
bool cancelBooking(BookingList &bookings, UndoStack &undo, WaitingQueue &waitQueue,
                   const string &bookingID, const string &matricNo){
    Booking b;
 
    // Find the booking first, to check who owns it
    if(bookings.FindNode(bookingID, b)==0){
        cout<<"Booking "<<bookingID<<" not found."<<endl;
        return false;
    }
 
    if(matricNo!="" && b.matricNo!=matricNo){
        cout<<"You can only cancel your own bookings."<<endl;
        return false;
    }
 
    bookings.DeleteNode(bookingID, b);
    undo.push("CANCEL", b);
    cout<<"Booking "<<bookingID<<" cancelled."<<endl;
 
    // Give the freed slot to the first student waiting for it (FIFO)
    WaitEntry w;
    if(waitQueue.takeFirstFor(b.hall, b.courtNo, b.date, b.startTime, w)){
        Booking newB;
        newB.bookingID=bookings.generateNextID();
        newB.matricNo=w.matricNo;
        newB.studentName=w.studentName;
        newB.phoneNo=w.phoneNo;
        newB.hall=w.hall;
        newB.courtNo=w.courtNo;
        newB.date=w.date;
        newB.startTime=w.startTime;
        bookings.InsertNode(newB);
 
        cout<<"Notification: the slot was given to "<<w.studentName<<" ("<<w.matricNo
            <<") from the waiting list, booking "<<newB.bookingID<<"."<<endl;
    }
 
    return true;
}