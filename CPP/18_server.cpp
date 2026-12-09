
#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>
#include <vector>
#include <cstring>

using namespace std;

// Stores all connected client sockets
vector<int> clients;

// Lock to protect the client list
pthread_mutex_t lock1 = PTHREAD_MUTEX_INITIALIZER;

// Handles each client in a separate thread
void* handleClient(void* arg) {

    int client = *(int*)arg;
    delete (int*)arg;

    char buffer[1024];
    int n;

    // Receive messages from this client
    while ((n = recv(client, buffer, sizeof(buffer) - 1, 0)) > 0) {

        buffer[n] = '\0';

        // Lock the client list
        pthread_mutex_lock(&lock1);

        // Send message to every other client
        for (int c : clients) {
            if (c != client) {
                send(c, buffer, n, 0);
            }
        }

        pthread_mutex_unlock(&lock1);
    }

    // Remove disconnected client
    pthread_mutex_lock(&lock1);

    for (int i = 0; i < clients.size(); i++) {
        if (clients[i] == client) {
            clients.erase(clients.begin() + i);
            break;
        }
    }

    pthread_mutex_unlock(&lock1);

    close(client);

    return NULL;
}

int main() {

    // Create TCP socket
    int server = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server address
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to port 8080
    bind(server, (sockaddr*)&addr, sizeof(addr));

    // Start listening
    listen(server, 5);

    cout << "Chat Server Started..." << endl;

    while (true) {

        // Accept a new client
        int client = accept(server, NULL, NULL);

        if (client < 0)
            continue;

        // Add client to list
        pthread_mutex_lock(&lock1);
        clients.push_back(client);
        pthread_mutex_unlock(&lock1);

        cout << "New Client Connected!" << endl;

        // Create a separate thread for this client
        pthread_t thread;

        pthread_create(&thread, NULL, handleClient,
                       new int(client));

        pthread_detach(thread);
    }

    close(server);
    return 0;
}
