
#include <iostream>
#include <string>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
using namespace std;

int main() {
    int sock, bytes, lost, seq;
    char buffer[100];

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (sockaddr*)&addr, sizeof(addr));

    cout << "Enter frame number to drop once (0 for none): ";
    cin >> lost;

    cout << "Receiver waiting..." << endl;

    bool dropped = false;

    while (true) {
        sockaddr_in client{};
        socklen_t len = sizeof(client);

        bytes = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                         (sockaddr*)&client, &len);

        if (bytes <= 0) continue;

        buffer[bytes] = '\0';
        string msg(buffer);

        if (msg == "DONE") break;

        if (msg[0] == 'D') {
            seq = stoi(msg.substr(2));

            if (seq == lost && !dropped) {
                cout << "Frame " << seq << " lost!" << endl;
                dropped = true;
                continue;
            }

            cout << "Frame " << seq << " received. Sending ACK." << endl;

            string ack = "A:" + to_string(seq);
            sendto(sock, ack.c_str(), ack.size(), 0,
                   (sockaddr*)&client, len);
        }
    }

    cout << "Transmission completed." << endl;
    close(sock);
    return 0;
}
