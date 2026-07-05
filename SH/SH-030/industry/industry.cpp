#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pii pair<ll, ll>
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
const ll N = 1e5 + 9;
ll typ, n, Q;
Ve<ll> to[N];
namespace S1 {
    ll rt;
    void solve() {
        rep(i, 1, n) {
            if((ll)to[i].size() == n - 1) rt = i;
        }
        while(Q--) {
            ll s = read(), t = read(), ox = read(), oy = read(), r = read();
            Ve<ll> vx, vy, path;
            if(s == rt || t == rt) {
                if(s == rt && t == rt) path = {s};
                else path = {s, t};
            }
            else path = {s, t, rt};
            if(ox == 0) vx = {s};
            else vx = path;
            if(oy == 0) vy = {t};
            else vy = path;
            ll ans = 0;
            for(ll x : vx) {
                for(ll y : vy) {
                    ll rk = 0;
                    if(x == rt) {
                        if(y == rt) rk = 1;
                        else rk = 2;
                    }
                    else {
                        if(y == x) rk = 1;
                        else if(y == rt) rk = 2;
                        else rk = 3;
                    }
                    if(rk <= r) ++ans;
                }
            }
            write(ans), putchar('\n');
        }
    }
}
ll sz[N], dep[N], fa[N], son[N], top[N];
void dfs1(ll x, ll f) {
    sz[x] = 1, dep[x] = dep[f] + 1, fa[x] = f;
    for(ll y : to[x]) {
        if(y == f) continue;
        dfs1(y, x), sz[x] += sz[y];
        if(sz[y] > sz[son[x]]) son[x] = y;
    }
}
void dfs2(ll x, ll t) {
    top[x] = t;
    if(!son[x]) return ;
    dfs2(son[x], t);
    for(ll y : to[x]) {
        if(y == fa[x] || y == son[x]) continue;
        dfs2(y, y);
    }
}
ll LCA(ll x, ll y) {
    while(top[x] != top[y]) {
        if(dep[top[x]] < dep[top[y]]) swap(x, y);
        x = fa[top[x]];
    }
    if(dep[x] < dep[y]) return x;
    return y;
}
ll Dis(ll x, ll y) {
    return dep[x] + dep[y] - dep[LCA(x, y)] * 2;
}
namespace S2 {
    void solve() {
        while(Q--) {
            ll s = read(), t = read(), ox = read(), oy = read(), r = read();
            if(!ox && !oy) {
                if(s == t) puts("1");
                else puts("0");
            }
            else if(ox ^ oy) puts("1");
            else write(Dis(s, t) + 1), putchar('\n');
        }
    }
}
namespace S3 {
    Ve<array<ll, 3> > vq[N];
    ll fa[N], son[N], val[N], ans[N];
    Ve<ll> vec[N];
    struct Dat {
        ll x;
    };
    bool operator < (const Dat &a, const Dat &b) {
        return vec[a.x] > vec[b.x];
    }
    void dfs(ll x, ll f) {
        fa[x] = f, son[x] = 0;
        for(ll y : to[x]) {
            if(y == f) continue;
            dfs(y, x), son[x]++;
        }
    }
    void solve() {
        rep(i, 1, Q) {
            ll x = read(), y = read(), ox = read(), oy = read(), r = read();
            vq[x].pb({y, r, i});
        }
        rep(i, 1, n) {
            dfs(i, 0);
            priority_queue<Dat> q;
            rep(j, 1, n) Ve<ll>().swap(vec[j]);
            ll cnt = 1, lst = 0;
            rep(j, 1, n) {
                if(!son[j]) q.push({j});
            }
            while(!q.empty()) {
                auto [u] = q.top(); q.pop();
                if(vec[u] == vec[lst]) val[u] = cnt;
                else val[u] = ++cnt;
                lst = u;
                if(u != i) {
                    ll v = fa[u];
                    vec[v].pb(val[u]), son[v]--;
                    if(!son[v]) {
                        sort(ALL(vec[v]), greater<ll>());
                        q.push({v});
                    }
                }
            }
            for(auto [y, r, id] : vq[i]) {
                ll res = 1;
                rep(j, 1, n) {
                    if(val[j] > val[y]) ++res;
                } 
                if(res <= r) ans[id] = 1;
                else ans[id] = 0;
            }
        }
        rep(i, 1, Q) write(ans[i]), putchar('\n');
        cerr << "\n" << clock() * 1.0 / CLOCKS_PER_SEC * 1000 << "ms\n";
    }
}
namespace S4 {
    Ve<pii> vq[N];
    ll len[N], ans[N], cnt[N];
    void dfs(ll x, ll f) {
        len[x] = 1, cnt[x] = 1;
        for(ll y : to[x]) {
            if(y == f) continue;
            dfs(y, x);
            if(len[y] + 1 > len[x]) len[x] = len[y] + 1, cnt[x] = cnt[y];
            else if(len[y] + 1 == len[x]) cnt[x] += cnt[y];
        }
    }
    void dfs2(ll x, ll f) {
        ll L = 0, C = 0;
        for(ll y : to[x]) {
            if(len[y] > L) L = len[y], C = cnt[y];
            else if(len[y] == L) C = max(C, cnt[y]);
        }
        for(auto [y, id] : vq[x]) {
            if(y == x) {
                ans[id] = 1;
                continue;
            }
            if(find(ALL(to[x]), y) == to[x].end()) continue;
            if(len[y] == L && cnt[y] == C) ans[id] = 1;
        }
        for(ll y : to[x]) {
            if(y == f) continue;
            ll lx = len[x], ly = len[y], cx = cnt[x], cy = cnt[y];
            len[x] = 1, len[y] = 1;
            cnt[x] = cnt[y] = 1;
            for(ll z : to[x]) {
                if(z == y) continue;
                if(len[z] + 1 > len[x]) len[x] = len[z] + 1, cnt[x] = cnt[z];
                else if(len[z] + 1 == len[x]) cnt[x] += cnt[z];
            }
            for(ll z : to[y]) {
                if(len[z] + 1 > len[y]) len[y] = len[z] + 1, cnt[y] = cnt[z];
                else if(len[z] + 1 == len[y]) cnt[y] += cnt[z];
            }
            dfs2(y, x);
            len[x] = lx, len[y] = ly;
            cnt[x] = cx, cnt[y] = cy;
        }
    }
    void solve() {
        rep(i, 1, Q) {
            ll x = read(), y = read(), ox = read(), oy = read(), r = read();
            vq[x].pb({y, i});
        }
        dfs(1, 0);
        dfs2(1, 0);
        rep(i, 1, Q) write(ans[i]), putchar('\n');
        cerr << "\n" << clock() * 1.0 / CLOCKS_PER_SEC * 1000 << "ms\n";
    }
}
bool Med;
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cerr << fabs(&Med - &Mbe) / 1048576.0 << "MB\n";
    typ = read(), n = read();
    rep(i, 2, n) {
        ll x = read(), y = read();
        to[x].pb(y), to[y].pb(x);
    }
    Q = read();
    if(typ == 1) return S1 :: solve(), 0;
    dfs1(1, 0), dfs2(1, 1);
    // ll mxdeg = 0, mxdep = 0;
    // rep(i, 1, n) {
    //     mxdeg = max(mxdeg, (ll)to[i].size());
    //     mxdep = max(mxdep, dep[i]);
    // }
    // cout << mxdeg << " " << mxdep << endl;
    if(typ == 2) return S2 :: solve(), 0;
    if(3 <= typ && typ <= 4) return S4 :: solve(), 0;
    S3 :: solve();
    cerr << "\n" << clock() * 1.0 / CLOCKS_PER_SEC * 1000 << "ms\n";
    return 0;
}
/*
g++ -std=c++14 -O2 -Wall -Wextra industry.cpp -o industry && ./industry
*/