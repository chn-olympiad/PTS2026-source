#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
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
const ll N = 259;
ll typ, n, m, a[N], b[N];
namespace S1 {
    bool flag;
    Ve<ll> op;
    void dfs(Ve<ll> &now) {
        if(flag) return ;
        if(now.size() == m) {
            bool fl = 1;
            rep(i, 0, m - 1) {
                if(now[i] != b[i + 1]) {
                    fl = 0;
                    break;
                } 
            }
            if(fl) {
                puts("Yes");
                for(ll o : op) write(o), putchar(' ');
                putchar('\n');
                flag = 1;
                return ;
            }
            return ;
        }
        Ve<ll> nw = now;
        ll add = nw[0] ^ nw[1];
        nw.erase(nw.begin()), nw.erase(nw.begin());
        nw.pb(add), op.pb(1);
        dfs(nw), op.pop_back();
        if(flag) return ;
        nw = now;
        add = nw.back(); nw.pop_back(), add ^= nw.back(), nw.pop_back();
        nw.insert(nw.begin(), add), op.pb(2);
        dfs(nw), op.pop_back();
        if(flag) return ;
    }
    void solve() {
        flag = 0; op.clear();
        Ve<ll> now;
        rep(i, 1, n) now.pb(a[i]);
        dfs(now);
        if(!flag) puts("No");
    }
}
namespace S2 {
    void solve() {
        puts("Yes");
        rep(i, 1, n - m) write(1), putchar(' ');
        putchar('\n');
    }
}
namespace S3 {
    ll pre[N], seq[N * 3], hd, tl;
    void solve() {
        // cerr << "solving" << endl;
        pre[0] = 0;
        rep(i, 1, n) pre[i] = pre[i - 1] ^ a[i];
        rep(l, 1, n) {
            rep(r, l, n) {
                ll xr = pre[r] ^ pre[l - 1];
                if(xr != b[1] && xr != b[2]) continue;
                // cout << xr << " " << b[1] << " " << b[2] << " " << l << " " << r << endl;
                if(xr == b[1]) {
                    Ve<ll> op;
                    hd = n + 1, tl = n * 2;
                    rep(i, 1, l - 1) seq[i + n] = 2;
                    rep(i, l, r) seq[i + n] = 1;
                    rep(i, r + 1, n) seq[i + n] = 2;
                    while(tl - hd + 1 > 2) {
                        if(seq[hd] == seq[hd + 1]) {
                            ll o = seq[hd];
                            hd += 2, seq[++tl] = o;
                            op.pb(1);
                        }
                        else if(seq[tl] == seq[tl - 1]) {
                            ll o = seq[tl];
                            tl -= 2, seq[--hd] = o;
                            op.pb(2);
                        }
                        else break;
                    }
                    if(tl - hd + 1 == 2 && seq[hd] == 1 && seq[tl] == 2) {
                        puts("Yes");
                        for(ll x : op) write(x), putchar(' ');
                        putchar('\n');
                        return ;
                    }
                }
                if(xr == b[2]) {
                    Ve<ll> op;
                    hd = n + 1, tl = n * 2;
                    rep(i, 1, l - 1) seq[i + n] = 1;
                    rep(i, l, r) seq[i + n] = 2;
                    rep(i, r + 1, n) seq[i + n] = 1;
                    while(tl - hd + 1 > 2) {
                        if(seq[hd] == seq[hd + 1]) {
                            ll o = seq[hd];
                            hd += 2, seq[++tl] = o;
                            op.pb(1);
                        }
                        else if(seq[tl] == seq[tl - 1]) {
                            ll o = seq[tl];
                            tl -= 2, seq[--hd] = o;
                            op.pb(2);
                        }
                        else break;
                    }
                    if(tl - hd + 1 == 2 &&seq[hd] == 1 && seq[tl] == 2) {
                        puts("Yes");
                        for(ll x : op) write(x), putchar(' ');
                        putchar('\n');
                        return ;
                    }
                }
            }
        }
        puts("No");
    }
}
namespace S4 {
    bool dp[N][N];
    ll trans[N][N];
    ll pre[N], tr[N][N];
    bool ok[N][N];
    void solve() {
        pre[0] = 0;
        rep(i, 1, n) pre[i] = pre[i - 1] ^ a[i];
        rep(i, 0, n + 1) {
            rep(j, 0, n + 1) dp[i][j] = 0, trans[i][j] = 0, ok[i][j] = 0, tr[i][j] = 0;
        }
        dp[3][3] = 1;
        ok[0][1] = 1;
        rep(s, 0, n) {
            rep(i, 0, s) {
                ll j = s - i;
                if(i >= 2) {
                    if(ok[i - 2][j + 1]) tr[i][j] = 0, ok[i][j] = 1;
                }
                if(j >= 2) {
                    if(ok[i + 1][j - 2]) tr[i][j] = 1, ok[i][j] = 1;
                }
            }
        }
        rep(i, 3, m - 1) {
            rep(j, 3, n - 1) {
                if(!dp[i][j]) continue;
                rep(k, j + 1, n) {
                    if(!ok[0][k - j]) continue;
                    if((pre[k] ^ pre[j]) == b[i + 1]) {
                        dp[i + 1][k] = 1;
                        trans[i + 1][k] = j;
                    }
                }
            }
        }
        if(dp[m][n]) {
            puts("Yes");
            ll i = m, j = n;
            Ve<ll> op; ll cnt = 0;
            while(i > 3) {
                ll lst = trans[i][j], len = j - lst;
                // [lst + 1, j]
                ll u = 0, v = len;
                while(u + v > 2) {
                    // cout << u << " " << v << " " << ok[u][v] << endl;
                    if(!tr[u][v]) op.pb(1), u -= 2, v++;
                    else op.pb(2), u++, v -= 2;
                }
                // cout << u << " " << v << endl;
                if(len > 1) ++cnt;
                i--, j = lst;
            }
            while(cnt) op.pb(1), --cnt;
            // assert(op.size() == n - m);
            for(ll x : op) write(x), putchar(' ');
            putchar('\n');
        }
        else puts("No");
    }
}
void solve() {
    n = read(), m = read();
    rep(i, 1, n) a[i] = read();
    rep(i, 1, m) b[i] = read();
    ll xa = 0, xb = 0;
    rep(i, 1, n) xa ^= a[i];
    rep(i, 1, m) xb ^= b[i];
    if(xa != xb) {
        puts("No");
        return ;
    }
    if(m == 1) return S2 :: solve(), void();
    if(typ <= 2) return S1 :: solve(), void();
    if(typ <= 6) return S3 :: solve(), void();
    if(typ <= 11) return S4 :: solve(), void();
}
bool Med;
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cerr << fabs(&Med - &Mbe) / 1048576.0 << "MB\n";
    typ = read(); ll T = read();
    while(T--) solve();
    cerr << "\n" << clock() * 1.0 / CLOCKS_PER_SEC * 1000 << "ms\n";
    return 0;
}
/*
g++ -std=c++14 -O2 -Wall -Wextra night.cpp -o night && ./night
*/