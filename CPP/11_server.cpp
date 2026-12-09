#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
using namespace std;

int main() {
    int server, client;
    int a, b, result;
    char op;

    server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "Waiting for client..." << endl;

    client = accept(server, NULL, NULL);

    recv(client, &a, sizeof(a), 0);
    recv(client, &b, sizeof(b), 0);
    recv(client, &op, sizeof(op), 0);

    switch(op) {
        case '+': result = a + b; break;
        case '-': result = a - b; break;
        case '*': result = a * b; break;
        case '/':
            if (b == 0) {
                result = 0;
                break;
            }
            result = a / b;
            break;
        default: result = 0;
    }

    send(client, &result, sizeof(result), 0);

    cout << "Result: " << result << endl;

    close(client);
    close(server);

    return 0;
}