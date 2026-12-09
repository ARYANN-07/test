#include <iostream>
#include <vector>
#include <mutex>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
using namespace std;

vector<sockaddr_in> peers;
mutex peersMutex;

bool samePeer(const sockaddr_in& first, const sockaddr_in& second) {
    return first.sin_addr.s_addr == second.sin_addr.s_addr &&
           first.sin_port == second.sin_port;
}

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(8086);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind");
        close(sock);
        return 1;
    }

    cout << "UDP chat server on 8086...\n";
    char buffer[1024];
    while (true) {
        sockaddr_in sender{};
        socklen_t senderLength = sizeof(sender);
        int count = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                             (sockaddr*)&sender, &senderLength);
        if (count <= 0) continue;

        lock_guard<mutex> lock(peersMutex);
        bool found = false;
        for (const sockaddr_in& peer : peers)
            if (samePeer(peer, sender))
                found = true;
        if (!found)
            peers.push_back(sender);

        for (const sockaddr_in& peer : peers)
            if (!samePeer(peer, sender))
                sendto(sock, buffer, count, 0,
                       (sockaddr*)&peer, sizeof(peer));
    }

    close(sock);
    return 0;
}
