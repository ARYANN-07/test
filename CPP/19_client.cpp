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
        if (count <= 0) break;
        buffer[count] = '\0';
        cout << '\n' << buffer << endl;
    }
}

int main(int argc, char* argv[]) {
    int socketDescriptor = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8086);
    inet_pton(AF_INET, argc > 1 ? argv[1] : "127.0.0.1", &server.sin_addr);

    if (connect(socketDescriptor, (sockaddr*)&server, sizeof(server)) < 0) {
        perror("connect");
        close(socketDescriptor);
        return 1;
    }

    thread receiver(receiveMessages, socketDescriptor);
    cout << "UDP chat ready. Type messages; /quit to exit.\n";

    string message;
    while (getline(cin, message) && message != "/quit")
        send(socketDescriptor, message.c_str(), message.size(), 0);

    running = false;
    close(socketDescriptor);
    receiver.join();
    return 0;
}
