#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>

using namespace std;

// Number of duels
const int DUEL_COUNT = 10000;

// Hit odds
const int AARON_HIT_ODDS = 3;
const int BOB_HIT_ODDS = 2;
const int CHARLIE_HIT_ODDS = 1;

// Function prototypes
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);

void Aaron_shoots1(bool& B_alive, bool& C_alive);
void Bob_shoots(bool& A_alive, bool& C_alive);
void Charlie_shoots(bool& A_alive, bool& B_alive);
void Aaron_shoots2(bool& B_alive, bool& C_alive);

void test_at_least_two_alive(void);
void test_Aaron_shoots1(void);
void test_Bob_shoots(void);
void test_Charlie_shoots(void);
void test_Aaron_shoots2(void);

double simulate_strategy1();
double simulate_strategy2();

int main()
{
    srand(time(0));

    // Run all five unit tests
    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    // Run both strategies
    double strategy1 = simulate_strategy1();
    double strategy2 = simulate_strategy2();

    // Compare Aaron's win percentages
    cout << "\nStrategy Comparison" << endl;

    cout << "Aaron's Strategy 1 win percentage: "
         << strategy1 << "%" << endl;

    cout << "Aaron's Strategy 2 win percentage: "
         << strategy2 << "%" << endl;

    if (strategy2 > strategy1)
        cout << "Strategy 2 is better than strategy 1." << endl;
    else
        cout << "Strategy 1 had a higher result in this simulation." << endl;

    return 0;
}

// ==========================================
// ZOE: AT LEAST TWO ALIVE
// ==========================================

bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive)
{
    int alive_count = 0;

    if (A_alive)
        alive_count++;

    if (B_alive)
        alive_count++;

    if (C_alive)
        alive_count++;

    return alive_count >= 2;
}

// ==========================================
// ZOE: UNIT TEST FOR AT LEAST TWO ALIVE
// ==========================================

void test_at_least_two_alive(void)
{
    cout << "Unit Testing 1: Function at_least_two_alive()" << endl;

    cout << "Case 1: All three alive" << endl;
    assert(at_least_two_alive(true, true, true) == true);
    cout << "Case passed ..." << endl;

    cout << "Case 2: Aaron and Bob alive" << endl;
    assert(at_least_two_alive(true, true, false) == true);
    cout << "Case passed ..." << endl;

    cout << "Case 3: Aaron and Charlie alive" << endl;
    assert(at_least_two_alive(true, false, true) == true);
    cout << "Case passed ..." << endl;

    cout << "Case 4: Bob and Charlie alive" << endl;
    assert(at_least_two_alive(false, true, true) == true);
    cout << "Case passed ..." << endl;

    cout << "Case 5: Only Aaron alive" << endl;
    assert(at_least_two_alive(true, false, false) == false);
    cout << "Case passed ..." << endl;

    cout << "Case 6: Only Bob alive" << endl;
    assert(at_least_two_alive(false, true, false) == false);
    cout << "Case passed ..." << endl;

    cout << "Case 7: Only Charlie alive" << endl;
    assert(at_least_two_alive(false, false, true) == false);
    cout << "Case passed ..." << endl;

    cout << "Case 8: Nobody alive" << endl;
    assert(at_least_two_alive(false, false, false) == false);
    cout << "Case passed ..." << endl;
}

// ==========================================
// ANDREW: SHOOTING FUNCTIONS
// ==========================================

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

// ==========================================
// ANDREW: UNIT TESTS FOR SHOOTING FUNCTIONS
// ==========================================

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
    int total_Aaron_wins = 0;
    int total_Bob_wins = 0;
    int total_Charlie_wins = 0;

    for (int run = 1; run <= 10; run++)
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

        total_Aaron_wins += Aaron_wins;
        total_Bob_wins += Bob_wins;
        total_Charlie_wins += Charlie_wins;

        cout << "\nStrategy 1 - Run " << run << endl;
        cout << "Aaron: " << Aaron_wins << endl;
        cout << "Bob: " << Bob_wins << endl;
        cout << "Charlie: " << Charlie_wins << endl;
    }

    cout << "\nStrategy 1 Overall Results" << endl;
    cout << "Aaron: " << total_Aaron_wins << endl;
    cout << "Bob: " << total_Bob_wins << endl;
    cout << "Charlie: " << total_Charlie_wins << endl;

    cout << "\nWin Percentages" << endl;
    cout << "Aaron: " << (double)total_Aaron_wins / (DUEL_COUNT * 10) * 100 << "%" << endl;
    cout << "Bob: " << (double)total_Bob_wins / (DUEL_COUNT * 10) * 100 << "%" << endl;
    cout << "Charlie: " << (double)total_Charlie_wins / (DUEL_COUNT * 10) * 100 << "%" << endl;

    return (double)total_Aaron_wins / (DUEL_COUNT * 10) * 100;
}

// ==========================================
// ZOE: STRATEGY 2 SIMULATION
// ==========================================

double simulate_strategy2()
{
    int total_Aaron_wins = 0;
    int total_Bob_wins = 0;
    int total_Charlie_wins = 0;

    for (int run = 1; run <= 10; run++)
    {
        int Aaron_wins = 0;
        int Bob_wins = 0;
        int Charlie_wins = 0;

        for (int i = 0; i < DUEL_COUNT; i++)
        {
            bool A_alive = true;
            bool B_alive = true;
            bool C_alive = true;
            bool first_Aaron_turn = true;

            while (at_least_two_alive(A_alive, B_alive, C_alive))
            {
                if (A_alive)
                {
                    if (first_Aaron_turn)
                    {
                        Aaron_shoots2(B_alive, C_alive);
                        first_Aaron_turn = false;
                    }
                    else
                    {
                        Aaron_shoots1(B_alive, C_alive);
                    }
                }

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

        total_Aaron_wins += Aaron_wins;
        total_Bob_wins += Bob_wins;
        total_Charlie_wins += Charlie_wins;

        cout << "\nStrategy 2 - Run " << run << endl;
        cout << "Aaron: " << Aaron_wins << endl;
        cout << "Bob: " << Bob_wins << endl;
        cout << "Charlie: " << Charlie_wins << endl;
    }

    cout << "\nStrategy 2 Overall Results" << endl;
    cout << "Aaron: " << total_Aaron_wins << endl;
    cout << "Bob: " << total_Bob_wins << endl;
    cout << "Charlie: " << total_Charlie_wins << endl;

    cout << "\nWin Percentages" << endl;
    cout << "Aaron: " << (double)total_Aaron_wins / (DUEL_COUNT * 10) * 100 << "%" << endl;
    cout << "Bob: " << (double)total_Bob_wins / (DUEL_COUNT * 10) * 100 << "%" << endl;
    cout << "Charlie: " << (double)total_Charlie_wins / (DUEL_COUNT * 10) * 100 << "%" << endl;

    return (double)total_Aaron_wins / (DUEL_COUNT * 10) * 100;
}



