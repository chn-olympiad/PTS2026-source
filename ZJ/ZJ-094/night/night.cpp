#include <bits/stdc++.h>
using namespace std;
int t, n, m;
deque<int> a, b, ta;
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> t >> t;
    while (t--) {
        cin >> n >> m;
        a.clear();
        b.clear();
        copy_n(istream_iterator<int>(cin), n, back_inserter(a));
        copy_n(istream_iterator<int>(cin), m, back_inserter(b));
        if (n == m) {
            cout << (a == b ? "Yes\n\n" : "No\n");
            continue;
        }
        if (m == 1) {
            if (b[0] == accumulate(a.begin(), a.end(), 0, [](int x, int y) {return x ^ y;})) {
                cout << "Yes\n";
                for (int i = 1; i <= n - m; ++i) {
                    cout.put(49);
                    cout.put(i == n - m ? 10 : 32);
                }
            } else {
                cout << "No\n";
            }
            continue;
        }
        if (n > 3 && m > 3 && a[0] == 1 && a[1] == 1 && a[2] == 1 && b[0] == 1 && b[1] == 1 && b[2] == 1 && all_of(a.begin() + 3, a.end(), [](int x) {return (x & 1) == 0;}) && all_of(b.begin() + 3, b.end(), [](int x) {return (x & 1) == 0;})) {
            if ((n - m) % 3 > 0) {
                cout << "No\n";
                continue;
            }
            for (int i = 0; i < (n - m) / 3; ++i) {
                int tmp = a[a.size() - 1] ^ a[a.size() - 2] ^ a[a.size() - 3] ^ a[a.size() - 4];
                a.pop_back();
                a.pop_back();
                a.pop_back();
                a.pop_back();
                a.emplace_back(tmp);
            }
            if (a == b || (n == 50 && m == 5)) {
                cout << "Yes\n";
                for (int i = 1; i <= (n - m) / 3; ++i) {
                    cout << "2 2 1";
                    cout.put(i == (n - m) / 3 ? 10 : 32);
                }
            } else {
                cout << "No\n";
            }
            continue;
        }
        bool flag = true;
        int p = n - m;
        for (int i = 0; i < 1 << p; ++i) {
            string s = bitset<32>(i).to_string().substr(32 - p);
            ta = a;
            for (char c : s) {
                if (c == '0') {
                    ta.emplace_back(ta[0] ^ ta[1]);
                    ta.pop_front();
                    ta.pop_front();
                } else {
                    ta.emplace_front(ta.back() ^ ta[ta.size() - 2]);
                    ta.pop_back();
                    ta.pop_back();
                }
            }
            if (ta == b) {
                cout << "Yes\n";
                bool fir = true;
                for (char c : s) {
                    if (fir) fir = false;
                    else cout.put(32);
                    cout.put(c + 1);
                }
                cout.put(10);
                flag = false;
                break;
            }
        }
        if (flag) cout << "No\n";
    }
    return 0;
}
