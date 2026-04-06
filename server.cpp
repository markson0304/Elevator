#include <iostream>
#include <string>
#include <sys/socket.h> 
#include <netinet/in.h>
#include <unistd.h> 
#include <thread>
#include <mutex>
#include <list>
#include "Elevator.h"

using namespace std;

list<int> clients;
mutex clients_mutex;

mutex elevator1_mutex;
mutex elevator2_mutex;
Elevator elevator1(1, 1);
Elevator elevator2(2, 1);

void broadcast_status() {
    int last_floor1 = elevator1.get_floor();
    int last_floor2 = elevator2.get_floor();

    while (true) {
        this_thread::sleep_for(chrono::seconds(1));

        elevator1_mutex.lock();
        int floor1 = elevator1.get_floor();
        elevator1_mutex.unlock();

        elevator2_mutex.lock();
        int floor2 = elevator2.get_floor();
        elevator2_mutex.unlock();

        if (floor1 != last_floor1 || floor2 != last_floor2) {
            last_floor1 = floor1;
            last_floor2 = floor2;

            string status = "Elevator 1: floor " + to_string(floor1) +
                            " | Elevator 2: floor " + to_string(floor2) + "\n";

            clients_mutex.lock();
            for (int fd : clients) {
                send(fd, status.c_str(), status.size(), 0);
            }
            clients_mutex.unlock();
        }
    }
}

void handle_client(int client_fd) {

    // Add client to list
    clients_mutex.lock();
    clients.push_back(client_fd);
    clients_mutex.unlock();

    while (true) {
        char buffer[1024] = {0};
        int bytes = read(client_fd, buffer, 1024);
        if (bytes <= 0) break;
        string command(buffer);
        int elevator_id, target_floor;

        if (command.find("move") == 0) {
            sscanf(buffer, "move %d %d", &elevator_id, &target_floor);
            if (elevator_id == 1) {
                elevator1_mutex.lock();
                elevator1.move(target_floor);
                elevator1_mutex.unlock();
            } else if (elevator_id == 2) {
                elevator2_mutex.lock();
                elevator2.move(target_floor);
                elevator2_mutex.unlock();
            }
            string response = "Elevator " + to_string(elevator_id) + " is now at floor " +
                to_string(elevator_id == 1 ? elevator1.get_floor() : elevator2.get_floor());
            send(client_fd, response.c_str(), response.size(), 0);
        } else if (command.find("status") == 0) {
            sscanf(buffer, "status %d", &elevator_id);
            string response = "Elevator " + to_string(elevator_id) + " is now at floor " +
                to_string(elevator_id == 1 ? elevator1.get_floor() : elevator2.get_floor());
            send(client_fd, response.c_str(), response.size(), 0);
        } else {
            string response = "Invalid command. Use: move <id> <floor> or status <id>";
            send(client_fd, response.c_str(), response.size(), 0);
        }
    }
    
    // Remove client from list
    clients_mutex.lock();
    clients.remove(client_fd);
    clients_mutex.unlock();

    close(client_fd);
}

int main() {

    cout << "Server started, waiting for connection..." << endl;

    // Create a socket
    // AF_INET -> IPv4因特網域 （兩台主機透過網路進行資料傳輸）
    // SOCK_STREAM -> 序列化的連接導向通訊。對應的protocol為TCP。
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1){
        cout << "Fail to create a socket." << endl;
        return 1;
    }

    // Set the socket to an ip address and port
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;  
    address.sin_port = htons(8080);        

    // bind the socket address
    if (::bind(server_fd, (struct sockaddr*)&address, sizeof(address)) == -1) {
        cout << "Bind failed" << endl;
        return 1;
    }

    // Start monitoring, at most three listening in the queue
    if (listen(server_fd, 3) == -1) {
        cout << "Listen failed" << endl;
        return 1;
    }

    thread broadcast_thread(broadcast_status);
    broadcast_thread.detach();

    while (true) {
      int client_fd = accept(server_fd, nullptr, nullptr);
      cout << "Client connected!" << endl;
      thread t(handle_client, client_fd);
      t.detach();
    }
    

    // close connect
    close(server_fd);

    return 0;
}
