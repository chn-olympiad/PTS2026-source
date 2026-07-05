#include <iostream>
#include <fstream>
#include <vector>
#include <deque>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BOLD    "\033[1m"

int main(int argc, char* argv[]) {
    if (argc != 4) {
        cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << endl;
        return 1;
    }

    ifstream fin(argv[1]);
    ifstream fout(argv[2]);
    ifstream fans(argv[3]);

    if (!fin) {
        cerr << RED << "Error: Cannot open input file " << argv[1] << RESET << endl;
        return 1;
    }
    if (!fout) {
        cerr << RED << "Error: Cannot open output file " << argv[2] << RESET << endl;
        return 1;
    }

    int id, T;
    if (!(fin >> id >> T)) {
        cerr << RED << "Error: Input file format error (cannot read id and T)" << RESET << endl;
        return 1;
    }

    int passed_cases = 0;
    int total_cases = T;
    bool all_ok = true;

    for (int t = 1; t <= T; ++t) {
        int n, m;
        fin >> n >> m;
        vector<int> a(n);
        for (int i = 0; i < n; i++) fin >> a[i];
        vector<int> b(m);
        for (int i = 0; i < m; i++) fin >> b[i];

        cout << "Test Case #" << t << ": ";

        string token;
        if (!(fout >> token)) {
            cout << RED << "WA (Unexpected End of Output)" << RESET << endl;
            all_ok = false;
            continue;
        }

        string verdict = token;
        string ans_ver;
        fans >> ans_ver;
        if (ans_ver == "Yes") {
            for (int i = 0; i < n - m; ++i) {
                int v;
                fans >> v;
            }
        }
        if (verdict == "No") {
            if (ans_ver == "No") {
                cout << GREEN << "AC (Output No)" << RESET << endl;
                passed_cases++;
            } else {
                cout << RED << "WA (User Output No, Should be Yes)" << RESET << endl;
                all_ok = false;
            }
            // cout << YELLOW << "Skipped (User Output No)" << RESET << endl;
            // passed_cases++;
            continue;
        }
        if (ans_ver == "No") {
            cout << RED << "WA (User Output Yes, Should be No)" << RESET << endl;
            all_ok = false;
            continue;
        }

        if (verdict != "Yes") {
            cout << RED << "WA (Output must be Yes or No, found: " << token << ")" << RESET << endl;
            all_ok = false;
            continue;
        }

        deque<int> dq(a.begin(), a.end());
        bool error_found = false;
        string error_msg = "";

        for (int i = 0; i < n - m; i++) {
            int op;
            if (!(fout >> op)) {
                error_found = true;
                error_msg = "Not enough operations in output";
                break;
            }

            if (dq.size() < 2) {
                error_found = true;
                error_msg = "Sequence length < 2 but operation requested";
                break;
            }

            if (op == 1) {
                int x = dq.front(); dq.pop_front();
                int y = dq.front(); dq.pop_front();
                dq.push_back(x ^ y);
            } else if (op == 2) {
                int x = dq.back(); dq.pop_back();
                int y = dq.back(); dq.pop_back();
                dq.push_front(x ^ y);
            } else {
                error_found = true;
                error_msg = "Invalid operation type: " + to_string(op);
                break;
            }
        }

        if (error_found) {
            cout << RED << "WA (" << error_msg << ")" << RESET << endl;
            all_ok = false;
            continue;
        }

        if (dq.size() != b.size()) {
            cout << RED << "WA (Final length mismatch: expected " << b.size() << ", got " << dq.size() << ")" << RESET << endl;
            all_ok = false;
        } else {
            bool match = true;
            for (int i = 0; i < m; i++) {
                if (dq[i] != b[i]) {
                    match = false;
                    cout << RED << "WA (Element mismatch at index " << i << ": expected " << b[i] << ", got " << dq[i] << ")" << RESET << endl;
                    break;
                }
            }
            if (match) {
                cout << GREEN << "AC (Construction Valid)" << RESET << endl;
                passed_cases++;
            } else {
                all_ok = false;
            }
        }
    }

    cout << string(30, '-') << endl;
    if (all_ok) {
        cout << BOLD << GREEN << "All checked cases passed!" << RESET << endl;
        return 0;
    } else {
        cout << BOLD << RED << "Some cases failed." << RESET << endl;
        return 1;
    }
}
