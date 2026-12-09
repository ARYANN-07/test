
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
using namespace std;

int main() {
    int server, client;
    char msg[100] = {};

    // Create socket
    server = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    bind(server, (sockaddr*)&addr, sizeof(addr));

    // Listen for client
    listen(server, 1);

    cout << "Server waiting..." << endl;

    // Accept client
    client = accept(server, NULL, NULL);

    // Receive message
    int n = recv(client, msg, sizeof(msg) - 1, 0);
    if (n > 0) {
        msg[n] = '\0';
        cout << "Client says: " << msg << endl;
    }

    // Send reply
    string reply = "Hello from Server";
    send(client, reply.c_str(), reply.size(), 0);

    close(client);
    close(server);

    return 0;
}
