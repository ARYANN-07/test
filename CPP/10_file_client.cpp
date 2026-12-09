
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
using namespace std;

int main() {
    int sock;
    char buffer[1024];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    // Connect to server
    connect(sock, (sockaddr*)&addr, sizeof(addr));

    // Open file
    ifstream file("send.txt", ios::binary);

    if (!file) {
        cout << "File not found!" << endl;
        close(sock);
        return 1;
    }

    // Send file in chunks
    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
        send(sock, buffer, file.gcount(), 0);
    }

    cout << "File sent successfully!" << endl;

    file.close();
    close(sock);

    return 0;
}
