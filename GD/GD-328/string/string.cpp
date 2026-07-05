#include <bits/stdc++.h>

#define fst first
#define snd second

const long long IMX = 1ll << 30;
const long long LMX = 1ll << 60;

const long long MOD1 = 998244353;
const long long MOD2 = 1000000007;
const long long MOD3 = 1000000009;

using namespace std;
using ll = long long;
using ld = long double;
const int L = 20, M = 4005;
int Testid, T, n, k;
ll res[L], tmp[M];
string s, ans;
bool flag;
void dfs(int cur, int len) {
    if (flag) return ;
    if (cur > len) {
        int cnt = 0;
        bool tag = 0;
        for (int i = 1; i <= len; i++) {
            for (int j = i; j <= len; j++) {
                string tmp;
                for (int k = i; k <= j; k++) {
                    if (res[k]) tmp += '1';
                    else tmp += '0';
                }
                if (tmp < s) cnt++;
                if (tmp == s) tag = 1;
            }
        }
        if (cnt == k and tag) {
            flag = 1;
            for (int i = 1; i <= len; i++) {
                if (res[i]) ans += '1';
                else ans += '0';
            }
        }
        return ;
    }
    res[cur] = 0;
    dfs(cur + 1, len);
    res[cur] = 1;
    dfs(cur + 1, len);
}
ll solve1(ll x, int cur, int len) {
    ll r = IMX;
    if (cur > len) {
        if (x != 0) return IMX;
        ll sum = 0;
        bool tag = 0;
        for (int i = 1; i <= len; i++) sum += res[i], tag |= (res[i] >= n);
        if (!tag) return IMX;
        return sum;
    }
    int p = upper_bound(tmp + 1, tmp + 1 + 4000, x) - tmp - 1;
    for (int j = p; j >= max(1, p - 6); j--) {
        res[cur] = j;
        r = min(r, solve1(x - tmp[j], cur + 1, len));
        res[cur] = 0;
    }
    return r;
}
void solve2(ll x, int cur, int len, int t) {
    if (flag) return ; 
    if (cur > len) {
        if (x != 0) return ;
        ll sum = 0;
        bool tag = 0;
        for (int i = 1; i <= len; i++) sum += res[i], tag |= (res[i] >= n);
        if (!tag) return ;
        if (sum + len - 1 == t) {
            flag = 1;
            for (int i = 1; i <= len; i++) {
                if (i < len) {
                    for (int j = 1; j <= res[i]; j++) cout << '0';
                    cout << '1';
                }
                else { for (int j = 1; j <= res[i]; j++) cout << '0'; }
            }
            cout << '\n';
            return ;
        }
        return ;
    }
    int p = upper_bound(tmp + 1, tmp + 1 + 4000, x) - tmp - 1;
    for (int j = p; j >= max(1, p - 6); j--) {
        res[cur] = j;
        solve2(x - tmp[j], cur + 1, len, t);
        res[cur] = 0;
    }
}
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(nullptr);
    cin >> Testid >> T;
    while (T--) {
        cin >> n >> k >> s;
        if (n == 1 and s == "0") {
            if (k == 0) cout << "0\n";
            else cout << "Impossible\n";
            continue;
        }
        if (Testid >= 4 and Testid <= 6) {
            flag = 0;
            ll minn = IMX;
            for (int i = 1; i <= 4000; i++) {
                ll t = min(n - 1, i);
                tmp[i] = t * (i + 1) - t * (t + 1) / 2;
            }
            for (int i = 1; i <= 8; i++) minn = min(solve1(k, 1, i) + i - 1, minn);
            for (int i = 1; i <= 8; i++) solve2(k, 1, i, minn);
            if (!flag) cout << "Impossible\n";
        }
        else { 
            ans = "", flag = 0; for (int len = 1; len <= 15; len++) dfs(1, len); 
            if (!flag) cout << "Impossible\n";
            else cout << ans << '\n';
        }
    }
    return 0;
}