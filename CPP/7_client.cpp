
#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <arpa/inet.h>
using namespace std;

int main() {
    int sock, n, total, window, lost;
    char buffer[100];

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    timeval timeout{};
    timeout.tv_sec = 2;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
               &timeout, sizeof(timeout));

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    cout << "Total frames: ";
    cin >> total;
    cout << "Window size: ";
    cin >> window;

    vector<bool> acked(total + 1, false);

    for (int start = 1; start <= total; start += window) {
        int end = min(start + window - 1, total);

        cout << "\nSending window: ";
        for (int i = start; i <= end; i++) {
            cout << i << " ";
            string data = "D:" + to_string(i);
            sendto(sock, data.c_str(), data.size(), 0,
                   (sockaddr*)&server, sizeof(server));
        }
        cout << endl;

        int count = 0;
        for (int i = start; i <= end; i++)
            if (acked[i]) count++;

        while (count < end - start + 1) {
            sockaddr_in from{};
            socklen_t len = sizeof(from);

            n = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                         (sockaddr*)&from, &len);

            if (n <= 0) break;

            buffer[n] = '\0';
            string reply(buffer);

            if (reply.substr(0, 2) == "A:") {
                int id = stoi(reply.substr(2));

                if (id >= start && id <= end && !acked[id]) {
                    acked[id] = true;
                    count++;
                    cout << "ACK received for frame " << id << endl;
                }
            }
        }

        for (int i = start; i <= end; i++) {
            if (!acked[i]) {
                cout << "Retransmitting only frame " << i << endl;

                string data = "D:" + to_string(i);
                sendto(sock, data.c_str(), data.size(), 0,
                       (sockaddr*)&server, sizeof(server));

                sockaddr_in from{};
                socklen_t len = sizeof(from);

                n = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                             (sockaddr*)&from, &len);

                if (n > 0) {
                    buffer[n] = '\0';
                    string reply(buffer);

                    if (reply == "A:" + to_string(i)) {
                        acked[i] = true;
                        cout << "ACK received for frame " << i << endl;
                    }
                }
            }
        }
    }

    string done = "DONE";
    sendto(sock, done.c_str(), done.size(), 0,
           (sockaddr*)&server, sizeof(server));

    cout << "\nAll frames transmitted successfully." << endl;

    close(sock);
    return 0;
}
