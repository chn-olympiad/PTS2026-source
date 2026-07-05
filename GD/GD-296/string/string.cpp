#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i, s, t) for (int i = s; i <= t; i++)
#define pre(i, s, t) for (int i = s; i >= t; i--)
const int N = 202;
int n, k, res;
string s;
bool check(string str) {
    vector<string> ss;
    rep(i, 0, str.size() - 1) rep(j, i, str.size() - 1)
        ss.push_back(str.substr(i, j - i + 1));
    sort(begin(ss), end(ss));
    return lower_bound(begin(ss), end(ss), s) - begin(ss) == k;
}
void sol() {
    cin >> n >> k >> s;
    queue<string> q;
    q.push(s);
    int cnt = 0;
    while (q.size()) {
        string u = q.front();
        q.pop(), cnt++;
        if (check(u)) return cout << u << '\n', void();
        if (cnt == 1e5) return cout << "Impossible\n", void();
        q.push(u + '0'), q.push('0' + u), q.push(u + '1'), q.push('1' + u);
    }
}
signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int c, T; cin >> c >> T;
    while (T--) sol();
    return 0;
}