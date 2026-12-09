#include <iostream>
#include <string>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/time.h>
using namespace std;

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in receiver{};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9005);
    inet_pton(AF_INET, "127.0.0.1", &receiver.sin_addr);

    timeval timeout{1, 0};
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    int frameCount;
    cout << "Number of frames: ";
    cin >> frameCount;

    int sequence = 0;
    char buffer[256];
    for (int frame = 1; frame <= frameCount; ++frame) {
        string data = to_string(sequence) + "|Frame" + to_string(frame);
        bool acknowledged = false;

        while (!acknowledged) {
            sendto(sock, data.c_str(), data.size(), 0,
                   (sockaddr*)&receiver, sizeof(receiver));
            cout << "Sent frame " << frame << " with sequence " << sequence << '\n';

            int count = recvfrom(sock, buffer, sizeof(buffer) - 1, 0, nullptr, nullptr);
            if (count > 0) {
                buffer[count] = '\0';
                if (string(buffer) == "ACK" + to_string(sequence)) {
                    cout << "ACK received\n";
                    acknowledged = true;
                }
            } else {
                cout << "Timeout - retransmitting frame\n";
            }
        }
        sequence = 1 - sequence;
    }

    string done = "DONE";
    sendto(sock, done.c_str(), done.size(), 0, (sockaddr*)&receiver, sizeof(receiver));
    close(sock);
    return 0;
}
