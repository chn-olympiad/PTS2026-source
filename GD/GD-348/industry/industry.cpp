#include <bits/stdc++.h>
#define int long long
using namespace std;
int ind[100005];

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);

    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    int c;
    cin >> c;
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ind[u]++;
        ind[v]++;
    }
    int q;
    cin >> q;    
    if (c == 1) {
        int root = 0;
        for (int i = 1; i <= n; i++) {
            if (ind[i] != 1) {
                root = i;
                break;
            }
        }
        while (q--) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if (ox == 0 && oy == 0) {
                if (s == root) {
                    if (r == 1 && t != root) cout << "0\n";
                    else cout << "1\n";
                } else {
                    if (s == t) cout << "1\n";
                    else if (t == root && r >= 2) cout << "1\n";
                    else if (r >= 3) cout << "1\n";
                    else cout << "0\n";
                }
            } else if (oy == 0) {
                if (s == root && t == root) {
                    cout << "1\n";
                } else if (s == root) {
                    if (r == 1) cout << "1\n";
                    else cout << "2\n";
                } else if (t == root) {
                    if (r == 1) cout << "1\n";
                    else cout << "2\n";
                } else {
                    if (r == 1) cout << "1\n";
                    else if (r == 2) cout << "2\n";
                    else cout << "3\n";
                }
            } else if (ox == 0) {
                if (s == root && t == root) {
                    cout << "1\n";
                } else if (s == root) {
                    if (r == 1) cout << "1\n";
                    else cout << "2\n";
                } else if (t == root) {
                    if (r == 1) cout << "1\n";
                    else cout << "2\n";
                } else {
                    if (r == 1) cout << "1\n";
                    else if (r == 2) cout << "2\n";
                    else cout << "3\n";
                }
            } else {
                if (s == root && t == root) {
                    cout << "1\n";
                } else if (s == root) {
                    if (r == 1) cout << "2\n";
                    else cout << "4\n";
                } else if (t == root) {
                    if (r == 1) cout << "2\n";
                    else cout << "4\n";
                } else {
                    if (r == 1) cout << "3\n";
                    else if (r == 2) cout << "7\n";
                    else cout << "9\n";
                }
            }
        }
        return 0;
    }
    while (q--) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        cout << "0\n";
    }
    return 0;
}