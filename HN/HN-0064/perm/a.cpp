#include<bits/stdc++.h>
#define int long long
#define mp make_pair
#define pb push_back
#define fi first
#define se second
#define pii pair<int, int>

using namespace std;

inline void read(int &x){
    x=0;int f=1;char c=getchar();
    while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
    while(c>='0'&&c<='9'){x=(x<<1)+(x<<3)+(c-'0');c=getchar();}
    x*=f;
}

inline void write(int x){
    if(x<0){putchar('-');x=-x;}
    if(x==0) return ;
    write(x/10);putchar(x%10+'0');
}

inline void  print(int x){
    if(x==0) putchar('0');else write(x);
    putchar('\n');
}

const int N = 5e5 + 10, mod = 998244353, K = 15;

int qpow(int a, int b){
    int res = 1;
    while(b){
        if(b & 1) res = res * a % mod;
        b >>= 1;a = a * a % mod;
    }
    return res;
}

int c, n, q;
vector<int> g[N];
int f[N][K], dep[N];

void dfs(int x, int fa){
    dep[x] = dep[fa] + 1;f[x][0] = fa;
    for(int i = 1; i < K; i++) f[x][i] = f[f[x][i - 1]][i - 1];
    for(auto y : g[x]) if(y != fa) dfs(y, x);
}

int lca(int u, int v){
    if(dep[u] < dep[v]) swap(u, v);
    for(int i = K - 1; i >= 0; i--) if(dep[f[u][i]] >= dep[v]) u = f[u][i];
    if(u == v) return u;
    for(int i = K - 1; i >= 0; i--) if(f[u][i] != f[v][i]) u = f[u][i], v = f[v][i];
    return (u == v ? u : f[u][0]);
}

int lens(int u, int v){
    return dep[u] + dep[v] - 2 * dep[lca(u, v)];
}

int tim, st[N];
vector<int> tg[N];
map<int, int> ti[N], fl[N];

int ck(int x, int y){
    if(ti[x][y] == tim) return fl[x][y];
    if(dep[x] == dep[y] && dep[x] == 1) return 3;
    if(dep[x] != dep[y]){
        ti[x][y] = ti[y][x] = tim;
        if(dep[x] > dep[y]){fl[x][y] = 1;fl[y][x] = 0;return 1;}
        else{fl[x][y] = 0;fl[y][x] = 1;return 0;}
    }
    if(dep[x] == 2){
        if(st[x] > st[y]) return 1;
        else if(st[x] < st[y]) return 0;
        return 3;
    }
    ti[x][y] = ti[y][x] = tim;
    int l = tg[x].size() - 1, r = tg[y].size() - 1;
    while(l >= 0 && r >= 0){
        int flt = ck(tg[x][l], tg[y][r]);
        if(flt < 2){fl[x][y] = flt;fl[y][x] = flt^1;return flt;}
        l--;r--;
    }
    if(l != 0){fl[x][y] = 1;fl[y][x] = 0;return 1;}
    if(r != 0){fl[x][y] = 0;fl[y][x] = 1;return 0;}
    fl[x][y] = 3;fl[y][x] = 3;return 3;
}

bool cmp(int u, int v){
    if(ck(u, v)) return 0;
    else return 1;
}

void dfs1(int x, int fa){
    int tag = 0;
    int sum = 0;
    for(auto y : g[x]){
        if(y != fa){
            dfs1(y, x);dep[x] = max(dep[x], dep[y] + 1), tag = 1;
        }
    }
    if(!tag){dep[x] = 1;return ;}
    if(dep[x] == 2){for(auto y : g[x]) if(y != fa) st[x]++;}
    else{
        for(auto y : g[x]) if(y != fa) tg[x].pb(y);
        sort(tg[x].begin(), tg[x].end(), cmp);
    }
}

signed main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    read(c);read(n);
    for(int i = 1, u, v; i < n; i++){
        read(u);read(v);g[u].pb(v);g[v].pb(u);
    }
    read(q);
    if(c == 1){
        int rt = 0;
        for(int i = 1; i <= n; i++) if(g[i].size() == n - 1) rt = i;
        int cnt = 0;
        while(q--){
            cnt++;
            int s, t, o1, o2, r, ans = 0;
            read(s);read(t);read(o1);read(o2);read(r);
            if(s == t){if(r == 1) print(1);else print(0);continue;}
            if(o1 == 0 && o2 == 0){
                if(r >= 2) ans = 1;
                else ans = 0;
            }
            if(o1 == 0 && o2 == 1){
                if(s != rt && t != rt){
                    ans++;if(r >= 2) ans++;if(r >= 3) ans++;
                }
                if(s == rt){ans++;if(r>=2)ans++;}
                if(t == rt){if(r>=2)ans++;ans++;}
            }
            if(o1 == 1 && o2 == 0){
                if(s != rt && t != rt){
                    ans+=2;if(r >= 3) ans++;
                }
                if(s == rt){ans++;if(r>=2)ans++;}
                if(t == rt){if(r>=2)ans++;ans++;}
            }
            if(o1 == 1 && o2 == 1){
                if(s != rt && t != rt){
                    if(r >= 3) ans=9;
                    else if(r>=2) ans=7;
                    else ans=3;
                }
                else{if(r>=2) ans=4;else ans=2;}
            }
            print(ans);
        }
        return 0;
    }
    if(c == 2){
        dfs(1, 0);
        while(q--){
            int s, t, o1, o2, r, ans = 0;
            read(s);read(t);read(o1);read(o2);read(r);
            if(s == t){if(r == 1) print(1);else print(0);continue;}
            if(o1 == 0 && o2 == 0){ans = 0;}
            if(o1 == 0 && o2 == 1){ans = 1;}
            if(o1 == 1 && o2 == 0){ans = 1;}
            if(o1 == 1 && o2 == 1){ans = lens(s, t)+1;}
            print(ans);
        }
        return 0;
    }
    if(c == 3 || c == 4){
        dfs(1, 0);
        while(q--){
            int s, t, o1, o2, r, ans = 0;
            read(s);read(t);read(o1);read(o2);read(r);
            if(s == t){if(r == 1) print(1);else print(0);continue;}
            if(lca(s, t) == s || lca(s, t) == t) ans = 1;
            print(ans);
        }
        return 0;
    }
    while(q--){
        int s, t, o1, o2, r, ans = 0;
        tim++;
        read(s);read(t);read(o1);read(o2);read(r);
        if(s == t){if(r == 1) print(1);else print(0);continue;}
        for(int i = 1; i <= n; i++) tg[i].clear(), dep[i] = 0;
        dfs1(s, 0);/*
        for(int i = 1;i  <= n; i++){
            if(tg[i].size()){
                cout<<i<<':';
                for(auto y : tg[i]) cout<<y<<' ';
                cout<<endl;
            }
        }*/
        for(int i = 1; i <= n; i++){
            if(i == t) continue;
            int w = ck(i, t);if(w != 3) ans += w;
        }
        ans++;cout<<ans<<',';
        if(ans <= r) print(1);
        else print(0);
    }
    return 0;
}
//20260308,