#include <iostream>
#include <string>
using namespace std;

int main() {
    string data;
    cout << "Enter 7 data bits: ";
    cin >> data;

    if (data.size() != 7) {
        cout << "Enter exactly 7 bits\n";
        return 1;
    }
    for (char bit : data)
        if (bit != '0' && bit != '1') {
            cout << "Invalid binary input\n";
            return 1;
        }

    int code[12] = {};
    int index = 0;
    for (int position = 1; position <= 11; ++position)
        if (position != 1 && position != 2 && position != 4 && position != 8)
            code[position] = data[index++] - '0';

    for (int parity = 1; parity <= 8; parity *= 2) {
        int sum = 0;
        for (int position = 1; position <= 11; ++position)
            if (position & parity)
                sum ^= code[position];
        code[parity] = sum;
    }

    cout << "Encoded 11-bit code: ";
    for (int position = 1; position <= 11; ++position)
        cout << code[position];

    cout << "\nEnter error position (0 for none, 1-11): ";
    int error;
    cin >> error;
    if (error < 0 || error > 11) {
        cout << "Invalid position\n";
        return 1;
    }
    if (error)
        code[error] ^= 1;

    int syndrome = 0;
    for (int parity = 1; parity <= 8; parity *= 2) {
        int sum = 0;
        for (int position = 1; position <= 11; ++position)
            if (position & parity)
                sum ^= code[position];
        if (sum)
            syndrome += parity;
    }

    cout << "Syndrome / error position: " << syndrome << '\n';
    if (syndrome >= 1 && syndrome <= 11)
        code[syndrome] ^= 1;

    cout << "Corrected code: ";
    for (int position = 1; position <= 11; ++position)
        cout << code[position];

    cout << "\nRecovered data: ";
    for (int position = 1; position <= 11; ++position)
        if (position != 1 && position != 2 && position != 4 && position != 8)
            cout << code[position];
    cout << '\n';
    return 0;
}
