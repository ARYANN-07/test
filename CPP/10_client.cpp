
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
using namespace std;

int main() {
    int sock;
    char reply[100] = {};

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    // Connect to server
    connect(sock, (sockaddr*)&addr, sizeof(addr));

    // Send message
    string msg = "Hello from Client";
    send(sock, msg.c_str(), msg.size(), 0);

    // Receive reply
    int n = recv(sock, reply, sizeof(reply) - 1, 0);
    if (n > 0) {
        reply[n] = '\0';
        cout << "Server says: " << reply << endl;
    }

    close(sock);

    return 0;
}
