#include <bits/stdc++.h>
using namespace std;

int c, T, n, k;
string s, t;

int m, ok;

bool check(string t) {
    int cnt = 0, f = 0;
    for(int i = 0; i < m; i++) {
        string now = "";
        for(int j = i; j < m; j++) {
            now += t[j];
            if(now == s) f = 1;
            if(now < s) cnt++;
        }
    }
    if(cnt == k && f == 1) return 1;
    return 0;
}

void dfs(int x, string t) {
    if(x == m + 1) {
        if(check(t)) {
            cout << t << '\n';
            ok = 1;
        }
        return;
    }
    string p = t, q = t;
    p += '0';
    q += '1';
    dfs(x + 1, p);
    if(ok) return;
    dfs(x + 1, q);
}

void Brute() {
    ok = 0;
    for(m = s.size(); m <= 15; m++) {
        dfs(1, "");
        if(ok) return;
    }
    cout << "Impossible\n";
}

int dp[52][2002], from[52][2002];

void AllZero() {
    int r = k - n * (n + 1) / 2 + 1;
    if(r < 0 || (n == 1 && k > 0)) {
        cout << "Impossible\n";
        return;
    }
    string t = s;
    vector <string> add(n + 1);
    vector <int> w(n + 1), v(n + 1);
    add[1] = "0";
    w[1] = n - 1, v[1] = 1;
    add[2] = "10";
    w[2] = 1, v[2] = 2;
    for(int i = 3; i <= n; i++) {
        add[i] = add[i - 1] + "0";
        v[i] = v[i - 1] + 1;
        w[i] = w[i - 1] + v[i - 1];
    }
    memset(dp, 0x3f, sizeof dp);
    dp[0][0] = 0;
    for(int i = 1; i <= n; i++) {
        for(int j = 0; j <= k; j++) {
            for(int t = 0; w[i] * t <= j; t++) {
                if(dp[i - 1][j - w[i] * t] + v[i] * t < dp[i][j]) {
                    dp[i][j] = dp[i - 1][j - w[i] * t] + v[i] * t;
                    from[i][j] = t;
                }
            }
        }
    }
    for(int i = n; i >= 1; i--) {
        for(int j = 1; j <= from[i][r]; j++) t += add[i];
        r -= w[i] * from[i][r];
    }
    cout << t << '\n';
}

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(0);
    cin >> c >> T;
    while(T--) {
        cin >> n >> k >> s;
        if(1 <= c && c <= 3) Brute();
        else if(4 <= c && c <= 6) AllZero();
    }
    return 0;
}
