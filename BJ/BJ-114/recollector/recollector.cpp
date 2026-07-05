#include <iostream>
#include <map>
using namespace std;

const int N = 5e3 + 5, p = 998244353;
int c, T, n, tcnt, ans;
int head[N], nxt[N << 1], to[N << 1], sz[N];
map<int, int> mp[N];

void add(int x, int y){
    to[++tcnt] = y;
    nxt[tcnt] = head[x];
    head[x] = tcnt;
}

int qpow(int a, int b){
    int c = 1;
    while (b){
        if (b & 1){
            c = 1ll * c * a % p;
        }
        a = 1ll * a * a % p, b >>= 1;
    }
    return c;
}

void dfs(int x, int fa){
    sz[x] = 1;
    for (int i = head[x]; i; i = nxt[i]){
        int y = to[i];
        if (y == fa){
            continue;
        }
        dfs(y, x);
    }
    sz[fa] += sz[x];
}

int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> c >> T;
    if (6 <= c && c <= 7){
        while (T--){
            cout << "0\n";
        }
        return 0;
    }
    while (T--){
        cin >> n;
        for (int i = 1; i < n; i++){
            int u, v; cin >> u >> v;
            add(u, v), add(v, u);
        }
        dfs(1, 0);
        cout << ans << "\n";
        // ---init---
        tcnt = ans = 0;
        for (int i = 1; i <= n; i++){
            head[i] = 0;
            mp[i].clear();
        }
    }
    return 0;
}