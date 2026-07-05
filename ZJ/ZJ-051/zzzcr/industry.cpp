#include <bits/stdc++.h>
using namespace std;

#define file(name) freopen(#name".in", "r", stdin), freopen(#name".out", "w", stdout)
#define _f(i, a, b) for(int i = a; i <= b; i++)
#define _d(i, a, b) for(int i = a; i >= b; --i)
using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
#define fi first
#define se second
#define all(container) container.begin(), container.end()

constexpr int N = 1e5 + 5;

const ull mask = mt19937_64(time(0))();

ull shift(ull x) {
    x ^= mask;
    x ^= x >> 17;
    x ^= x << 7;
    x ^= x >> 13;
    x ^= mask;
    return x;
}

int c, n, m, ht[N], val[N], p[N], rk[N], suf[N], ans[N], fa[N], kf[20][N], dep[N];
vector<int> G[N], vec[N], son[N], qwq[N];
ull hsh[N];

struct qry {
    int s, t, ox, oy, r, id;
    void rd() {
        cin >> s >> t >> ox >> oy >> r;
    }
} q[N];

void dfs(int x, int f) {
    ht[x] = 1, hsh[x] = 1, fa[x] = f;
    for(int v : G[x]) if(v != f) dfs(v, x), hsh[x] += shift(hsh[v]), ht[x] = max(ht[x], ht[v] + 1);
}
void dfs1(int x, int f) { 
    kf[0][x] = f, dep[x] = dep[f] + 1;
    _f(i, 1, 18) kf[i][x] = kf[i - 1][kf[i - 1][x]];
    for(int v : G[x]) if(v != f) dfs1(v, x);
}
int lca(int x, int y) {
    if(dep[x] != dep[y]) {
        if(dep[x] < dep[y]) swap(x, y);
        int k = dep[x] - dep[y];
        _d(i, 18, 0) if(k >> i & 1) x = kf[i][x];
    }
    if(x == y) return x;
    _d(i, 18, 0) if(kf[i][x] != kf[i][y]) x =kf[i][x], y = kf[i][y];
    return kf[0][x];
}

void solve() {
    cin >> c >> n;
    _f(i, 1, n - 1) {
        int u, v; cin >> u >> v;
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    cin >> m;
    _f(i, 1, m) q[i].rd(), q[i].id = i;
    if(c == 1) {
        int rt = -1;
        _f(i, 1, n) if((int)G[i].size() == n - 1) {
            rt = i;
            break;
        }
        _f(i, 1, m) {
            auto [s, t, ox, oy, r, id] = q[i];
            vector<int> S, T, rd;
            if(s == rt && t == rt) rd.emplace_back(s);
            else if(s == rt || t == rt) rd.emplace_back(rt), rd.emplace_back(s ^ t ^ rt);
            else rd.emplace_back(s), rd.emplace_back(t), rd.emplace_back(rt);
            if(!ox) S.emplace_back(s);
            else S = rd;
            if(!oy) T.emplace_back(t);
            else T = rd;
            int ans = 0;
            for(auto a : S) for(auto b : T) {
                if(a == rt) {
                    if(b == rt) ans += (1 <= r);
                    else ans += (2 <= r);
                } else {
                    if(b == rt) ans += (2 <= r);
                    else if(a == b) ans += (1 <= r);
                    else ans += (3 <= r);
                }
            }
            cout << ans << '\n';
        }
        return ;
    }
    if(c >= 5 && c <= 8) {
        _f(i, 1, m) {
            qwq[q[i].s].emplace_back(i);
        }
        _f(i, 1, n) {
            if(qwq[i].empty()) continue;
            _f(j, 1, n) son[j].clear();
            dfs(i, 0);
            _f(j, 1, n) {
                if(ht[j] != 1) continue;
                int x = j;
                while(x != i) {
                    x = fa[x];
                    son[x].emplace_back(j);
                }
            }
            _f(j, 1, n) vec[j].clear();
            _f(j, 1, n) vec[ht[j]].emplace_back(j);
            _f(j, 2, ht[i]) {
                for(auto it : vec[j]) reverse(all(son[it]));
                sort(all(vec[j]), [&](int x, int y) {
                    if(hsh[x] == hsh[y]) return false;
                    int sx = son[x].size(), sy = son[y].size();
                    _f(i, 0, min(sx, sy) - 1) {
                        int u = son[x][i],v = son[y][i];
                        if(ht[u] != ht[v] || val[u] != val[v]) {
                            return ht[u] != ht[v] ? ht[u] < ht[v] : val[u] < val[v];
                        }
                    }
                    return sx < sy;
                }) ;
                int lst = *vec[j].begin(), ct = 1;
                for(auto it : vec[j]) {
                    if(hsh[it] == hsh[lst]) val[it] = ct;
                    else val[it] = ++ct, lst = it;
                }
                for(auto it : vec[j]) {
                    int x = it;
                    while(x != i) {
                        x = fa[x];
                        son[x].emplace_back(it);
                    }
                }
            }
            iota(p + 1, p + n + 1, 1);
            sort(p + 1, p + n + 1, [&](int x, int y) {
                return ht[x] != ht[y] ? ht[x] > ht[y] : val[x] > val[y];
            }) ;
            val[p[n]] = 1;
            int lst = p[n];
            _d(j, n - 1, 1) {
                if(hsh[p[j]] == hsh[lst]) val[p[j]] = val[lst];
                else val[p[j]] = val[lst] + 1, lst = p[j];
            }
            fill(suf, suf + n + 1, 0);
            _f(j, 1, n) suf[val[j]]++;
            _d(j, n, 1) suf[j] += suf[j + 1];
            _f(j, 1, n) rk[j] = suf[val[j] + 1] + 1;
            for(auto it : qwq[i]) {
                ans[q[it].id] = (rk[q[it].t] <= q[it].r);
            }
        }
        _f(i, 1, m) cout << ans[i] << '\n';
        return ;
    }
    if(c == 2) {
        dfs1(1, 0);
        _f(i, 1, m) {
            auto [s, t, ox, oy, r, id] = q[i];
            if(ox && oy) cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << '\n';
            else if(ox || oy) cout << 1 << '\n';
            else cout << (s == t ? 1 : 0) << '\n';
        }
        return ;
    }
}

signed main() {
    file(industry);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    solve();
    return 0;
}