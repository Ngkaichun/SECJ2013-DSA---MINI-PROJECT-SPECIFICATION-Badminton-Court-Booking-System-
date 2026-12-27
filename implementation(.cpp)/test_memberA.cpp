#include <iostream>
#include "BookingList.h"
#include "BookingFlow.h"
#include "FileManager.h"
using namespace std;

int main(){
    BookingList bookings;
    CourtManager courts;
    UndoStack undo;
    WaitingQueue waitQueue;
    FileManager files;

    // Uses a date that CourtManager currently accepts
    string d="2026-12-2";

    Booking b1={"","A25CS0290","Ng Kai Chun","0123456789",1,2,d,"20:00"};
    Booking b2={"","A25CS0311","Tan Mei Ling","0167788990",2,1,d,"09:00"};
    Booking b3={"","A25CS0402","Lim Wei Jie","0112233445",1,2,d,"20:00"};  // same slot as b1

    cout<<"--- Make bookings ---"<<endl;
    makeBooking(bookings, courts, undo, b1);
    makeBooking(bookings, courts, undo, b2);
    if(makeBooking(bookings, courts, undo, b3)==SLOT_TAKEN){
        WaitEntry w={b3.matricNo,b3.studentName,b3.phoneNo,b3.hall,b3.courtNo,b3.date,b3.startTime};
        waitQueue.enQueue(w);
        cout<<"Lim Wei Jie joined the waiting list."<<endl;
    }

    cout<<"\n--- 3-per-day limit ---"<<endl;
    Booking b4={"","A25CS0290","Ng Kai Chun","0123456789",1,1,d,"10:00"};
    Booking b5={"","A25CS0290","Ng Kai Chun","0123456789",1,1,d,"11:00"};
    Booking b6={"","A25CS0290","Ng Kai Chun","0123456789",1,1,d,"12:00"};
    makeBooking(bookings, courts, undo, b4);
    makeBooking(bookings, courts, undo, b5);
    makeBooking(bookings, courts, undo, b6);   // 4th slot that day -> rejected

    cout<<"\n--- All bookings ---"<<endl;
    bookings.DisplayList();

    cout<<"\n--- Cancel B0001 (waiting list takes the slot) ---"<<endl;
    cancelBooking(bookings, undo, waitQueue, "B0001", "A25CS0290");
    cancelBooking(bookings, undo, waitQueue, "B0002", "A25CS0290");   // not own booking

    cout<<"\n--- Bookings of A25CS0402 ---"<<endl;
    bookings.DisplayByStudent("A25CS0402");

    cout<<"\n--- Save, then load into new objects ---"<<endl;
    files.saveAll(bookings, waitQueue, courts);
    BookingList loaded;
    WaitingQueue loadedQ;
    CourtManager loadedC;
    files.loadAll(loaded, loadedQ, loadedC);
    loaded.DisplayList();
    cout<<"Next ID after loading: "<<loaded.generateNextID()<<endl;

    return 0;
}