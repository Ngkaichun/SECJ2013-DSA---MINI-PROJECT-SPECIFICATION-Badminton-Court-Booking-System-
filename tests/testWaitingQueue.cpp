
#include "WaitingQueue.h"
#include <cassert>

int main()
{
    WaitingQueue queue;
    WaitEntry result;

    WaitEntry a = {
        "A25CS0001", "Ali", "0123456789",
        1, 1, "2026-12-24", "09:00"
    };

    WaitEntry b = {
        "A25CS0002", "Bala", "0123456790",
        1, 2, "2026-12-24", "10:00"
    };

    WaitEntry c = {
        "A25CS0003", "Chong", "0123456791",
        1, 2, "2026-12-24", "10:00"
    };

    // Test 1: Empty queue
    assert(queue.isEmpty());
    assert(!queue.deQueue(result));
    assert(!queue.getFront(result));
    assert(!queue.getRear(result));

    queue.display();

    cout << "Test 1: Empty queue passed." << endl;

    // Test 2: Enqueue, display, front and rear
    queue.enQueue(a);
    queue.enQueue(b);
    queue.enQueue(c);

    assert(!queue.isEmpty());

    queue.display();

    assert(queue.getFront(result) &&
           result.matricNo == a.matricNo);

    assert(queue.getRear(result) &&
           result.matricNo == c.matricNo);

    cout << "Test 2: Enqueue, front and rear passed." << endl;

    // Test 3: Retrieve first matching student
    assert(queue.takeFirstFor(
        1, 2, "2026-12-24", "10:00", result));

    assert(result.matricNo == b.matricNo);

    // Test non-matching slot
    assert(!queue.takeFirstFor(
        2, 4, "2026-12-24", "11:00", result));

    cout << "Test 3: Matching and non-matching slot passed." << endl;

    queue.display();

    // Test 4: Verify FIFO order
    assert(queue.deQueue(result) &&
           result.matricNo == a.matricNo);

    assert(queue.deQueue(result) &&
           result.matricNo == c.matricNo);

    assert(queue.isEmpty());
    assert(!queue.getRear(result));

    cout << "Test 4: FIFO order preserved." << endl;

    // Test 5: Destroy, reset and reuse
    queue.enQueue(a);
    queue.destroyQueue();

    assert(queue.isEmpty());

    queue.enQueue(b);
    queue.createQueue();

    assert(queue.isEmpty());

    queue.enQueue(c);

    assert(queue.getFront(result) &&
           result.matricNo == c.matricNo);

    assert(queue.getRear(result) &&
           result.matricNo == c.matricNo);

    cout << "Test 5: Destroy, reset and reuse passed." << endl;

    cout << "All tests passed." << endl;

    return 0;
}
