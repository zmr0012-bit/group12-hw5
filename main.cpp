#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>

using namespace std;

// Function prototypes
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);

void test_at_least_two_alive(void);

void Aaron_shoots1(bool& B_alive, bool& C_alive);
void Bob_shoots(bool& A_alive, bool& C_alive);
void Charlie_shoots(bool& A_alive, bool& B_alive);
void Aaron_shoots2(bool& B_alive, bool& C_alive);

int main()
{
    srand(time(NULL));
    test_at_least_two_alive();

    return 0;
}

// Checks whether at least two people are alive
bool at_least_two_alive(bool a_alive, bool b_alive, bool c_alive)
{
    return (a_alive + b_alive + c_alive) >= 2;
}

// Tests at_least_two_alive()
void test_at_least_two_alive(void)
{
    assert(at_least_two_alive(true, true, true) == true);
    assert(at_least_two_alive(true, true, false) == true);
    assert(at_least_two_alive(true, false, true) == true);
    assert(at_least_two_alive(false, true, true) == true);

    assert(at_least_two_alive(true, false, false) == false);
    assert(at_least_two_alive(false, true, false) == false);
    assert(at_least_two_alive(false, false, true) == false);
    assert(at_least_two_alive(false, false, false) == false);

    cout << "All at_least_two_alive tests passed!" << endl;
}


