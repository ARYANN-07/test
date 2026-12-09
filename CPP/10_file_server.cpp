
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
using namespace std;

int main() {
    int server, client;
    char buffer[1024];
    int bytes;

    // Create socket
    server = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind and listen
    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "Waiting for client..." << endl;

    // Accept client
    client = accept(server, NULL, NULL);

    // Create received file
    ofstream file("received.txt", ios::binary);

    // Receive file data
    while ((bytes = recv(client, buffer, sizeof(buffer), 0)) > 0) {
        file.write(buffer, bytes);
    }

    cout << "File received successfully!" << endl;

    file.close();
    close(client);
    close(server);

    return 0;
}
