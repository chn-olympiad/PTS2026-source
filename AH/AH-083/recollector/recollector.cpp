#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int p = 998244353;

ll exgcd(ll x, ll y, ll & a, ll & b){
    if (x % y == 0){
        a = 0, b = 1;
        return y;
    }
    else{
        ll res = exgcd(y, x % y, a, b);
        ll t = a;
        a = b, b = t - b*(x/y);
        return res;
    }
}
#define next next_
const int N = 5005;
int head[N], next[N<<1], to[N<<1], cnt;

ll Ans = 0;
void init(){
    for (int i = 0; i < N; i++){
        head[i] = to[i] = next[i] = -1;
    }
    cnt = 0;
    Ans = 0;
    // memset(lp, 0, sizeof lp);
}

void add_edge(int u, int v){
    next[cnt] = head[u];
    to[cnt] = v;
    head[u] = cnt;
    cnt++;
}
int c, t, n;
void input(){
    cin >> n;
    for (int i = 0; i < n - 1; i++){
        int u, v;
        cin >> u >> v;
        add_edge(u, v);
        add_edge(v, u);
    }
}
map<ll, ll> depth[N];

// int hp[N], lp[N];

void dfs2(int u, int v, int cur, int pa, ll & ans, ll val, ll ps){
    while (cur != -1 && (to[cur] == pa || to[cur] == v)) cur=next[cur];
    if (cur == -1){
        ll a2, b;
        // exgcd(ps, p, a1, b);
        exgcd(val, p, a2, b);
        ans += (ps%p)*(a2%p)%p;
        ans %= p;
        return;
    }
    int w = to[cur];
    for (pair<int, int> d: depth[w]){
        dfs2(u, v, next[cur], pa, ans, (val + d.first)%p,  ps%p * (d.second%p) % p);
    }
}

int ch[N];

void dfs(int u, int pa){
    // printf("dfs %d from %d\n", u, pa);
    depth[u].clear();
    if (next[head[u]] == -1 && to[head[u]] == pa){
        depth[u][1] = 1;
        ch[u] = 1;
        return;
    }
    ch[u] = 1;
    for (int e = head[u]; e != -1; e = next[e]){
        int v = to[e];
        if (v == pa) continue;
        dfs(v, u);
        ch[u] += ch[v];
    }
    for (int e = head[u]; e != -1; e = next[e]){
        int v = to[e];
        if (v == pa) continue;
        ll hep = 0;
        for (pair<ll, ll> d: depth[v]){
            ll ans = 0;
            dfs2(u, v, head[u], pa, ans, d.first, d.second);
            if (!depth[u].count(d.first+1)) depth[u][d.first + 1] = 0;
            depth[u][d.first + 1] += d.first*ans;
            // hp[e>>1] = ans%p;
            // ll lep, b;
            // exgcd(ans, p, lep, b);
            hep += d.first*ans;
            hep %= p;
            // printf("hp %d = %d\n", e>>1, hp[e>>1]);
            
            // printf("add %d %lld %lld %lld\n", u, d.first+1, d.first, ans);
        }
        Ans += (1-hep)%p * ch[v] % p;
        Ans %= p;
        // printf("lp %d = %d\n", e>>1, lp[e>>1]);
    }
    // printf("%d:\n", u);
    // for (pair<ll, ll> d: depth[u]){
        // printf("%lld: %lld\n", d.first, d.second);
    // }
}

void solve(){
    dfs(1, 0);
    // printf("Ans: \n");
    cout << (Ans + p)%p << '\n';
}

int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> c >> t;
    while (t--){
        init();
        input();
        solve();
    }
    return 0;
}