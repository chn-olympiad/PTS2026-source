#include<iostream>
#include<cassert>
using namespace std;
typedef long long ll;
const int N = 5010;
const int MOD = 998244353;

void print(int x) {
    if(x <= 200) { cout << x << ' '; return; }
    for(int i = 1; i <= 200; i++)
        if((ll)x * i % MOD <= 200) { cout << (ll)x * i % MOD << '/' << i << ' '; return; }
    cout << x << ' ';
}

inline void add(int &a, int b) { a += b; (a >= MOD) && (a -= MOD); }
inline int qpow(int a, int b) {
    int res = 1;
    while(b) {
        if(b & 1) res = (ll)res * a % MOD;
        a = (ll)a * a % MOD;
        b >>= 1;
    }
    return res;
}

struct Edge {
    int v, next;
} pool[2 * N];
int ne, head[N];
inline void addEdge(int u, int v) {
    pool[++ne] = {v, head[u]};
    head[u] = ne;
}

int T, n;
int sz[N], dep[N], ans[N];
int f[N][N], mn[N];

int g[N][N], len[N], mn2[N], pt[N], nn, cur, cur_mn;
int b[N][N], top;

int inv[N];

void insert(int g[], int len, int L) {
    for(int i = cur + len; i >= 1; i--) {
        int tmp = 0;
        for(int j = max(i - cur, L); j <= min(len, i - cur_mn); j++) {
            add(tmp, (ll)b[top][i - j] * g[j] % MOD);
        }
        b[top + 1][i] = tmp;
    }
    ++top;
    cur += len;
    cur_mn += L;
}
void roll_back(int len, int L) {
    top--;
    cur -= len;
    cur_mn -= L;
}

void solve(int l, int r, int id) {
    if(l == r) {
        for(int i = 1; i <= len[l]; i++) {
            for(int j = 0; j <= cur; j++) {
                int tmp = (ll)i * inv[i + j] % MOD * g[l][i] % MOD * b[top][j] % MOD;
                add(f[id][i + 1], tmp);
                add(ans[pt[l]], tmp);
            }
        }
        return;
    }
    int mid = (l + r) >> 1;
    for(int i = mid + 1; i <= r; i++)
        insert(g[i], len[i], mn2[i]);
    solve(l, mid, id);
    for(int i = r; i >= mid + 1; i--)
        roll_back(len[i], mn2[i]);
    for(int i = l; i <= mid; i++)
        insert(g[i], len[i], mn2[i]);
    solve(mid + 1, r, id);
    for(int i = mid; i >= l; i--)
        roll_back(len[i], mn2[i]);
}

void dfs(int u, int fa) {
    sz[u] = 1;
    if(fa && !pool[head[u]].next) {
        f[u][1] = 1, dep[u] = 1;
        mn[u] = 1;
        return;
    }
    mn[u] = N + 5;
    for(int e = head[u]; e; e = pool[e].next) {
        int v = pool[e].v;
        if(v == fa) continue;
        dfs(v, u);
        sz[u] += sz[v];
        mn[u] = min(mn[u], mn[v] + 1);
        dep[u] = max(dep[u], dep[v] + 1);
    }
    nn = 0;
    for(int e = head[u]; e; e = pool[e].next) {
        int v = pool[e].v;
        if(v == fa) continue;
        ++nn; len[nn] = dep[v]; pt[nn] = v; mn2[nn] = mn[v];
        for(int i = 1; i <= dep[v]; i++) g[nn][i] = f[v][i];
    }
    b[0][0] = 1;
    solve(1, nn, u);
}

inline void clear() {
    for(int i = 1; i <= n; i++) head[i] = 0; ne = 0;
    for(int i = 1; i <= n; i++) {
        sz[i] = ans[i] = dep[i] = mn[i] = 0;
        for(int j = 0; j <= n; j++) f[i][j] = 0;
    }
}

int main() {

    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    ios::sync_with_stdio(0);
    cin.tie(0);

    inv[1] = 1;
    for(int i = 2; i < N; i++) inv[i] = MOD - (ll)inv[MOD % i] * (MOD / i) % MOD;

    cin >> T >> T;
    while(T--) {
        cin >> n; clear();
        if(n == 1) {
            cout << 0 << '\n';
            break;
        }
        for(int i = 1; i <= n - 1; i++) {
            int u, v; cin >> u >> v;
            addEdge(u, v); addEdge(v, u);
        }
        dfs(1, 0);
        int res = 0;
        for(int i = 2; i <= n; i++) add(res, (ll)sz[i] * (MOD + 1 - ans[i]) % MOD);
        cout << res << '\n';
    }

    return 0;
}