#include <iostream>
#include <fstream>
#include <string>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
using namespace std;

int main(int argc, char* argv[]) {
    string outputName = argc > 1 ? argv[1] : "received_media.bin";
    int server = socket(AF_INET, SOCK_STREAM, 0);
    int option = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(8083);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server, (sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind");
        return 1;
    }
    listen(server, 1);

    cout << "Waiting for media file on TCP 8083...\n";
    int client = accept(server, nullptr, nullptr);
    ofstream output(outputName, ios::binary);
    if (!output) {
        cerr << "Cannot create output file\n";
        close(client);
        close(server);
        return 1;
    }

    char buffer[4096];
    ssize_t count;
    while ((count = recv(client, buffer, sizeof(buffer), 0)) > 0)
        output.write(buffer, count);

    output.close();
    close(client);
    close(server);
    cout << "Saved as " << outputName << '\n';
    return 0;
}
