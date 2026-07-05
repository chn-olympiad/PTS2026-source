#include <algorithm>
#include <iostream>
#include <cstring>
#include <climits>
#include <stdio.h>
#include <vector>
#include <cmath>
#define ll long long
#define endl '\n'
#define pb push_back
#define P pair <ll, ll>
#define se second
#define fi first

using namespace std;
const int N = 509;
const ll mod = 998244353;
ll c, T, n, siz[N], hson[N], fa[N], ans, l[N];
vector <int> vec[N], ch;

inline ll ksm(ll x, ll y) {
    ll res = 1;
    while (y) {
        if (y & 1) res = res * x % mod;
        x = x * x % mod; y >>= 1;
    }
    return res;
}
inline ll inv(ll x) {
    return ksm(x, mod - 2);
}

inline void dfs(int x) {
    siz[x] = 1;
    if (vec[x].size() != 1 || x == 1)
        ch.pb(x);
    for (auto i: vec[x]) {
        if (i == fa[x])
            continue;
        fa[i] = x;
        dfs(i); 
        
        siz[x] += siz[i];
    }
    return void();
}

inline P getcost(int x) {
    if (vec[x].size() == 1 && x != 1) {
        l[x] = 1;
        return {0, 1};
    }
    ll now = 1, cost = 0, sum = 0;
    for (auto i: vec[x]) {
        if (i == fa[x])
            continue;
        P tmp = getcost(i);
        now = now * tmp.se % mod;
        cost = (cost + tmp.fi) % mod;
        sum = (sum + l[i]) % mod;
    }
    l[x] = l[hson[x]] + 1;
    now = now * l[hson[x]] % mod * inv(sum) % mod;
    cost += siz[x] - 1 - siz[hson[x]];

    return {cost, now};
}
inline void Choose(int x) {
    if (x == ch.size()) {
        // for (int i = 0; i < ch.size(); i ++)
        //     cout << hson[ch[i]] << ' ';
        // cout << endl;
        P tmp = getcost(1);
        ans = (ans + tmp.fi * tmp.se % mod) % mod;
        return void();
    }
    for (auto i: vec[ch[x]]) {
        if (i == fa[ch[x]])
            continue;
        hson[ch[x]] = i;
        Choose(x + 1);
    }
}
inline void solve() {
    cin >> n; ans = 0;
    for (int i = 1; i < n; i ++) {
        int x, y;
        cin >> x >> y;
        vec[x].pb(y);
        vec[y].pb(x);
    }
    dfs(1);
    // for (auto i: ch) cout << i << ' ';
    // cout << endl;
    Choose(0);
    cout << ans << endl;
    ch.clear();
    for (int i = 1; i <= n; i ++) {
        vec[i].clear();
        fa[i] = 0;
        l[i] = 0;
    }
}

int main() {

    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    cin >> c >> T;
    while (T --) {
        solve();
    }

    return 0;
}