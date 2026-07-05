#include <bits/stdc++.h>
#define ll long long 
#define fi first
#define se second
#define PII pair<int, int>
#define PLL pair<ll, ll>
#define mk make_pair
#define INF 0x3f3f3f3f
#define INFx 0x3f3f3f3f3f3f3f3f
using namespace std;

int read(); // choose to use
void write(int x);

const int N = 5010;
const int mod = 998244353;

int n;
int h[N], e[N << 1], ne[N << 1], idx = 1;

void init() {
    for (int i = 1; i <= n; i ++) h[i] = 0;
    idx = 1;
}

void add(int x, int y) {
    e[++ idx] = y, ne[idx] = h[x], h[x] = idx;
}

int fp(int a, int b) {
    int res = 1;
    while (b) {
        if (b & 1) res = 1ll * res * a % mod;
        a = 1ll * a * a % mod;
        b >>= 1;
    }
    return res;
}  

// subtask1 6 - 7 8pts
void solve1() { 
    cout << 0 << '\n';
}

// subtask2 1 - 5 20pts
int ep, ex;
bool st[N];
int l[N], c[N];

bool dfs(int u, int fa) {
    int cnt = 0, son = 0, sum = 0;
    ex += c[u];
    for (int i = h[u]; i; i = ne[i]) {
        int v = e[i];
        if (v == fa) continue;
        c[v] = c[u] + (st[v] == 0);
        if(!dfs(v, u)) return false;
        sum += l[v];
        cnt += st[v];
        son ++;
    }
    
    if (son && cnt != 1) return false;
    
    for (int i = h[u]; i; i = ne[i]) {
        int v = e[i];
        if (v == fa) continue;
        if (st[v]) {
            l[u] = l[v];
            ep = 1ll * ep * l[v] * fp(sum, mod - 2) % mod;
        } 
    }
    l[u] ++;

    return true;
}

void solve2() { 
    int ans = 0;
    for (int i = 0; i < (1 << n); i ++) {
        if (i & 1) continue; // Don't link root
        
        for (int j = 1; j <= n; j ++) {
            st[j] = i >> j - 1 & 1;
            l[j] = 0, c[j] = 0;
        }
        
        ep = 1, ex = 0;
        if(!dfs(1, 0)) continue;
        ans = (ans + 1ll * ep * ex % mod) % mod;
    }
    cout << ans << '\n';
}

void solve() {
    init();
    cin >> n;
    bool flag1 = 1;
    for (int i = 1; i < n; i ++) {
        int u, v;
        cin >> u >> v;
        add(u, v), add(v, u);
        if (u != i || v != i + 1) flag1 = 0;
    }

    if (flag1) solve1();
    else solve2();
}

int main() {
    // freopen("sample.in", "r", stdin);
    // freopen("sample.out", "w", stdout);
    freopen("recollector", "r", stdin);
    freopen("recollector", "w", stdout);
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    int c, t;
    cin >> c >> t;
    while (t --) solve();

    return 0;
}

int read() {
    int x = 0, f = 1;
    char ch = getchar();
    while (ch < '0' || ch > '9') {
        if (ch == '-') f = -1;
        ch = getchar();
    }
    while ('0' <= ch && ch <= '9') {
        x = x * 10 + ch - '0';
        ch = getchar();
    }
    return x * f;
}

void write(int x) {
    if (x < 0) x = -x, putchar('-');
    if (x > 9) write(x / 10);
    putchar(x % 10 + '0');
}