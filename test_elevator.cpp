#include <iostream>
#include <gtest/gtest.h>
#include "Elevator.h"
using namespace std;

TEST(ElevatorTest, MoveUp) {
    Elevator e(1, 1);
    e.move(5);
    EXPECT_EQ(e.get_floor(), 5);
}

TEST(ElevatorTest, MoveDown) {
    Elevator e(1, 10);
    e.move(3);
    EXPECT_EQ(e.get_floor(), 3);
}

TEST(ElevatorTest, AlreadyAtFloor) {
    Elevator e(1, 5);
    e.move(5);
    EXPECT_EQ(e.get_floor(), 5);
}

TEST(ElevatorTest, InitialFloor) {
    Elevator e(1, 7);
    EXPECT_EQ(e.get_floor(), 7);
}

TEST(ElevatorTest, MoveUpOneFloor) {
    Elevator e(1, 3);
    e.move(4);
    EXPECT_EQ(e.get_floor(), 4);
}

TEST(ElevatorTest, MoveDownOneFloor) {
    Elevator e(1, 3);
    e.move(2);
    EXPECT_EQ(e.get_floor(), 2);
}

TEST(ElevatorTest, ConsecutiveMoves) {
    Elevator e(1, 1);
    e.move(3);
    e.move(6);
    EXPECT_EQ(e.get_floor(), 6);
}