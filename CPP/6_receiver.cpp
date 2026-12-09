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
    address.sin_port = htons(9006);
    address.sin_addr.s_addr = INADDR_ANY;
    bind(sock, (sockaddr*)&address, sizeof(address));

    int drop;
    cout << "Frame to drop once (0 = none): ";
    cin >> drop;

    bool dropped = false;
    int expected = 1;
    char buffer[256];
    sockaddr_in sender{};
    socklen_t senderLength = sizeof(sender);

    cout << "Go-Back-N receiver on UDP 9006...\n";
    while (true) {
        int count = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                             (sockaddr*)&sender, &senderLength);
        if (count <= 0) continue;
        buffer[count] = '\0';
        string message(buffer);
        if (message == "DONE") break;

        int sequence = stoi(message.substr(1));
        if (!dropped && sequence == drop) {
            dropped = true;
            cout << "Dropped frame " << sequence << '\n';
            continue;
        }

        if (sequence == expected) {
            cout << "Accepted frame " << sequence << '\n';
            ++expected;
        } else {
            cout << "Discarded out-of-order frame " << sequence << '\n';
        }

        string ack = "ACK" + to_string(expected - 1);
        sendto(sock, ack.c_str(), ack.size(), 0, (sockaddr*)&sender, senderLength);
    }

    close(sock);
    return 0;
}
