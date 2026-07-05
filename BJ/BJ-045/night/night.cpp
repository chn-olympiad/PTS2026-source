#include <bits/stdc++.h>
using namespace std;
int C, T, n, m, a[1005], b[1005], c[1005];
signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> C >> T;
	while (T--) {
		cin >> n >> m;
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
		}
		for (int i = 1; i <= m; i++) {
			cin >> b[i];
		}
		if (m == 1) {
			for (int i = 1; i <= n; i++) {
				b[1] ^= a[i];
			}
			if (b[1]) {
				cout << "No\n";
			} else {
				cout << "Yes\n";
				for (int i = 2; i <= n; i++) {
					cout << 1 << " \n"[i == n];
				}
			}
		} else if (n <= 16) {
			bool flag = 0;
			for (int i = 0; i < (1 << (n - m)); i++) {
				int l = n, r = 2 * n - 1;
				memcpy(c + l, a + 1, sizeof(int) * n);
				for (int j = 0; j < n - m; j++) {
					if ((i >> j) & 1) {
						c[--l] = c[r--];
						c[l] ^= c[r--];
					} else {
						c[++r] = c[l++];
						c[r] ^= c[l++];
					}
				}
				bool flag2 = 1;
				for (int j = 0; j < m; j++) {
					if (c[l + j] != b[j + 1]) {
						flag2 = 0;
						break;
					}
				}
				if (flag2) {
					flag = 1;
					cout << "Yes\n";
					for (int j = 0; j < n - m; j++) {
						cout << (((i >> j) & 1) + 1) << ' ';
					}
					cout << '\n';
					break;
				}
			}
			if (!flag) {
				cout << "No\n";
			}
		} else {
			cout << "No\n";
		}
	}
	return 0;
}

/*

啥题？完全找不到突破口？

游记：
0:10 想出 T1 一大托的做法。
1:忘了 写完
1:30 调过全部大样例，瓶颈带一个逆元的 log，希望别卡别卡别卡
2:10 想出复杂度玄学的 T2 暴力 DP
2:30 假了
2:40 玄学优化感觉假不了了
3:30 过样例
随机神游
4:00 开始打 T2 暴力
4:30 打完
4:40 写了一个评测机，前两题都过了大样例。

发光机械键盘+发光、变色鼠标好评，有一种电竞的感觉

T3 checker:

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
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << endl;
        return 1;
    }

    ifstream fin(argv[1]);
    ifstream fout(argv[2]);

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

        if (verdict == "No") {
            cout << YELLOW << "Skipped (User Output No)" << RESET << endl;
            passed_cases++;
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

tester:

#include <bits/stdc++.h>
using namespace std;
#define system(x) system((x).c_str())
int main() {
	string problem = "string";
	int tests = 7;
	system("g++ " + problem + ".cpp -o " + problem + " -std=gnu++14 -O2 -static -Wall -Wextra");
	for (int i = 1; i <= tests; i++) {
		system("mv " + problem + to_string(i) + ".in " + problem + ".in");
		system("time ./" + problem);
		cout << endl;
		system("mv " + problem + ".in " + problem + to_string(i) + ".in");
		if (system("diff " + problem + ".out " + problem + to_string(i) + ".ans")) return i;
	}
	return 0;
}

*/
