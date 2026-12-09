#include <iostream>
#include <string>
#include <vector>
using namespace std;

void printLevels(const string& name, const vector<string>& levels) {
    cout << name << ": ";
    for (const string& level : levels)
        cout << level << " ";
    cout << '\n';
}

int main() {
    string bits;
    cout << "Enter binary data: ";
    cin >> bits;

    for (char bit : bits)
        if (bit != '0' && bit != '1') {
            cout << "Invalid binary input\n";
            return 1;
        }

    vector<string> unipolar, polar, nrzi, ami, manchester, differential;
    int nrziLevel = 1, amiLevel = -1, diffLevel = 1;

    for (char bit : bits) {
        int b = bit - '0';
        unipolar.push_back(b ? "+1" : "0");
        polar.push_back(b ? "-1" : "+1");

        if (b) nrziLevel = -nrziLevel;
        nrzi.push_back(nrziLevel == 1 ? "+1" : "-1");

        if (b) {
            amiLevel = -amiLevel;
            ami.push_back(amiLevel == 1 ? "+1" : "-1");
        } else {
            ami.push_back("0");
        }

        if (b) {
            manchester.push_back("-1");
            manchester.push_back("+1");
        } else {
            manchester.push_back("+1");
            manchester.push_back("-1");
        }

        if (!b) diffLevel = -diffLevel;
        differential.push_back(diffLevel == 1 ? "+1" : "-1");
        diffLevel = -diffLevel;
        differential.push_back(diffLevel == 1 ? "+1" : "-1");
    }

    printLevels("Unipolar NRZ", unipolar);
    printLevels("Polar NRZ-L", polar);
    printLevels("NRZ-I", nrzi);
    printLevels("Bipolar AMI", ami);
    printLevels("Manchester", manchester);
    printLevels("Differential Manchester", differential);
    return 0;
}
