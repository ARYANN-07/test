#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
using namespace std;

int main() {
    int sock, a, b, result;
    char op;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (sockaddr*)&server, sizeof(server));

    cout << "Enter first number: ";
    cin >> a;

    cout << "Enter operator (+, -, *, /): ";
    cin >> op;

    cout << "Enter second number: ";
    cin >> b;

    send(sock, &a, sizeof(a), 0);
    send(sock, &b, sizeof(b), 0);
    send(sock, &op, sizeof(op), 0);

    recv(sock, &result, sizeof(result), 0);

    cout << "Result from server: " << result << endl;

    close(sock);
    return 0;
}