#include <bits/stdc++.h>
using namespace std;
const int N = 2005, INF = 2e9;
int n, k, fd, a[N], f[N][N][2];
string s, t;
bool check() {
    bool f1 = 0;
    int cnt = 0;
    for (int i = 0; i < t.size(); i++) {
        string m = "";
        for (int j = i; j < t.size(); j++) {
            m += t[j];
            if (m < s) cnt++;
            if (m == s) f1 = 1;
        }
    }
    return cnt == k && f1;
}
void solve(int k, int l) {
    if (k == l) {
//            cout<<t<<endl;
        if (check()){
            cout << t << endl;
            fd = 1;
        }
        return;
    }
    string tmp = t;
    t += '0';
    solve(k + 1, l);
    if (fd) return;
    t = tmp, t += '1';
    solve(k + 1, l);
}
int p(int x) {
    int cnt = 0;
    for (int i = 1; i < min(n, x + 1); i++) cnt += (x - i + 1);
    return cnt;
}
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int C, T;
    cin >> C >> T;
    while (T--) {
        cin >> n >> k >> s;
        if (C <= 3) {
            fd = 0;
            for (int i = n; i <= 15; i++) {
                t = "";
                solve(0, i);
                if (fd) break;
            }
            if (!fd) cout << "Impossible" << endl;
        } else if (C >= 4 && C <= 6) {
            for (int i = 1; i < N; i++) a[i] = p(i);
//            for (int i = 1; i <= 10; i++) cout<<a[i]<<endl;
            for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) f[i][j][0] = f[i][j][1] = INF;
            f[0][0][0] = 0;
            for (int i = 1; i < N; i++) {
                for (int j = 0; j <= k; j++) {
                    f[i][j][0] = f[i - 1][j][0], f[i][j][1] = f[i - 1][j][1];
                    if (j >= a[i]) {
                        if (i < n) f[i][j][0] = min(f[i][j][0], f[i - 1][j - a[i]][0] + i + 1);
                        if (i >= n) f[i][j][1] = min(f[i][j][1], f[i - 1][j - a[i]][0] + i + 1), f[i][j][1] = min(f[i][j][1], f[i - 1][j - a[i]][1] + i + 1);
                    }
                }
            }
            if (f[N - 1][k][1] == INF) {
                cout << "Impossible" << endl;
                continue;
            }
            vector<int> c;
            int r = k, d = 1;
            for (int i = N - 1; i > 0; i--) {
                if (f[i][r][d] == f[i - 1][r][d]) continue;
                if (r >= a[i]) {
                    if (i < n && f[i][r][d] == f[i - 1][r - a[i]][d] + i + 1) c.push_back(i), r -= a[i];
                    if (i >= n && f[i][r][d] == f[i - 1][r - a[i]][0] + i + 1) c.push_back(i), r -= a[i], d = 0;
                    else if (i >= n && f[i][r][d] == f[i - 1][r - a[i]][d] + i + 1) c.push_back(i), r -= a[i];
                }
            }
            for (int o = 0; o < c.size(); o++) {
                int x = c[o];
                if (x > 0) {
                    for (int i = 1; i <= x; i++) cout << '0';
                    if (o + 1 < c.size()) cout << '1';
                }
            }
            cout << endl;
        } else cout << "Impossible" << endl;

    }
    return 0;
}
//0 5
//1 1
//1
//1 1
//0
//3 9
//101
//4 17
//1100
//4 20
//1100
