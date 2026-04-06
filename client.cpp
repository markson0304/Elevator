#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>   // inet_pton (convert IP string to binary)
#include <unistd.h>
#include <thread>

using namespace std;

void receive_messages(int client_fd) {
    while (true) {
        char buffer[1024] = {0};
        int bytes = read(client_fd, buffer, 1024);
        if (bytes <= 0) break;
        cout << "\033[2K\r";          // 清除當前行
        cout << "[Status] " << buffer;
        cout << "\nEnter command: " << flush;
    }
}

int main() {
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    connect(client_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    // Start receive thread after connecting
    thread recv_thread(receive_messages, client_fd);
    recv_thread.detach();

    // Main thread: send commands
    cout << "Enter command: " << flush;
    while (true) {
        string message;
        getline(cin, message);
        if (message == "quit") break;
        send(client_fd, message.c_str(), message.size(), 0);
    }

      close(client_fd);
      return 0;
  }
