#include <iostream>
#include <fstream>
#include <cstdint>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
using namespace std;

struct Packet {
    uint32_t sequence;
    uint32_t length;
    char data[1024];
};

int main(int argc, char* argv[]) {
    string inputName = argc > 1 ? argv[1] : "sample.txt";
    ifstream input(inputName, ios::binary);
    if (!input) {
        cerr << "Cannot open " << inputName << '\n';
        return 1;
    }

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8084);
    inet_pton(AF_INET, argc > 2 ? argv[2] : "127.0.0.1", &server.sin_addr);

    Packet packet{};
    uint32_t sequence = 0;
    while (input) {
        input.read(packet.data, sizeof(packet.data));
        streamsize count = input.gcount();
        if (count > 0) {
            packet.sequence = sequence++;
            packet.length = static_cast<uint32_t>(count);
            sendto(sock, &packet, 8 + count, 0,
                   (sockaddr*)&server, sizeof(server));
        }
    }

    packet.sequence = sequence;
    packet.length = 0;
    sendto(sock, &packet, 8, 0, (sockaddr*)&server, sizeof(server));

    input.close();
    close(sock);
    cout << "Sent " << inputName << '\n';
    return 0;
}
