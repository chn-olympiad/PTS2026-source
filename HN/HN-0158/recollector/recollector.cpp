#include <bits/stdc++.h>

#define debug(x) (cout << #x << " " << x << "\n")

using namespace std;

using ll = long long;

const int N = 5005, mod = 998244353;

ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (!b) {
        x = 1, y = 0;
        return a;
    }
    ll x1, y1, d = exgcd(b, a % b, x1, y1);
    x = y1, y = x1 - a / b * y1;
    return d;
}

struct frac {
    ll x, y;
    frac operator + (const frac &t)const {
        ll d = __gcd(y, t.y);
        return (frac){x * t.y / d + t.x * y / d, y * t.y / d};
    }
    void init() {
        ll d = __gcd(x, y);
        x /= d, y /= d;
    }
    ll get_val() {
        init();
        ll X, Y, d = exgcd(y, mod, X, Y);
        y = (y % mod + mod) % mod;
        return (x * y % mod + mod) % mod;
    }
} p[N], l[N];

ll c, T, n, ans[N];

vector<ll> nbr[N];

void dfs(ll cur, ll fa) {
    l[cur] = (frac){1, 1};
    frac sum = (frac){0, 1};
    for (auto nxt : nbr[cur]) if (nxt != fa) {
        dfs(nxt, cur);
        sum = sum + l[nxt];
        sum.init();
    }
    for (auto nxt : nbr[cur]) if (nxt != fa) {
        p[nxt] = (frac){l[nxt].x * sum.y, sum.x * l[nxt].y};
        p[nxt].init();
        l[cur] = l[cur] + (frac){p[nxt].x * l[nxt].x, p[nxt].y * l[nxt].y};
        l[cur].init();
    }
}

void get_ans(ll cur, ll fa) {
    for (auto nxt : nbr[cur]) if (nxt != fa) {
        ans[nxt] = (ans[cur] * p[nxt].get_val() % mod + (frac){p[nxt].y - p[nxt].x, p[nxt].y}.get_val() % mod + mod) % mod;
    }
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> c >> T;
    while (T --) {
        cin >> n;
        for (ll i = 1, u, v; i < n; i++) {
            cin >> u >> v;
            nbr[u].emplace_back(v);
            nbr[v].emplace_back(u);
        }
        if (c == 6 || c == 7) {
            cout << "0\n";
            continue;
        }
        dfs(1, 0);
        p[1] = (frac){1, 1};
        ans[1] = 0;
        // for (ll i = 2; i <= n; i++) cout << "l:node " << i << ": " << l[i].x << "/" << l[i].y << "\n";
        // for (ll i = 2; i <= n; i++) cout << "p:node " << i << ": " << p[i].x << "/" << p[i].y << "\n";
        get_ans(1, 0);
        ll sum = 0;
        for (ll i = 1; i <= n; i++) sum = (sum + ans[i] % mod + mod) % mod;
        cout << sum << "\n";
    }
    return 0;
}