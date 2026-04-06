#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include "Elevator.h"
using namespace std;

int main()
{
    int start_floor1 = 0;
    int start_floor2 = 0;

    /* Elevator1 init */
    cout << "Enter elevator1 start floor: ";
    while (true) {
        cin >> start_floor1;
        if (!cin.fail() && start_floor1 >= 0) break;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input, try again: ";
    }

    /* Elevator2 init */
    cout << "Enter elevator2 start floor: ";
    while (true) {
        cin >> start_floor2;
        if (!cin.fail() && start_floor2 >= 0) break;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input, try again: ";
    }

    Elevator elevator1(1, start_floor1);
    Elevator elevator2(2, start_floor2);

    int move_floor1 = 0;
    int move_floor2 = 0;

    /* elevator1's target floor */
    cout << "Enter floor for elevator1: ";
    while (true) {
        cin >> move_floor1;
        if (!cin.fail() && move_floor1 >= 0) break;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Can't arrive, try again:";
    }

    /* elevator2's target floor */
    cout << "Enter floor for elevator2: ";
    while (true) {
        cin >> move_floor2;
        if (!cin.fail() && move_floor2 >= 0) break;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Can't arrive, try again:";
    }

    elevator1.move(move_floor1);
    elevator2.move(move_floor2);

}
//to-do list
/*
1. The elevator moving speed is one floor per second.
2. Implement Unit T est.
3. Remote Control: Implement client and server into this simulator. This is the use case
for a security guard monitoring the elevator remotely in the central control room.
4.Implement a user interface that allows users to input their current floor and the
desired floor number. The program should move the elevators to the specified floors
and display their current floors.
*/
    




