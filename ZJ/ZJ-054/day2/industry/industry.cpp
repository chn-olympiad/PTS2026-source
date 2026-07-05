#include <bits/stdc++.h>
#define int long long
#define For(i, x, y) for (int i = (x); i <= (y); i++)
#define rep(i, x, y) for (int i = (x); i >= (y); i--)
#define pb emplace_back
using namespace std;
using vi = vector<int>;
const int N = 1e5 + 5;
int n, m;
vi e[N];
int dep[N], fa[N];
void dfs(int x) {
    dep[x] = dep[fa[x]] + 1;
    for (int y : e[x]) {
        if (y != fa[x]) {
            fa[y] = x;
            dfs(y);
        }
    }
    return;
}
int dis(int x, int y) {
    int res = 0;
    if (dep[x] < dep[y]) swap(x, y);
    while (dep[x] > dep[y]) res++, x = fa[x];
    while (x != y) res += 2, x = fa[x], y = fa[y];
    res++;
    return res;
}
vi get(int x, int y) {
    vi pos;
    if (dep[x] < dep[y]) swap(x, y);
    while (dep[x] > dep[y]) pos.pb(x), x = fa[x];
    while (x != y) pos.pb(x), pos.pb(y), x = fa[x], y = fa[y];
    pos.pb(x);
    return pos;
}
void solve2() {
    cin >> m;
    while (m--) {
        int s, t, op1, op2, r;
        cin >> s >> t >> op1 >> op2 >> r;
        if (!op1 && !op2) {
            cout << (s == t) << '\n';
        } else if (op1 && op2) {
            cout << dis(s, t) << '\n';
        } else {
            cout << 1 << '\n';
        }
    }
    return;
}
int rt;
int calc(int x, int y) {
    if (x == y) return 1;
    if (x == rt) {
        return 2;
    }
    if (y == rt) {
        return 2;
    }
    return 3;
}
void solve1() {
    For (i, 1, n) {
        if (e[i].size() == n - 1) {
            rt = i; break;
        }
    }
    cin >> m;
    while (m--) {
        int s, t, op1, op2, r;
        cin >> s >> t >> op1 >> op2 >> r;
        vi p1, p2;
        if (!op1) p1 = vi{s};
        else p1 = get(s, t);
        if (!op2) p2 = vi{t};
        else p2 = get(s, t);
        int res = 0;
        for (int x : p1) {
            for (int y : p2) {
                if (calc(x, y) <= r) {
                    res++;
                }
            }
        }
        cout << res << '\n';
    }
    return;
}
int siz[N];
void dfs(int x, int lst) {
    siz[x] = 1;
    for (int y : e[x]) {
        if (y != lst) {
            dfs(y, x);
            siz[x] += siz[y];
        }
    }
    return;
}
const int V = 2005;
int todo[N];
int f[V][V];
void solve3() {
    For (x, 1, n) {
        dfs(x, 0); 
        For (i, 1, n) todo[i] = i;
        sort(todo + 1, todo + n + 1, [&](int i, int j) {
            return siz[i] > siz[j];
        });
        for (int i = 1, j = 1; i <= n; i = j + 1) {
            j = i;
            while (j <= n && siz[todo[i]] == siz[todo[j]]) j++;
            For (k, i, j) f[x][todo[k]] = i;
        }
    } 
    cin >> m;
    while (m--) {
        int s, t, _, __, r; cin >> s >> t >> _ >> __ >> r;
        cout << (f[s][t] <= r) << '\n';
    }
    return;
}
signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int _; cin >> _;
    cin >> n;
    For (i, 1, n - 1) {
        int x, y; cin >> x >> y;
        e[x].pb(y); e[y].pb(x);
    }
    dfs(1);
    if (_ == 2) {
        solve2();
        return 0;
    }
    if (_ == 1) {
        solve1();
        return 0;
    }
    if (_ >= 5 && _ <= 8) {
        solve3();
        return 0;
    }
    cin >> m;
    while (m--) cout << "1\n";
    return 0;
}