#include <iostream>
#include <string>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
using namespace std;

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(9005);
    address.sin_addr.s_addr = INADDR_ANY;
    bind(sock, (sockaddr*)&address, sizeof(address));

    int drop;
    cout << "Sequence number to drop once (0 = none): ";
    cin >> drop;
    bool dropped = false;

    cout << "Stop-and-Wait receiver listening on UDP 9005...\n";
    char buffer[256];
    sockaddr_in sender{};
    socklen_t senderLength = sizeof(sender);

    while (true) {
        int count = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                             (sockaddr*)&sender, &senderLength);
        if (count <= 0) continue;
        buffer[count] = '\0';
        string message(buffer);
        if (message == "DONE") break;

        int sequence = message[0] - '0';
        if (!dropped && sequence == drop) {
            dropped = true;
            cout << "Simulated loss of frame " << sequence << '\n';
            continue;
        }

        string ack = "ACK" + to_string(sequence);
        sendto(sock, ack.c_str(), ack.size(), 0, (sockaddr*)&sender, senderLength);
        cout << "Received frame " << sequence << "; sent " << ack << '\n';
    }

    close(sock);
    return 0;
}
