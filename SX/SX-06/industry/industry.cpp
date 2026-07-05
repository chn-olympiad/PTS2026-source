#include <bits/stdc++.h>
using namespace std;
typedef long long LL;

constexpr int N = 1e5 + 5;

int read(){
	int x = 0, f = 1; char c = getchar_unlocked();
	while(c < '0' || c > '9'){if(c == '-') f = -1; c = getchar_unlocked();}
	while(c >= '0' && c <= '9'){x = (x << 1) + (x << 3) + (c ^ 48); c = getchar_unlocked();}
	return x * f;
}

int n, in[N], mx, T;

namespace sub1{
    void _main(){
        int s = read(), t = read(), oa = read(), ob = read(), r = read();
        if(r < 1) return puts("0"), void();
        if(s == t) oa = ob = 0;
        if(!oa && !ob){
            if(r >= 3) puts("1");
            else if(r == 2){
                if(s == mx || t == mx) puts("1");
                else puts("0");
            }
            else{
                if(s != t) puts("0");
                else puts("1");
            }
        }
        else if(oa && ob){
            if(s == mx || t == mx){
                if(r >= 2) puts("4");
                else puts("2");
            }
            else{
                if(r >= 3) puts("9");
                else if(r == 2) puts("7");
                else puts("3");
            }
        }
        else{
            if(r >= 3){
                if(s == mx || t == mx) puts("2");
                else puts("3");
            }
            else if(r == 2) puts("2");
            else puts("1");
        }
    }
}

int hd[N], cnt, fa[N], tot, dfn[N], ver[N], len[N], top[N], son[N], siz[N], dep[N];
struct{int to, nxt;}edge[N << 1];
void add(int u, int v){
    cnt++;
    edge[cnt].to = v;
    edge[cnt].nxt = hd[u];
    hd[u] = cnt;
}
void dfs_build(int u){
    siz[u] = 1;
    for(int i = hd[u]; i; i = edge[i].nxt){
        const int v = edge[i].to;
        if(fa[u] == v) continue;
        fa[v] = u;
        dep[v] = dep[u] + 1;
        dfs_build(v);
        siz[u] += siz[v];
        if(siz[v] > siz[son[u]]) son[u] = v;
    }
}
void dfs_top(int u){
    dfn[++tot] = u;
    ver[u] = tot;
    if(son[u]){
        top[son[u]] = top[u];
        len[son[u]] = len[u] + 1;
        dfs_top(son[u]);
    }
    for(int i = hd[u]; i; i = edge[i].nxt){
        const int v = edge[i].to;
        if(fa[u] == v || v == son[u]) continue;
        top[v] = v;
        dfs_top(v);
    }
}
int calc(int u, int v){
    int sum = 0;
    while(top[u] != top[v]){
        if(dep[top[u]] < dep[top[v]]) swap(u, v);
        sum += len[u] + 1;
        u = fa[top[u]];
    }
    if(dep[u] < dep[v]) swap(u, v);
    sum += ver[u] - ver[v];
    return sum + 1;
}

int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    T = read(); n = read();
    if(T == 1){
        for(int i = 1; i < n; i++){
            in[read()]++;
            in[read()]++;
        }
        for(int i = 1; i <= n; i++)
            if(in[i] > in[mx]) mx = i;
        T = read();
        while(T--) sub1::_main();
    }
    else if(T == 2){
        for(int i = 1, u, v; i < n; i++){
            u = read(), v = read();
            add(u, v), add(v, u);
        }
        dfs_build(1);
        dfs_top(1);
        T = read();
        while(T--){
            int s = read(), t = read(), oa = read(), ob = read(), r = read();
            if(!oa && !ob){
                if(s == t) puts("1");
                else puts("0");
            }
            else if(oa && ob) printf("%d\n", calc(s, t));
            else puts("1");
        }
    }
	return 0;
}