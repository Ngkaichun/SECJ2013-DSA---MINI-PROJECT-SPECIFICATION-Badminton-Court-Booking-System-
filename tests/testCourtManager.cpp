
#include "CourtManager.h"
#include <cassert>

int main()
{
    CourtManager manager;

    // Test 1: All courts initially open
    for (int hall = 1; hall <= 2; hall++)
    {
        for (int court = 1; court <= 4; court++)
        {
            assert(manager.isOpen(hall, court));
        }
    }

    cout << "Test 1: Initial court status passed." << endl;

    // Test 2: Set maintenance
    manager.setMaintenance(1, 3, true);
    manager.setMaintenance(2, 4, true);

    assert(!manager.isOpen(1, 3));
    assert(!manager.isOpen(2, 4));
    assert(manager.isOpen(1, 2));

    manager.displayCourtStatus();

    cout << "Test 2: Maintenance passed." << endl;

    // Test 3: Reopen a court
    manager.setMaintenance(1, 3, false);

    assert(manager.isOpen(1, 3));
    assert(!manager.isOpen(2, 4));

    cout << "Test 3: Reopening passed." << endl;

    // Test 4: Invalid hall and court numbers
    assert(!manager.isOpen(0, 1));
    assert(!manager.isOpen(3, 1));
    assert(!manager.isOpen(1, 0));
    assert(!manager.isOpen(1, 5));

    manager.setMaintenance(3, 1, true);
    manager.setMaintenance(1, 5, true);

    assert(manager.isOpen(1, 1));
    assert(manager.isOpen(1, 3));
    assert(!manager.isOpen(2, 4));

    cout << "Test 4: Invalid input passed." << endl;

    manager.displayCourtStatus();

    cout << "All tests passed." << endl;

    return 0;
}
