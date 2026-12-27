
#include "UndoStack.h"
#include <cassert>

int main()
{
    UndoStack stack;
    Booking result;
    string action;

    Booking a = {
        "B0001", "A25CS0001", "Ali", "0123456789",
        1, 1, "2026-12-24", "09:00"
    };

    Booking b = a;
    b.bookingID = "B0002";
    b.startTime = "10:00";

    Booking c = a;
    c.bookingID = "B0003";
    c.startTime = "11:00";

    // Test 1: Empty stack
    assert(stack.isEmpty());
    assert(!stack.pop());
    assert(!stack.stackTop(action, result));

    cout << "Test 1: Empty stack passed." << endl;

    // Test 2: Push and peek
    stack.push("BOOK", a);
    stack.push("CANCEL", b);
    stack.push("BOOK", c);

    assert(!stack.isEmpty());
    assert(stack.stackTop(action, result));
    assert(action == "BOOK" && result.bookingID == "B0003");
    assert(result.startTime == "11:00");

    cout << "Test 2: Push and stackTop passed." << endl;

    // Test 3: LIFO order
    assert(stack.pop());
    assert(stack.stackTop(action, result));
    assert(action == "CANCEL" && result.bookingID == "B0002");

    assert(stack.pop());
    assert(stack.stackTop(action, result));
    assert(action == "BOOK" && result.bookingID == "B0001");

    assert(stack.pop());
    assert(stack.isEmpty());

    cout << "Test 3: LIFO order passed." << endl;

    // Test 4: Destroy stack
    stack.push("BOOK", a);
    stack.push("CANCEL", b);
    stack.destroyStack();

    assert(stack.isEmpty());

    cout << "Test 4: Destroy stack passed." << endl;

    // Test 5: Reset and reuse
    stack.push("BOOK", a);
    stack.createStack();

    assert(stack.isEmpty());

    stack.push("CANCEL", c);
    assert(stack.stackTop(action, result));
    assert(action == "CANCEL" && result.bookingID == "B0003");

    cout << "Test 5: Reset and reuse passed." << endl;

    cout << "All tests passed." << endl;

    return 0;
}
