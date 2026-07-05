#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
#define pii pair<ll, ll>
#define ALL(v) (v).begin(), (v).end()
#define rep(i, a, b) for(ll i = (a); i <= (b); ++i)
#define per(i, a, b) for(ll i = (a); i >= (b); --i)
template <class T>
using Ve = vector<T>;
bool Mbe;
ll read() {
    ll x = 0, f = 1; char ch = getchar();
    while(!isdigit(ch)) {
        if(ch == '-') f = -f;
        ch = getchar();
    }
    while(isdigit(ch)) {
        x = x * 10 + ch - '0';
        ch = getchar();
    }
    return x * f;
}
void write(ll x) {
    if(x < 0) putchar('-'), x = -x;
    if(x > 9) write(x / 10);
    putchar(x % 10 + '0');
}
const ll N = 309, M = 3e3 + 9, INF = 1e9;
ll typ, n, K;
char s[N], t[N];
namespace SA {
    ll dp[M][2], f[M], rev[M];
    pii trans[M][2];
    void solve() {
        if(n == 1) {
            puts("Impossible");
            return ;
        }
        rep(i, 1, max(n, K)) {
            f[i] = 0;
            rep(len, 1, min(i, n - 1)) f[i] += (i - len + 1);
        }
        // cout << f[1] << " " << f[4] << " " << f[334] << " " << f[1] + f[4] + f[334] << " " << K << endl;
        rep(i, 0, K + 1) rev[i] = 0;
        per(i, max(n, K), 1) {
            if(f[i] <= K) rev[f[i]] = i;
        }
        rep(i, 0, K + 1) dp[i][0] = dp[i][1] = INF;
        dp[0][0] = 0;
        rep(i, 0, K) {
            rep(o, 0, 1) {
                if(dp[i][o] == INF) continue;
                rep(j, 1, max(n, K)) {
                    if(i + f[j] > K) break;
                    if(dp[i + f[j]][(j >= n) || o] > dp[i][o] + j + 1) {
                        dp[i + f[j]][(j >= n) || o] = dp[i][o] + j + 1;
                        trans[i + f[j]][(j >= n) || o] = {j, o};
                    }
                }
            }
        }
        if(dp[K][1] == INF) {
            puts("Impossible");
            return ;
        }
        ll now = K, o = 1;
        Ve<ll> ans;
        while(now) {
            auto [j, no] = trans[now][o];
            rep(i, 1, j) ans.pb(0);
            ans.pb(1);
            o = no, now -= f[j];
        }
        ans.pop_back();
        reverse(ALL(ans));
        for(ll x : ans) write(x);
        putchar('\n');
    }
}
const ll L = 280;
bitset<M> dp[L + 9][L + 9][2];
ll lcp[N][N][2];
// first i of S, starting from j, last is empty / different
array<ll, 5> trans[L + 9][L + 9];
void solve() {
    n = read(), K = read();
    scanf("%s", s + 1);
    if(!count(s + 1, s + n + 1, '1')) return SA :: solve(), void();
    rep(i, 0, L) {
        rep(j, 0, min(n, i)) {
            rep(o, 0, 1) dp[i][j][o].reset();
        }
    }
    rep(i, 0, n + 1) {
        rep(j, 0, n + 1) {
            rep(o, 0, 1) lcp[i][j][o] = 0;
        }
    }
    rep(i, 0, n) {
        rep(j, 1, i) {
            ll len = 0;
            while(len < i - j + 1 && s[len + 1] == s[j + len]) ++len;
            lcp[i][j][0] = len;
        }
    }
    rep(i, 0, n - 1) {
        rep(j, 1, i) t[j] = s[j];
        t[i + 1] = s[i + 1] ^ 1;
        rep(j, 1, i + 1) {
            ll len = 0;
            while(len < i - j + 2 && s[len + 1] == t[j + len]) ++len;
            lcp[i][j][1] = len;
        }
    }
    rep(i, 1, L) {
        rep(k, 0, min(n, i)) {
            ll con = 0;
            if(k == i) {
                rep(u, 1, i) {
                    ll len = lcp[i][u][0], lim = i - u + 1;
                    if(len == n) con += n - 1;
                    else {
                        if(len == lim) con += len;
                        else {
                            if(s[len + 1] == '1') con += lim;
                            else con += len;
                        }
                    }
                }
                if(k == n) trans[i][k] = {0, 0, 1, con, 0};
                else trans[i][k] = {0, 0, 0, con, 0};
            }
            else if(k == n) {
                con = n - 1;
                bool flag = 0;
                rep(u, 2, k) {
                    ll len = lcp[k][u][0], lim = i - u + 1;
                    if(lcp[k][u][0] >= k - u + 1) {
                        assert(lcp[k][u][0] == k - u + 1);
                        trans[i][k] = {i - u + 1, k - u + 1, 1, con, 0};
                        flag = 1;
                        break;
                    }
                    if(len == n) con += n - 1;
                    else {
                        if(s[len + 1] == '1') con += lim;
                        else con += len;
                    }
                }
                if(!flag) trans[i][k] = {i - k, 0, 1, con, 0};
            }
            else {
                bool flag = 0;
                rep(u, 1, k + 1) {
                    ll len = lcp[k][u][1], lim = i - u + 1;
                    if(lcp[k][u][1] >= k + 1 - u + 1) {
                        assert(lcp[k][u][1] == k + 1 - u + 1);
                        trans[i][k] = {i - u + 1, k + 1 - u + 1, 0, con, 0};
                        flag = 1;
                        break;
                    }
                    if(len == n) con += n - 1;
                    else {
                        if(s[len + 1] == '1') con += lim;
                        else con += len;
                    }
                }
                if(!flag) trans[i][k] = {i - k - 1, 0, 0, con, 1};
            }
            // cout << "trans: " << i << " " << k << endl;
            // rep(j, 0, 3) cout << trans[i][k][j] << " ";
            // cout << endl;
        }
    }
    dp[0][0][0].set(0);
    rep(i, 1, L) {
        rep(j, 0, min(n, i)) {
            rep(k, j, min(n, i)) {
                auto [ni, nj, o, con, tp] = trans[i][k];
                if(o == 0) {
                    dp[i][j][0] |= (dp[ni][nj][0] << con);
                    dp[i][j][1] |= (dp[ni][nj][1] << con);
                }
                else {
                    dp[i][j][1] |= ((dp[ni][nj][0] | dp[ni][nj][1]) << con);
                }
            }
        }
    }
    ll res = 0;
    while(res <= L && !dp[res][0][1][K]) ++res;
    if(res == L + 1) {
        puts("Impossible");
        return ;
    }
    ll i = res, j = 0, ok = 1, S = K;
    Ve<ll> ans;
    while(i) {
        bool done = 0;
        rep(k, j, min(n, i)) {
            if(done) break;
            auto [ni, nj, o, con, tp] = trans[i][k];
            if(S < con) continue;
            ll len = i - ni;
            if(o == 0) {
                if(dp[ni][nj][ok][S - con]) {
                    done = 1;
                    rep(t, 1, len - 1) ans.pb(s[t] - '0');
                    ans.pb((s[len] - '0') ^ tp);
                    i = ni, j = nj, S -= con;
                    break;
                }
            }
            else {
                if(dp[ni][nj][0][S - con]) {
                    done = 1;
                    rep(t, 1, len - 1) ans.pb(s[t] - '0');
                    ans.pb((s[len] - '0') ^ tp);
                    i = ni, j = nj, ok = 0, S -= con;
                    break;
                }
                if(dp[ni][nj][1][S - con]) {
                    done = 1;
                    rep(t, 1, len - 1) ans.pb(s[t] - '0');
                    ans.pb((s[len] - '0') ^ tp);
                    i = ni, j = nj, ok = 1, S -= con;
                    break;
                }
            }
        }
        assert(done);
    }
    for(ll x : ans) write(x);
    putchar('\n');
}
bool Med;
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cerr << fabs(&Med - &Mbe) / 1048576.0 << "MB\n";
    typ = read(); ll T = read();
    while(T--) solve();
    cerr << "\n" << clock() * 1.0 / CLOCKS_PER_SEC * 1000 << "ms\n";
    return 0;
}

/*
g++ -std=c++14 -O2 -Wall -Wextra string.cpp -o string && ./string
*/