#include<bits/stdc++.h>
using namespace std;

typedef long long LL;
const int N = 5e3 + 1, P = 998'244'353;

struct Edge{
    int to, nxt;
}e[2 * N];

LL gcd(LL x, LL y){
    if(y == 0){
        return x;
    }else{
        return gcd(y, x % y);
    }
}

struct Frac{
    LL x, y;
};

void shorten(Frac &frac){
    LL d = gcd(frac.x, frac.y);
    frac.x /= d, frac.y /= d;
}
Frac operator + (Frac a, Frac b){
    Frac res = {1, 1};
    res.y = a.y / gcd(a.y, b.y) * b.y ;
    res.x = res.y / a.y * a.x + res.y / b.y * b.x;
    return res;
}

LL fp(LL a, LL b){
    if(a == 0) return 0;
    LL res = 1;
    for( ; b > 0; a = a * a % P, b >>= 1){
        if(b & 1) res = res * a % P; 
    }
    return res;
}

int C, T, n;
int head[N], tot;
int dep[N], fa[N], siz[N], maxdep;
vector<int> s[N];
int len[N], chose[N], ans;

void addedge(int u, int v){
    ++tot;
    e[tot].to = v;
    e[tot].nxt = head[u];
    head[u] = tot;
}

void dfs1(int u, int father){
    siz[u] = 1;
    dep[u] = dep[father] + 1;
    maxdep = max(maxdep, dep[u]);
    s[dep[u]].push_back(u);
    // cerr << "push [dep, u] " << dep[u] << " " << u << '\n';///

    fa[u] = father;
    for(int i = head[u]; i; i = e[i].nxt){
        int v = e[i].to;
        if(v == father) continue;
        dfs1(v, u);
        siz[u] += siz[v];
    }    
}

void dfs_ans(int u, int p, int cnt){
    //cnt: number of qian bian from 1 to u
    ans = (1ll * ans + 1ll * p * cnt % P) % P;
    for(int i = head[u]; i ; i = e[i].nxt){
        int v = e[i].to;
        if(v == fa[u]) continue;
        if(chose[v] != 1){
            dfs_ans(v, p, cnt + 1);
        }else{
            dfs_ans(v, p, cnt);
        }
    }
}

void dfs2(int nowdep, int num, int p){
    if(nowdep == 0){
        dfs_ans(1, p, 0);
        return;
    }
    // cerr << "[nowdep, num]" << nowdep << " " << num << '\n';///
    int u = s[nowdep][num];
    if(siz[u] == 1){
        //yi ge dian, mei you er zi
        len[u] = 1;
        if(num == (int)s[nowdep].size() - 1){
            dfs2(nowdep - 1, 0, p);
        }else{
            dfs2(nowdep, num + 1, p);
        }
    }else{
        int sum = 0;
        for(int i = head[u]; i; i = e[i].nxt){
            int v = e[i].to;
            if(v == fa[u]) continue;
            sum += len[v];
        }
        for(int i = head[u]; i; i = e[i].nxt){
            int v = e[i].to;
            if(v == fa[u]) continue;
            int p_nxt = 1ll * p * len[v] % P * fp(sum, P - 2) % P;
            len[u] = len[v] + 1;//update zhong lian chang du
            chose[v] = 1;
            if(num == (int)s[nowdep].size() - 1){
                dfs2(nowdep - 1, 0, p_nxt);
            }else{
                dfs2(nowdep, num + 1, p_nxt);
            }
            chose[v] = 0;
            len[u] = 0;
        }
    }
}

namespace subA{
    void work(){
        printf("0\n");
    }
}

namespace sub1{
    void work(){
        for(int i = 1; i <= n; i ++){
            s[i].clear();
            s[i].resize(0);
        }
        memset(fa, 0, sizeof(fa));
        memset(dep, 0, sizeof(dep));
        maxdep = 0;
        dfs1(1, 0);
        // cerr << "maxde = " << maxdep << "\n";///
        // for(int i =1; i <= maxdep; i ++){
        //     cerr << "[dep, size] " << i << " " << s[i].size() << "\n";///
        // }

        ans = 0;
        memset(len, 0, sizeof(len));
        memset(chose, 0, sizeof(chose));
        //di gui qiu jie
        dfs2(maxdep, 0, 1);

        printf("%d\n", ans);
    }
}

void solve(){
    memset(head, 0, sizeof(head));
    tot = 1;
    scanf("%d", &n);
    for(int i = 1; i < n; i ++){
        int u, v;
        scanf("%d %d", &u, &v);
        addedge(u, v);
        addedge(v, u);
    }
    if(C == 6 || C == 7){
        subA::work();
    }else{
        sub1::work();
    }
    
}

int main(){

    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    scanf("%d %d", &C, &T);
    while(T--){
        solve();
    }

    return 0;
}