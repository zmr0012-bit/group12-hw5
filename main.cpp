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

// ANDREW: Four shooting functions
void Aaron_shoots1(bool& B_alive, bool& C_alive);
void Bob_shoots(bool& A_alive, bool& C_alive);
void Charlie_shoots(bool& A_alive, bool& B_alive);
void Aaron_shoots2(bool& B_alive, bool& C_alive);

// Unit test function prototypes
void test_at_least_two_alive(void);

void test_Aaron_shoots1(void);
void test_Bob_shoots(void);
void test_Charlie_shoots(void);
void test_Aaron_shoots2(void);

// ZOE: Strategy 1 simulation prototype
double simulate_strategy1();

int main()
{
    srand(time(NULL));

    // ZOE: Run the unit test for at_least_two_alive()
    test_at_least_two_alive();

    // ANDREW: Run the unit tests for the four shooting functions
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    // ZOE: Run Strategy 1 simulation
    simulate_strategy1();

    // ZOE: Strategy 2 simulation will be added here later.

    return 0;
}

// ZOE: Checks whether at least two people are alive
bool at_least_two_alive(bool a_alive, bool b_alive, bool c_alive)
{
    return (a_alive + b_alive + c_alive) >= 2;
}

// ZOE: Unit test - Tests at_least_two_alive()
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

// ANDREW: Shooting functions
// A shooter with hit odds N hits with probability 1/N (rand() % N == 0).
// These functions print nothing, so the 10,000-duel simulations don't
// flood the Jenkins console. The unit tests print what happens.

// Strategy 1: Aaron shoots at the most accurate opponent still alive
void Aaron_shoots1(bool& B_alive, bool& C_alive)
{
    assert(B_alive || C_alive);  // precondition: someone to shoot at

    bool hit = (rand() % AARON_HIT_ODDS == 0);
    if (C_alive)
    {
        if (hit) C_alive = false;
    }
    else
    {
        if (hit) B_alive = false;
    }
}

// Bob shoots at Charlie if Charlie is alive, otherwise at Aaron
void Bob_shoots(bool& A_alive, bool& C_alive)
{
    assert(A_alive || C_alive);

    bool hit = (rand() % BOB_HIT_ODDS == 0);
    if (C_alive)
    {
        if (hit) C_alive = false;
    }
    else
    {
        if (hit) A_alive = false;
    }
}

// Charlie never misses; he shoots Bob if Bob is alive, otherwise Aaron
void Charlie_shoots(bool& A_alive, bool& B_alive)
{
    assert(A_alive || B_alive);

    bool hit = (rand() % CHARLIE_HIT_ODDS == 0);  // always true
    if (B_alive)
    {
        if (hit) B_alive = false;
    }
    else
    {
        if (hit) A_alive = false;
    }
}

// Strategy 2: Aaron intentionally misses while both Bob and Charlie
// are alive (which only happens on his first shot); otherwise he
// shoots like Strategy 1.
void Aaron_shoots2(bool& B_alive, bool& C_alive)
{
    assert(B_alive || C_alive);

    if (B_alive && C_alive)
    {
        return;  // intentional miss
    }
    Aaron_shoots1(B_alive, C_alive);
}

// ANDREW: Unit tests for the shooting functions
// Shots are random, so the asserts check what must always be true:
// the right target is chosen and nobody else is ever harmed.

void test_Aaron_shoots1(void)
{
    cout << "Unit Testing 2: Function Aaron_shoots1(Bob_alive, Charlie_alive)" << endl;
    bool bob_alive, charlie_alive;

    cout << "Case 1: Bob alive, Charlie alive" << endl;
    cout << "Aaron is shooting at Charlie" << endl;
    bob_alive = true; charlie_alive = true;
    Aaron_shoots1(bob_alive, charlie_alive);
    assert(bob_alive == true);
    cout << (charlie_alive ? "Aaron misses." : "Charlie is dead.") << endl;
    cout << "Case passed ..." << endl;

    cout << "Case 2: Bob dead, Charlie alive" << endl;
    cout << "Aaron is shooting at Charlie" << endl;
    bob_alive = false; charlie_alive = true;
    Aaron_shoots1(bob_alive, charlie_alive);
    assert(bob_alive == false);
    cout << (charlie_alive ? "Aaron misses." : "Charlie is dead.") << endl;
    cout << "Case passed ..." << endl;

    cout << "Case 3: Bob alive, Charlie dead" << endl;
    cout << "Aaron is shooting at Bob" << endl;
    bob_alive = true; charlie_alive = false;
    Aaron_shoots1(bob_alive, charlie_alive);
    assert(charlie_alive == false);
    cout << (bob_alive ? "Aaron misses." : "Bob is dead.") << endl;
    cout << "Case passed ..." << endl;
}

void test_Bob_shoots(void)
{
    cout << "Unit Testing 3: Function Bob_shoots(Aaron_alive, Charlie_alive)" << endl;
    bool aaron_alive, charlie_alive;

    cout << "Case 1: Aaron alive, Charlie alive" << endl;
    cout << "Bob is shooting at Charlie" << endl;
    aaron_alive = true; charlie_alive = true;
    Bob_shoots(aaron_alive, charlie_alive);
    assert(aaron_alive == true);
    cout << (charlie_alive ? "Bob misses." : "Charlie is dead.") << endl;
    cout << "Case passed ..." << endl;

    cout << "Case 2: Aaron dead, Charlie alive" << endl;
    cout << "Bob is shooting at Charlie" << endl;
    aaron_alive = false; charlie_alive = true;
    Bob_shoots(aaron_alive, charlie_alive);
    assert(aaron_alive == false);
    cout << (charlie_alive ? "Bob misses." : "Charlie is dead.") << endl;
    cout << "Case passed ..." << endl;

    cout << "Case 3: Aaron alive, Charlie dead" << endl;
    cout << "Bob is shooting at Aaron" << endl;
    aaron_alive = true; charlie_alive = false;
    Bob_shoots(aaron_alive, charlie_alive);
    assert(charlie_alive == false);
    cout << (aaron_alive ? "Bob misses." : "Aaron is dead.") << endl;
    cout << "Case passed ..." << endl;
}

void test_Charlie_shoots(void)
{
    cout << "Unit Testing 4: Function Charlie_shoots(Aaron_alive, Bob_alive)" << endl;
    bool aaron_alive, bob_alive;

    cout << "Case 1: Aaron alive, Bob alive" << endl;
    cout << "Charlie is shooting at Bob" << endl;
    aaron_alive = true; bob_alive = true;
    Charlie_shoots(aaron_alive, bob_alive);
    assert(aaron_alive == true && bob_alive == false);
    cout << "Bob is dead." << endl;
    cout << "Case passed ..." << endl;

    cout << "Case 2: Aaron dead, Bob alive" << endl;
    cout << "Charlie is shooting at Bob" << endl;
    aaron_alive = false; bob_alive = true;
    Charlie_shoots(aaron_alive, bob_alive);
    assert(aaron_alive == false && bob_alive == false);
    cout << "Bob is dead." << endl;
    cout << "Case passed ..." << endl;

    cout << "Case 3: Aaron alive, Bob dead" << endl;
    cout << "Charlie is shooting at Aaron" << endl;
    aaron_alive = true; bob_alive = false;
    Charlie_shoots(aaron_alive, bob_alive);
    assert(aaron_alive == false && bob_alive == false);
    cout << "Aaron is dead." << endl;
    cout << "Case passed ..." << endl;
}

void test_Aaron_shoots2(void)
{
    cout << "Unit Testing 5: Function Aaron_shoots2(Bob_alive, Charlie_alive)" << endl;
    bool bob_alive, charlie_alive;

    cout << "Case 1: Bob alive, Charlie alive" << endl;
    cout << "Aaron intentionally misses his first shot" << endl;
    bob_alive = true; charlie_alive = true;
    Aaron_shoots2(bob_alive, charlie_alive);
    assert(bob_alive == true && charlie_alive == true);
    cout << "Both Bob and Charlie are alive." << endl;
    cout << "Case passed ..." << endl;

    cout << "Case 2: Bob dead, Charlie alive" << endl;
    cout << "Aaron is shooting at Charlie" << endl;
    bob_alive = false; charlie_alive = true;
    Aaron_shoots2(bob_alive, charlie_alive);
    assert(bob_alive == false);
    cout << (charlie_alive ? "Aaron misses." : "Charlie is dead.") << endl;
    cout << "Case passed ..." << endl;

    cout << "Case 3: Bob alive, Charlie dead" << endl;
    cout << "Aaron is shooting at Bob" << endl;
    bob_alive = true; charlie_alive = false;
    Aaron_shoots2(bob_alive, charlie_alive);
    assert(charlie_alive == false);
    cout << (bob_alive ? "Aaron misses." : "Bob is dead.") << endl;
    cout << "Case passed ..." << endl;
}

// ==========================================
// ZOE: STRATEGY 1 SIMULATION
// ==========================================

double simulate_strategy1()
{
    int Aaron_wins = 0;
    int Bob_wins = 0;
    int Charlie_wins = 0;

    for (int i = 0; i < DUEL_COUNT; i++)
    {
        bool A_alive = true;
        bool B_alive = true;
        bool C_alive = true;

        while (at_least_two_alive(A_alive, B_alive, C_alive))
        {
            if (A_alive)
                Aaron_shoots1(B_alive, C_alive);

            if (B_alive)
                Bob_shoots(A_alive, C_alive);

            if (C_alive)
                Charlie_shoots(A_alive, B_alive);
        }

        if (A_alive)
            Aaron_wins++;
        else if (B_alive)
            Bob_wins++;
        else
            Charlie_wins++;
    }

    double Aaron_percentage =
        (double)Aaron_wins / DUEL_COUNT * 100;

    cout << "\nStrategy 1 Results" << endl;
    cout << "Aaron wins: " << Aaron_wins << endl;
    cout << "Bob wins: " << Bob_wins << endl;
    cout << "Charlie wins: " << Charlie_wins << endl;

    cout << "\nWin Percentages" << endl;

    cout << "Aaron: "
         << (double)Aaron_wins / DUEL_COUNT * 100 << "%" << endl;

    cout << "Bob: "
         << (double)Bob_wins / DUEL_COUNT * 100 << "%" << endl;

    cout << "Charlie: "
         << (double)Charlie_wins / DUEL_COUNT * 100 << "%" << endl;

    return Aaron_percentage;
}

