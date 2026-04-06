#include <iostream>
#include <thread>
#include <chrono>
using namespace std;

class Elevator
{
private:

    int elevator_id;
    int current_floor;

public:

    Elevator(int id, int start_floor){
        elevator_id = id;
        current_floor = start_floor;
    }

    int get_floor() {
        return current_floor;
    };

    void display_floor(){
        cout << "Elevator " << elevator_id << " is now at floor " << current_floor << endl;
    };

    

    void move(int target_floor){
        if (current_floor < target_floor){
            for(int i = current_floor + 1; i < target_floor; i++){
                std::this_thread::sleep_for(std::chrono::seconds(1));
                current_floor = i;
                display_floor();
            }
            std::this_thread::sleep_for(std::chrono::seconds(1));
            current_floor = target_floor;
            cout << "Elevator " << elevator_id << " has arrived at floor " << current_floor << endl;
        }else if (current_floor > target_floor){
            for(int i = current_floor - 1; i > target_floor; i--){
                std::this_thread::sleep_for(std::chrono::seconds(1));
                current_floor = i;
                display_floor();
            }
            std::this_thread::sleep_for(std::chrono::seconds(1));
            current_floor = target_floor;
            cout << "Elevator " << elevator_id << " has arrived at floor " << current_floor << endl;
        }
    };
};