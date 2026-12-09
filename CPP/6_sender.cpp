#include <iostream>
#include <string>
#include <algorithm>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/time.h>
using namespace std;

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in receiver{};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9006);
    inet_pton(AF_INET, "127.0.0.1", &receiver.sin_addr);

    timeval timeout{1, 0};
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    int frameCount, windowSize;
    cout << "Total frames and window size: ";
    cin >> frameCount >> windowSize;

    int base = 1;
    char buffer[256];
    while (base <= frameCount) {
        int end = min(base + windowSize - 1, frameCount);
        for (int frame = base; frame <= end; ++frame) {
            string data = "D" + to_string(frame);
            sendto(sock, data.c_str(), data.size(), 0,
                   (sockaddr*)&receiver, sizeof(receiver));
            cout << "Sent " << frame << ' ';
        }
        cout << '\n';

        while (base <= end) {
            int count = recvfrom(sock, buffer, sizeof(buffer) - 1, 0, nullptr, nullptr);
            if (count <= 0) {
                cout << "Timeout: go back to frame " << base << '\n';
                break;
            }
            buffer[count] = '\0';
            string ack(buffer);
            if (ack.rfind("ACK", 0) == 0) {
                int acknowledged = stoi(ack.substr(3));
                if (acknowledged >= base) {
                    base = acknowledged + 1;
                    cout << "Cumulative ACK " << acknowledged
                         << "; new base " << base << '\n';
                }
            }
        }
    }

    string done = "DONE";
    sendto(sock, done.c_str(), done.size(), 0, (sockaddr*)&receiver, sizeof(receiver));
    close(sock);
    cout << "All frames acknowledged\n";
    return 0;
}
