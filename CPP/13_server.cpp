#include <iostream>
#include <fstream>
#include <cstdint>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
using namespace std;

struct Packet {
    uint32_t sequence;
    uint32_t length;
    char data[1024];
};

int main(int argc, char* argv[]) {
    string outputName = argc > 1 ? argv[1] : "received_udp_file.bin";
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(8084);
    address.sin_addr.s_addr = INADDR_ANY;
    bind(sock, (sockaddr*)&address, sizeof(address));

    ofstream output(outputName, ios::binary);
    if (!output) {
        cerr << "Cannot create " << outputName << '\n';
        close(sock);
        return 1;
    }

    cout << "Waiting for UDP file on 8084...\n";
    Packet packet{};
    sockaddr_in sender{};
    socklen_t senderLength = sizeof(sender);

    while (true) {
        int count = recvfrom(sock, &packet, sizeof(packet), 0,
                             (sockaddr*)&sender, &senderLength);
        if (count < 8) continue;
        if (packet.length == 0) break;
        if (packet.length > sizeof(packet.data)) continue;
        output.write(packet.data, packet.length);
        cout << "Received chunk " << packet.sequence
             << " (" << packet.length << " bytes)\n";
    }

    output.close();
    close(sock);
    cout << "Saved as " << outputName << '\n';
    return 0;
}
