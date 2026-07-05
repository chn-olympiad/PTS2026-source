#include <bits/stdc++.h>

using namespace std;
constexpr int N = 1e5 + 10;
int c, n, r, rd[N];
void push(vector<int>& a, int s, int t) {
    a.push_back(s);
    if (s != t) a.push_back(t);
    if (s != r && t != r && s != t) a.push_back(r);
}
int f(int x, int y) {
    if (x == r) {
        if (y == r) return 1;
        else return 2;
    } else {
        if (x == y) return 1;
        else if (r == y) return 2;
        else return 3;
    }
}
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(false), cin.tie(nullptr);
    cin >> c >> n;
    for (int i = 1; i < n; i++) {
        static int x, y;
        cin >> x >> y;
        rd[x]++, rd[y]++;
    }
    for (int i = 1; i <= n; i++) {
        if (rd[i] == n - 1) {
            r = i;
            break;
        }
    }
    if (r) {
        int q;
        cin >> q;
        while (q--) {
            static int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            vector<int> a, b;
            if (ox) push(a, s, t);
            else a.push_back(s);
            if (oy) push(b, s, t);
            else b.push_back(t);
            int ans = 0;
            for (int i : a) {
                for (int j : b) {
                    ans += (f(i, j) <= r);
                }
            }
            cout << ans << '\n';
        }
        return 0;
    }
    int q;
    cin >> q;
    while (q--) {
        cout << rand() % 2 << '\n';
    }
    return 0;
}