// Member C: menus, input validation and integration of all modules.
#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <cstdlib>
#include "BookingList.h"
#include "BookingFlow.h"
#include "FileManager.h"
#include "Search.h"
#include "Sort.h"
using namespace std;

// All program data in one place, so it can be passed around easily
class BookingSystem{
    public:
        BookingList bookings;
        CourtManager courts;
        UndoStack undo;
        WaitingQueue waitQueue;
        FileManager files;

        void save(){ files.saveAll(bookings, waitQueue, courts); }
};

// ---------- Input validation ----------

// Read one line without surrounding spaces. Saves nothing and exits if input ends.
static string readLine(const string &prompt){
    cout<<prompt;
    string s;
    if(!getline(cin, s)){
        cout<<"\nInput closed. Goodbye."<<endl;
        exit(0);
    }
    size_t a=s.find_first_not_of(" \t\r");
    if(a==string::npos){
        return "";
    }
    size_t b=s.find_last_not_of(" \t\r");
    return s.substr(a, b-a+1);
}

static bool allDigits(const string &s){
    if(s.empty()){
        return false;
    }
    for(size_t i=0;i<s.length();i++){
        if(!isdigit((unsigned char)s[i])){
            return false;
        }
    }
    return true;
}

static string toUpperText(string s){
    for(size_t i=0;i<s.length();i++){
        s[i]=(char)toupper((unsigned char)s[i]);
    }
    return s;
}

// Whole number between low and high; asks again until valid
static int readInt(const string &prompt, int low, int high){
    while(true){
        string s=readLine(prompt);
        if(allDigits(s) && s.length()<=9){
            int v=stoi(s);
            if(v>=low && v<=high){
                return v;
            }
        }
        cout<<"Invalid input. Enter a number from "<<low<<" to "<<high<<"."<<endl;
    }
}

// Matric number: A, 2 digits, 2 letters, 4 digits (e.g. A25CS0290)
static string readMatric(){
    while(true){
        string s=toUpperText(readLine("Matric number >> "));
        if(s.length()==9 && s[0]=='A' && allDigits(s.substr(1,2)) &&
           isalpha((unsigned char)s[3]) && isalpha((unsigned char)s[4]) &&
           allDigits(s.substr(5))){
            return s;
        }
        cout<<"Invalid matric number (example: A25CS0290)."<<endl;
    }
}

// Name must not be empty or contain '|' (the file delimiter)
static string readName(){
    while(true){
        string s=readLine("Name >> ");
        if(!s.empty() && s.length()<=20 && s.find('|')==string::npos){
            return s;
        }
        cout<<"Enter 1 to 20 characters, without '|'."<<endl;
    }
}

static string readPhone(){
    while(true){
        string s=readLine("Phone number >> ");
        if(s.length()>=10 && s.length()<=11 && s[0]=='0' && allDigits(s)){
            return s;
        }
        cout<<"Invalid phone number (10-11 digits, starting with 0)."<<endl;
    }
}

static string readDate(CourtManager &courts){
    courts.displayBookingDates();
    while(true){
        string s=readLine("Date (as shown above) >> ");
        if(courts.isValidDate(s)){
            return s;
        }
        cout<<"Invalid date."<<endl;
    }
}

static string readTime(CourtManager &courts, const string &date){
    while(true){
        string s=readLine("Start time (HH:MM, e.g. 09:00) >> ");
        if(!courts.isValidTime(date, s)){
            cout<<"Not a valid slot. Use HH:MM, e.g. 09:00. Weekdays 08:00-22:00; weekends 08:00-12:00 and 14:00-18:00."<<endl;
        }
        else{
            return s;
        }
    }
}

// ---------- Display helpers ----------

static void displayArray(const Booking arr[], int n){
    cout<<left<<setw(8)<<"ID"<<setw(12)<<"Matric No"<<setw(22)<<"Name"
        <<setw(9)<<"Court"<<setw(12)<<"Date"<<"Time"<<endl;
    cout<<string(75,'-')<<endl;
    for(int i=0;i<n;i++){
        cout<<left<<setw(8)<<arr[i].bookingID<<setw(12)<<arr[i].matricNo
            <<setw(22)<<arr[i].studentName
            <<"H"<<arr[i].hall<<"-C"<<arr[i].courtNo<<"   "
            <<setw(12)<<arr[i].date
            <<arr[i].startTime<<"-"<<arr[i].startTime.substr(0,2)<<":50"<<endl;
    }
}

// ---------- Actions ----------

static void joinWaitingList(BookingSystem &sys, const Booking &b){
    Booking arr[MAX_BOOKINGS];
    int n=sys.bookings.toArray(arr);
    bool taken=false;

    for(int i=0;i<n;i++){
        if(arr[i].hall==b.hall && arr[i].courtNo==b.courtNo &&
           arr[i].date==b.date && arr[i].startTime==b.startTime){
            if(arr[i].matricNo==b.matricNo){
                cout<<"You already hold this slot."<<endl;
                return;
            }
            taken=true;
        }
    }
    if(!taken){
        cout<<"This slot is free, so please make a booking instead."<<endl;
        return;
    }
    if(sys.bookings.countByStudent(b.matricNo, b.date)>=MAX_SLOTS_PER_DAY){
        cout<<"You already have "<<MAX_SLOTS_PER_DAY<<" bookings on that day."<<endl;
        return;
    }

    WaitEntry w;
    w.matricNo=b.matricNo;
    w.studentName=b.studentName;
    w.phoneNo=b.phoneNo;
    w.hall=b.hall;
    w.courtNo=b.courtNo;
    w.date=b.date;
    w.startTime=b.startTime;
    sys.waitQueue.enQueue(w);
    sys.save();
    cout<<"You joined the waiting list."<<endl;
}

// Ask for the slot, then either book it or join the waiting list
static void bookOrWait(BookingSystem &sys, const string &matricNo, bool waitingOnly){
    Booking b;
    b.matricNo=matricNo;
    b.studentName=readName();
    b.phoneNo=readPhone();
    b.date=readDate(sys.courts);
    b.hall=readInt("Hall (1-2) >> ", 1, NUM_HALLS);
    b.courtNo=readInt("Court (1-4) >> ", 1, COURTS_PER_HALL);
    b.startTime=readTime(sys.courts, b.date);

    if(!sys.courts.isOpen(b.hall, b.courtNo)){
        cout<<"That court is under maintenance."<<endl;
        return;
    }
    if(waitingOnly){
        joinWaitingList(sys, b);
        return;
    }
    if(sys.bookings.getCount()>=MAX_BOOKINGS){
        cout<<"The system is full. Please contact the admin."<<endl;
        return;
    }

    int result=makeBooking(sys.bookings, sys.courts, sys.undo, b);
    if(result==BOOK_OK){
        sys.save();
    }
    else if(result==SLOT_TAKEN){
        if(readInt("Join the waiting list? (1 = Yes, 2 = No) >> ", 1, 2)==1){
            joinWaitingList(sys, b);
        }
    }
}

// True if the student holds at least one booking (sequential search on an array copy)
static bool hasBookings(BookingSystem &sys, const string &matricNo){
    Booking arr[MAX_BOOKINGS];
    int n=sys.bookings.toArray(arr);
    return SequenceSearch(matricNo, arr, n)!=-1;
}

// matricNo is "" for the admin
static void cancelFlow(BookingSystem &sys, const string &matricNo){
    string id=toUpperText(readLine("Booking ID to cancel (e.g. B0001) >> "));
    if(cancelBooking(sys.bookings, sys.undo, sys.waitQueue, id, matricNo)){
        sys.save();
    }
}

// Reverse the most recent booking or cancellation of this login session
static void undoLast(BookingSystem &sys){
    string type;
    Booking b;
    if(!sys.undo.stackTop(type, b)){
        cout<<"Nothing to undo."<<endl;
        return;
    }
    sys.undo.pop();

    if(type=="BOOK"){
        Booking removed;
        if(sys.bookings.DeleteNode(b.bookingID, removed)==0){
            cout<<"Cannot undo: booking no longer exists."<<endl;
            return;
        }
        cout<<"Undone: booking "<<b.bookingID<<" removed."<<endl;

        // The slot is free again, so serve the waiting list
        WaitEntry w;
        if(sys.waitQueue.takeFirstFor(b.hall, b.courtNo, b.date, b.startTime, w)){
            Booking next=removed;
            next.bookingID=sys.bookings.generateNextID();
            next.matricNo=w.matricNo;
            next.studentName=w.studentName;
            next.phoneNo=w.phoneNo;
            sys.bookings.InsertNode(next);
            cout<<"Notification: the slot was given to "<<w.studentName<<"."<<endl;
        }
    }
    else{
        Booking existing;
        if(sys.bookings.isSlotTaken(b.hall, b.courtNo, b.date, b.startTime)){
            cout<<"Cannot undo: the slot was given to another student."<<endl;
            return;
        }
        if(!sys.courts.isOpen(b.hall, b.courtNo) ||
           sys.bookings.FindNode(b.bookingID, existing)!=0 ||
           sys.bookings.countByStudent(b.matricNo, b.date)>=MAX_SLOTS_PER_DAY){
            cout<<"Cannot undo: this booking can no longer be restored."<<endl;
            return;
        }
        sys.bookings.InsertNode(b);
        cout<<"Undone: booking "<<b.bookingID<<" restored."<<endl;
    }
    sys.save();
}

static void searchMenu(BookingSystem &sys){
    Booking arr[MAX_BOOKINGS];
    int n=sys.bookings.toArray(arr);    // already in ascending ID order

    cout<<"\n== Search Booking ==\n1. By Booking ID (binary search)\n"
        <<"2. By Matric Number (sequential search)\n3. Back"<<endl;
    int choice=readInt("Enter your choice 1-3>> ", 1, 3);

    if(choice==1){
        string id=toUpperText(readLine("Booking ID >> "));
        int i=BinarySearch(id, arr, n);
        if(i==-1){
            cout<<"Booking not found."<<endl;
        }
        else{
            displayArray(&arr[i], 1);
        }
    }
    else if(choice==2){
        string matric=readMatric();
        Booking found[MAX_BOOKINGS];
        int total=0;
        // repeat the search after each match to collect all of them
        for(int i=SequenceSearch(matric, arr, n); i!=-1; i=SequenceSearch(matric, arr, n, i+1)){
            found[total++]=arr[i];
        }
        if(total==0){
            cout<<"No bookings for "<<matric<<"."<<endl;
        }
        else{
            displayArray(found, total);
            cout<<"Number of bookings: "<<total<<endl;
        }
    }
}

static void sortMenu(BookingSystem &sys){
    Booking arr[MAX_BOOKINGS];
    int n=sys.bookings.toArray(arr);
    if(n==0){
        cout<<"No bookings to sort."<<endl;
        return;
    }

    cout<<"\n== Sort Bookings ==\n1. By Date and Time (merge sort)\n"
        <<"2. By Student Name (insertion sort)\n3. By Court (insertion sort)\n4. Back"<<endl;
    int choice=readInt("Enter your choice 1-4>> ", 1, 4);

    if(choice==4){
        return;
    }
    if(choice==1){
        mergeSort(arr, 0, n-1);
    }
    else{
        insertionSort(arr, n, choice==2 ? BY_NAME : BY_COURT);
    }
    displayArray(arr, n);
}

static void maintenanceMenu(BookingSystem &sys){
    sys.courts.displayCourtStatus();
    int hall=readInt("Hall (1-2) >> ", 1, NUM_HALLS);
    int court=readInt("Court (1-4) >> ", 1, COURTS_PER_HALL);
    int status=readInt("1. Close for maintenance  2. Reopen >> ", 1, 2);
    sys.courts.setMaintenance(hall, court, status==1);
    sys.save();
    cout<<"Court status updated."<<endl;
}

// ---------- Menus ----------

static void studentMenu(BookingSystem &sys){
    string matric=readMatric();
    int choice;
    do{
        cout<<"\n== Student Menu == ("<<matric<<")\n"
            <<"1. View Court Availability\n2. Make a Booking\n3. Cancel My Booking\n"
            <<"4. View My Bookings\n5. Join Waiting List\n6. Undo Last Action\n"
            <<"7. Back to Main Menu"<<endl;
        choice=readInt("Enter your choice 1-7>> ", 1, 7);

        switch(choice){
            case 1: sys.courts.showTimetable(readDate(sys.courts), sys.bookings); break;
            case 2: bookOrWait(sys, matric, false); break;
            case 3:
                sys.bookings.DisplayByStudent(matric);
                if(hasBookings(sys, matric)) cancelFlow(sys, matric);   // nothing to cancel otherwise
                break;
            case 4: sys.bookings.DisplayByStudent(matric); break;
            case 5: bookOrWait(sys, matric, true); break;
            case 6: undoLast(sys); break;
        }
    }while(choice!=7);
    sys.undo.createStack();     // empty the undo history on logout
}

static void adminMenu(BookingSystem &sys){
    if(readLine("Admin PIN >> ")!=to_string(ADMIN_PIN)){
        cout<<"Wrong PIN."<<endl;
        return;
    }
    int choice;
    do{
        cout<<"\n== Admin Menu ==\n"
            <<"1. View All Bookings\n2. Search Booking\n3. Sort Bookings\n"
            <<"4. Cancel Any Booking\n5. View Waiting List\n6. Court Maintenance\n"
            <<"7. Usage Statistics\n8. Undo Last Action\n9. Back to Main Menu"<<endl;
        choice=readInt("Enter your choice 1-9>> ", 1, 9);

        switch(choice){
            case 1: sys.bookings.DisplayList(); break;
            case 2: searchMenu(sys); break;
            case 3: sortMenu(sys); break;
            case 4:
                sys.bookings.DisplayList();
                if(!sys.bookings.IsEmpty()) cancelFlow(sys, "");       // nothing to cancel otherwise
                break;
            case 5: sys.waitQueue.display(); break;
            case 6: maintenanceMenu(sys); break;
            case 7: sys.courts.showUsageStatistics(readDate(sys.courts), sys.bookings); break;
            case 8: undoLast(sys); break;
        }
    }while(choice!=9);
    sys.undo.createStack();
}

int main(){
    BookingSystem sys;
    sys.files.loadAll(sys.bookings, sys.waitQueue, sys.courts);

    int choice;
    do{
        cout<<"\n====================================\n"
            <<"  UTM BADMINTON COURT BOOKING SYSTEM\n"
            <<"====================================\n"
            <<"1. Student\n2. Admin\n3. Save and Exit"<<endl;
        choice=readInt("Enter your choice 1-3>> ", 1, 3);

        if(choice==1){
            studentMenu(sys);
        }
        else if(choice==2){
            adminMenu(sys);
        }
    }while(choice!=3);

    sys.save();
    cout<<"Data saved. Goodbye!"<<endl;
    return 0;
}
