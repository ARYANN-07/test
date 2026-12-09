#include <iostream>
#include <string>
#include <cstring>
#include <arpa/inet.h>
#include <netdb.h>
using namespace std;

int main() {
    string input;
    cout << "Enter hostname or IPv4 address: ";
    cin >> input;

    in_addr address{};
    if (inet_pton(AF_INET, input.c_str(), &address) == 1) {
        sockaddr_in socketAddress{};
        socketAddress.sin_family = AF_INET;
        socketAddress.sin_addr = address;

        char host[NI_MAXHOST];
        int result = getnameinfo((sockaddr*)&socketAddress, sizeof(socketAddress),
                                 host, sizeof(host), nullptr, 0, NI_NAMEREQD);
        if (result == 0)
            cout << "Host name: " << host << '\n';
        else
            cout << "Reverse lookup not available: " << gai_strerror(result) << '\n';
    } else {
        addrinfo hints{};
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_STREAM;

        addrinfo* results = nullptr;
        int result = getaddrinfo(input.c_str(), nullptr, &hints, &results);
        if (result != 0) {
            cout << "Lookup failed: " << gai_strerror(result) << '\n';
            return 1;
        }

        for (addrinfo* entry = results; entry; entry = entry->ai_next) {
            char ip[INET_ADDRSTRLEN];
            sockaddr_in* socketAddress = (sockaddr_in*)entry->ai_addr;
            if (inet_ntop(AF_INET, &socketAddress->sin_addr, ip, sizeof(ip)))
                cout << input << " -> " << ip << '\n';
        }
        freeaddrinfo(results);
    }
    return 0;
}
