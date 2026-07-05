/*

To the Infinity de chao ji jia qiang ban !!?!???!?!??

update on 13:05: xie ni ma. bao li pao lu le.

O(nm\log^2n) shi shen me wan yi. zen me bao li zhi you 24 fen.

wcczygq.

smsjdgznh. wjbhdsjcj, zd, qq, rnctsddby. 

ydzjyyfb. jyhz, ejypm. smlzhdsjlgwdsxbyswfwh, egwptpcdjyzsjdcsxzlxxxch. zywrrm, tgqxzwfyyzjdhx, gfmhqyzrxw. zybwjdss, msxdnz, nqdhcdml, cnmzwdmdkq. 

zyzzbjyjjwgjfhdzyl. fbycjdpy, tdycjdjd, zzxsxzzwcygjtdskcf, ysjdhnles. gqdrzwfcl, wzbgsyggk. dwrrkwzmyczyzlzlxxxsj, zygcjqzz, zsydfhllwgqdzz, gsjknddtm. mhdsgclgwdst, wbxmyz. 

gqyjng, wdzhyxq. zsscsybg, ehyyzbdgbzgzdxt. zgwdzylcdlxxtz. 

wgznltl? wwwzj. 

*/
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef long long ll;
ll n, m, c, cnt[100002], td[100002], dfn[100002], sz[100002], rk[100002], e[200002], ne[200002], h[100002], idx, d[100002], rt, fla[22][100002], fa[100002], dep[100002], base = 114513, trt[100002], mns = 114514;
ull pw[100002];
struct node {
    ull s; ll ls, rs;
}tr[2000002];
void add(ll x, ll y) {
    d[x] ++, e[++ idx] = y, ne[idx] = h[x], h[x] = idx;
}
ll calc(ll x, ll y) {
    if (x == rt) return y == rt ? 1 : 2;
    return y == x ? 1 : (y == rt ? 2 : 3);
}
void dfs_dep(ll x) {
    dep[x] = dep[fla[0][x]] + 1;
    for (ll i = 1; (1 << i) <= n; i ++ ) fla[i][x] = fla[i - 1][fla[i - 1][x]];
    for (ll i = h[x]; i; i = ne[i]) {
        ll y = e[i];
        if (y == fla[0][x]) continue;
        fla[0][y] = x, dfs_dep(y);
    }
}
ll lca(ll x, ll y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (ll i = 20; ~i; i -- ) if ((1 << i) & (dep[x] - dep[y])) x = fla[i][x];
    if (x == y) return x;
    for (ll i = 20; ~i; i -- ) if (fla[i][x] != fla[i][y]) x = fla[i][x], y = fla[i][y];
    return fla[0][x];
}
void update(ll &x, ll l, ll r, ll p) {
    if (! x) x = ++ idx;
    if (l == r) return tr[x].s ++, void();
    ll mid = l + r >> 1;
    if (mid >= p) update(tr[x].ls, l, mid, p);
    if (mid <  p) update(tr[x].rs,mid+1,r, p);
    tr[x].s = tr[tr[x].ls].s + tr[tr[x].rs].s * pw[mid - l + 1];
}
bool query(ll x1, ll x2, ll l, ll r) { // x1 > x2 ? 
    if (l == r) return tr[x1].s > tr[x2].s;
    ll mid = l + r >> 1;
    if (tr[tr[x1].rs].s == tr[tr[x2].rs].s) return query(tr[x1].ls, tr[x2].ls, l, mid);
    if (tr[tr[x1].rs].s != tr[tr[x2].rs].s) return query(tr[x1].rs, tr[x2].rs,mid+1,r);
}
void dfs_fa(ll x) {
    sz[x] = 1;
    dfn[x] = ++ idx;
    for (ll i = h[x]; i; i = ne[i]) {
        ll y = e[i];
        if (y == fa[x]) continue;
        fa[y] = x, dfs_fa(y), sz[x] += sz[y];
    }
}
struct pqnode {
    ll x;
    bool operator < (const pqnode b) const {
        return query(trt[x], trt[b.x], 1, n);
    }
};
priority_queue<pqnode> pq;
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    freopen("industry12.in", "r", stdin);
    freopen("industry.out","w",stdout);
    cin >> c >> n;
    pw[0] = 1;
    for (ll i = 1; i <= 100000; i ++ ) pw[i] = pw[i - 1] * base;
    for (ll i = 1, x, y; i < n; i ++ ) cin >> x >> y, add(x, y), add(y, x);
    idx = 0;
    cin >> m;
    if (c == 1) {
        while (d[++ rt] != n - 1);
        for (ll s, t, ox, oy, r, res; m --; ) {
            cin >> s >> t >> ox >> oy >> r;
            res = 0;
            vector<ll> px, py;
            px.clear(), py.clear();
            if (s == t || !ox) px.push_back(s);
            else {
                px.push_back(rt);
                if (s != rt) px.push_back(s);
                if (t != rt) px.push_back(t);
            }
            if (s == t || !oy) py.push_back(t);
            else {
                py.push_back(rt);
                if (s != rt) py.push_back(s);
                if (t != rt) py.push_back(t);
            }
            for (ll i : px) for (ll j : py) res += (calc(i, j) <= r);
            cout << res << "\n";
        }
    }
    else if (c == 2) {
        dfs_dep(1);
        for (ll s, t, ox, oy, r; m --; ) {
            cin >> s >> t >> ox >> oy >> r;
            if (ox && oy) cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << "\n";
            else if (! ox && ! oy && s != t) cout << "0\n";
            else cout << "1\n";
        }
    }
    else if (c >= 3 && c <= 14) {
        for (ll t, ox, oy, r; m --; ) {
            cin >> rt >> t >> ox >> oy >> r;
            while (idx) tr[idx --] = {0, 0, 0};
            for (ll i = 1; i <= n; i ++ ) trt[i] = rk[i] = fa[i] = cnt[i] = 0, td[i] = d[i];
            dfs_fa(rt);
            idx = 0;
            while (! pq.empty()) pq.pop();
            for (ll i = 1; i <= n; i ++ ) if (td[i] == (i != rt)) pq.push({i});
            ll lst = 0;
            rk[lst] = 1;
            while (! pq.empty()) {
                ll x = pq.top().x; pq.pop();
                cnt[rk[x] = rk[lst] + (lst && tr[trt[lst]].s != tr[trt[x]].s)] ++;
                lst = x;
                update(trt[fa[x]], 1, n, rk[x]);
                if ((-- td[fa[x]]) == (fa[x] != rt)) pq.push({fa[x]});
            }  
            for (ll i = rk[rt] - 1; i; i -- ) cnt[i] += cnt[i + 1];
            cout << (cnt[rk[t] + 1] < r) << "\n";
        }
    }
}