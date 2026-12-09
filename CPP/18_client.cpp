#include <iostream>
#include <thread>
#include <atomic>
#include <string>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
using namespace std;

atomic<bool> running(true);

void receiveMessages(int socketDescriptor) {
    char buffer[1024];
    while (running) {
        int count = recv(socketDescriptor, buffer, sizeof(buffer) - 1, 0);
        if (count <= 0) {
            running = false;
            break;
        }
        buffer[count] = '\0';
        cout << '\n' << buffer << flush;
    }
}

int main(int argc, char* argv[]) {
    int socketDescriptor = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8085);
    inet_pton(AF_INET, argc > 1 ? argv[1] : "127.0.0.1", &server.sin_addr);

    if (connect(socketDescriptor, (sockaddr*)&server, sizeof(server)) < 0) {
        perror("connect");
        close(socketDescriptor);
        return 1;
    }

    thread receiver(receiveMessages, socketDescriptor);
    cout << "Connected. Type messages; /quit to exit.\n";

    string message;
    while (getline(cin, message) && message != "/quit") {
        message += '\n';
        send(socketDescriptor, message.c_str(), message.size(), 0);
    }

    running = false;
    shutdown(socketDescriptor, SHUT_RDWR);
    close(socketDescriptor);
    receiver.join();
    return 0;
}
