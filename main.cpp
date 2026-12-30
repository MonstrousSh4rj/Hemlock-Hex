#include "HemLockHex.h"
int main() {
    while (true) {
        cout << "========================================" << endl;
        cout << "        H E M L O C K   H E X           " << endl;
        cout << "    Detective Investigation System      " << endl;
        cout << "========================================" << endl;
        cout << "1 New case   2 Open case   0 Exit\n";
        int choice = readNumber("Select: ", 0, 2);
        if (choice == 0) return 0;
        for (int i = 1; i <= 9; i++) {
            string path = "case0.txt";
            path[4] = char('0' + i);
            ifstream in(path);
            string header, title;
            if (getline(in, header) && getline(in, title) && header == "RedThread1")
                cout << i << "  " << title << "\n";
        }
        int slot = readNumber("Slot 1-9: ", 1, 9);
        string path = "case0.txt";
        path[4] = char('0' + slot);
        if (choice == 1) {
            if (ifstream(path).good()) {
                cout << "Occupied. Choose a free slot.\n";
                continue;
            }
            CaseFile current(readText("Case title: "));
            current.run(path);
        } else {
            CaseFile current;
            if (current.load(path)) current.run(path);
            else cout << "Missing or invalid case file.\n";
        }
    }
}
