#include <iostream>
#include <string>
using namespace std;

string divideCRC(string bits, const string& generator) {
    for (size_t i = 0; i + generator.size() <= bits.size(); ++i) {
        if (bits[i] == '1')
            for (size_t j = 0; j < generator.size(); ++j)
                bits[i + j] = (bits[i + j] == generator[j]) ? '0' : '1';
    }
    return bits.substr(bits.size() - generator.size() + 1);
}

int main() {
    string data, generator;
    cout << "Enter data bits: ";
    cin >> data;
    cout << "Enter generator bits: ";
    cin >> generator;

    if (generator.size() < 2 || generator[0] != '1') {
        cout << "Invalid generator\n";
        return 1;
    }
    for (char bit : data + generator)
        if (bit != '0' && bit != '1') {
            cout << "Binary input only\n";
            return 1;
        }

    string appended = data + string(generator.size() - 1, '0');
    string remainder = divideCRC(appended, generator);
    string codeword = data + remainder;

    cout << "CRC remainder: " << remainder << '\n';
    cout << "Codeword: " << codeword << '\n';
    cout << "Enter received codeword: ";

    string received;
    cin >> received;
    if (received.size() != codeword.size()) {
        cout << "Length mismatch\n";
        return 1;
    }

    string check = divideCRC(received, generator);
    cout << "Receiver remainder: " << check << '\n';
    bool error = false;
    for (char bit : check)
        if (bit != '0')
            error = true;

    cout << (error ? "Error detected\n" : "No error detected\n");
    return 0;
}
