#include <iostream>
#include <fstream>
#include <string>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
using namespace std;

int main(int argc, char* argv[]) {
    string inputName = argc > 1 ? argv[1] : "audio.mp3";
    ifstream input(inputName, ios::binary);
    if (!input) {
        cerr << "Cannot open " << inputName << '\n';
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8083);
    inet_pton(AF_INET, argc > 2 ? argv[2] : "127.0.0.1", &server.sin_addr);

    if (connect(sock, (sockaddr*)&server, sizeof(server)) < 0) {
        perror("connect");
        close(sock);
        return 1;
    }

    char buffer[4096];
    while (input) {
        input.read(buffer, sizeof(buffer));
        streamsize count = input.gcount();
        streamsize sent = 0;
        while (sent < count) {
            ssize_t result = send(sock, buffer + sent, count - sent, 0);
            if (result <= 0) {
                perror("send");
                close(sock);
                return 1;
            }
            sent += result;
        }
    }

    shutdown(sock, SHUT_WR);
    input.close();
    close(sock);
    cout << "Sent " << inputName << '\n';
    return 0;
}
