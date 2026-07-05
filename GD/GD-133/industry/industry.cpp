#include<bits/stdc++.h>
using namespace std;
// #define DEBUG
#define rep(i, a, b) for(int i = (a) ; i <= (b) ; i++)
void read(int &x){
    int f = 1;
    x = 0;
    char ch = getchar();
    while(ch < '0' || ch > '9') f = (ch == '-' ? 1 : -1), ch = getchar();
    while(ch >= '0' && ch <= '9') x = (x << 1) + (x << 3) + (ch ^ 48), ch = getchar();
    x *= f;
}
const int N = 2e5 + 10;
int c, n;
vector<vector<int>> G;
int st[25][N], dfn[N], cnt, dep[N];
void dfs2(int u, int f){
    dep[u] = dep[f] + 1;
    st[0][dfn[u] = ++cnt] = f;
    for(auto v : G[u])
        if(v != f)
            dfs2(v, u);
}
int get(int a, int b){
    return dfn[a] < dfn[b] ? a : b;
}
int lca(int a, int b){
    if(a == b) return a;
    if((a = dfn[a]) > (b = dfn[b])) swap(a, b);
    int l = __lg(b - a++);
    return get(st[l][a], st[l][b - (1 << l) + 1]);
}
int dis(int a, int b){
    int lc = lca(a, b);
    return dep[a] + dep[b] - dep[lc] * 2;
}
void solve2(){
    read(n);
    G.clear();
    G.resize(n + 1);
    rep(i, 1, n - 1){
        int u, v;
        read(u), read(v);
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    dfs2(1, 0);
    rep(l, 1, 22)
        for(int i = 1 ; i + (1 << l) - 1 <= n ; i++)
            st[l][i] = get(st[l - 1][i], st[l - 1][i + (1 << l - 1)]);
    int m;
    read(m);
    rep(i, 1, m){
        int s, t, ox, oy, r;
        read(s), read(t), read(ox), read(oy), read(r);
        if(ox == 0 && oy == 0 && s != t)
            puts("0");
        else if(!ox || !oy)
            puts("1");
        else 
            printf("%d\n", dis(s, t) + 1);
    }
    return;
}
int root;
int flag[N];
void solve1(){
    read(n);
    G.clear();
    G.resize(n + 1);
    rep(i, 1, n - 1){
        int u, v;
        read(u), read(v);
        flag[u]++, flag[v]++;
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    rep(i, 1, n)
        if(flag[i] == n - 1){
            root = i;
            break;
        }
    int m;
    read(m);
    rep(i, 1, m){
        int s, t, ox, oy, r;
        read(s), read(t), read(ox), read(oy), read(r);
        vector<int> ans(4);
        if(r > 3){
            puts("0");
            continue;
        }
        if(s == t){
            puts(r == 1 ? "1" : "0");
            continue;
        }
        if(ox == 0 && oy == 0){
            if(s == root){
                ans[2]++;
            }
            else{
                if(t == root)
                    ans[2]++;
                else{
                    ans[3]++;
                }
            }
        }
        else if(ox == 1 && oy == 0 || ox == 0 && oy == 1){
            if(t == root){
                ans[1]++;
                ans[2]++;
            }
            else if(s == root){
                ans[1]++;
                ans[2]++;
            }
            else{
                ans[1]++;
                ans[2]++;
                ans[3]++;
            }
        }
        else{
            if(s == root || t == root){
                ans[1] += 2;
                ans[2] += 2;
            }
            else{
                ans[1] += 3;
                ans[2] += 4;
                ans[3] += 2;
            }
        }
        ans[2] += ans[1];
        ans[3] += ans[2];
        printf("%d\n", ans[r]);
    }
}
signed main(){
    #ifndef DEBUG
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    #endif 
    int c;
    read(c);
    if(c == 1)
        solve1();
    else 
        solve2();
    return 0;
}