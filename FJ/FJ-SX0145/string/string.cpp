#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;
inline bool chk(string s, string t) {
    int n = s.size(), m = t.size();
    for (int i = 0; i < min(n, m); i++)
        if (s[i] != t[i]) return s[i] == '0';
    return n < m; 
}
inline void solve1() {
    string s; int n, k; cin >> n >> k >> s;
    for (int n = 1; n <= 15; n++) {
        for (int i = 0; i < (1 << n); i++) {
            if (i >= (1 << n)) continue; string t = ""; 
            for (int j = 0; j < n; j++)
                t.push_back((i >> j & 1) + '0');
            reverse(t.begin(), t.end()); int cnt = 0; bool fl = 0;
            for (int j = 0; j < n; j++)
                for (int k = 1; j + k - 1 < n; k++) {
                    fl |= t.substr(j, k) == s;
                    cnt += chk(t.substr(j, k), s);
                }   
            if (cnt == k && fl) return cout << t << '\n', void();
        }
    }
    cout << "Impossible\n";
}
inline void solve2() {
    string s; int n, k; cin >> n >> k >> s; 
    k -= n * (n + 1) / 2 - 1; 
    if (k < 0 || n == 1) return cout << "Impossible\n", void();
    int mn = INF, id = 0;
    for (int i = 0; i * (n - 1) <= k; i++) {
        int s = k - i * (n - 1), len = 0;
        if (n * (n + 1) / 2 <= s) continue; 
        while (s) {
            int j = 0; len++;
            while ((j + 1) * (j + 2) / 2 <= s) j++, len++;
            s -= j * (j + 1) / 2;
        }
        if (len < mn) mn = len, id = i;
    }
    for (int i = 1; i <= n;i++) cout << '0';
    for (int i = 1; i <= id; i++) cout << '0', k -= n - 1;
    while (k) {
        int j = 0; cout << '1';
        while ((j + 1) * (j + 2) / 2 <= k) j++, cout << '0';
        k -= j * (j + 1) / 2;
    } cout << '\n';
}
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout); 
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int c, T; cin >> c >> T;
    while (T--) {
        if (c <= 3) solve1();
        else if (c <= 6) solve2();
    }
    return 0; 
}