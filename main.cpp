#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>

using namespace std;

// Constants
const int DUEL_COUNT = 10000;
const int AARON_HIT_ODDS = 3;
const int BOB_HIT_ODDS = 2;
const int CHARLIE_HIT_ODDS = 1;

// Function prototypes
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);

// PARTNER: Implement these four shooting functions below.
// Their definitions should go after the at_least_two_alive() function
// and before the unit test functions.

void Aaron_shoots1(bool& B_alive, bool& C_alive);
void Bob_shoots(bool& A_alive, bool& C_alive);
void Charlie_shoots(bool& A_alive, bool& B_alive);
void Aaron_shoots2(bool& B_alive, bool& C_alive);

// Unit test function prototypes
void test_at_least_two_alive(void);

// PARTNER: Add four more unit test prototypes here:
// test_Aaron_shoots1()
// test_Bob_shoots()
// test_Charlie_shoots()
// test_Aaron_shoots2()

int main()
{
    srand(time(NULL));

    // Run the unit test for at_least_two_alive()
    test_at_least_two_alive();

    // PARTNER: Call the four shooting-function unit tests here.

    // YOUR PART: Call Strategy 1 and Strategy 2 simulations here
    // once all shooting functions have been implemented.

    return 0;
}

// YOUR FUNCTION: Checks whether at least two people are alive
bool at_least_two_alive(bool a_alive, bool b_alive, bool c_alive)
{
    return (a_alive + b_alive + c_alive) >= 2;
}

// YOUR UNIT TEST: Tests at_least_two_alive()
void test_at_least_two_alive(void)
{
    cout << "Unit Testing 1: Function - at_least_two_alive()" << endl;

    cout << "Case 1: Aaron alive, Bob alive, Charlie alive" << endl;
    assert(at_least_two_alive(true, true, true) == true);
    cout << "Case passed ..." << endl;

    cout << "Case 2: Aaron dead, Bob alive, Charlie alive" << endl;
    assert(at_least_two_alive(false, true, true) == true);
    cout << "Case passed ..." << endl;

    cout << "Case 3: Aaron alive, Bob dead, Charlie alive" << endl;
    assert(at_least_two_alive(true, false, true) == true);
    cout << "Case passed ..." << endl;

    cout << "Case 4: Aaron alive, Bob alive, Charlie dead" << endl;
    assert(at_least_two_alive(true, true, false) == true);
    cout << "Case passed ..." << endl;

    cout << "Case 5: Aaron dead, Bob dead, Charlie alive" << endl;
    assert(at_least_two_alive(false, false, true) == false);
    cout << "Case passed ..." << endl;

    cout << "Case 6: Aaron dead, Bob alive, Charlie dead" << endl;
    assert(at_least_two_alive(false, true, false) == false);
    cout << "Case passed ..." << endl;

    cout << "Case 7: Aaron alive, Bob dead, Charlie dead" << endl;
    assert(at_least_two_alive(true, false, false) == false);
    cout << "Case passed ..." << endl;

    cout << "Case 8: Aaron dead, Bob dead, Charlie dead" << endl;
    assert(at_least_two_alive(false, false, false) == false);
    cout << "Case passed ..." << endl;
}

// PARTNER: Add the four shooting-function definitions and
// their four unit test definitions in the marked locations.




