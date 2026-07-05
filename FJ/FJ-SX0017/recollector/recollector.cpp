#include<bits/stdc++.h>
#define LL long long
using namespace std;
inline int read(){
    int x = 0, ff = 1;
    char c = getchar();
    while(!isdigit(c) && c != '-') c = getchar();
    if(c == '-') c = getchar(), ff = -1;
    while(isdigit(c)) x = x * 10 + c - '0', c = getchar();
    return x * ff;
}
const int N = 5100, mod = 998244353;
int n, siz[N], ans;
LL  inv[N];
struct node{
    int f[N];
    bool flg[N];
    vector<int> pos;
    void clear(){
        for(int i = 0; i <= n; ++i)
            f[i] = 0, flg[i] = 0;
        pos.clear();
    }
}f[N], g[N], h[N], s[N];
vector<int> leaf[N], ver[N];
LL ksm(LL x, int y){
    LL res = 1;
    for(; y; y >>= 1){
        if(y & 1) res = res * x % mod;
        x = x * x % mod;
    }
    return res;
}
void add(int& x, LL y) {x = (x + y) % mod;}
void ciallo(){
    ans = 0;
    for(int i = 0; i <= n; ++i){
        ver[i].clear();
        leaf[i].clear();
        f[i].clear(), g[i].clear(), h[i].clear(), s[i].clear();
        inv[i] = ksm(i, mod - 2);
    }
    inv[0] = 1;
    g[0].f[0] = 1;
    g[0].flg[0] = 1;
    g[0].pos.push_back(0);
    h[0].f[0] = 1;
    h[0].flg[0] = 1;
    h[0].pos.push_back(0);
}
void solve(int x, int fa){
    siz[x] = 1;
    for(int& y : ver[x]){
        if(y == fa){
            swap(y, ver[x][ver[x].size() - 1]);
            ver[x].pop_back();
            break;
        }
    }
    if(ver[x].empty()){
        f[x].f[1] = 1;
        f[x].flg[1] = 1;
        f[x].pos.push_back(1);
        // for(int i : f[x].pos)
        //     printf("f[%d][%d] = %d\n", x, i, f[x].f[i]);
        return ;
    }
    int z = 0;
    for(int y : ver[x]){
        solve(y, x);
        for(int i : g[z].pos)
            for(int j : f[y].pos){
                if(!g[y].flg[i + j]) g[y].pos.push_back(i + j);
                g[y].flg[i + j] = 1;
                add(g[y].f[i + j], g[z].f[i] * 1ll * f[y].f[j]);
            }
        // for(int i : g[y].pos)
        //     printf("g[%d][%d] = %d\n", y, i, g[y].f[i]);
        siz[x] += siz[y];
        z = y;
    }
    z = 0;
    for(int i = (int)ver[x].size() - 1; i >= 0; --i){
        int y = ver[x][i];
        for(int i : h[z].pos)
            for(int j : f[y].pos){
                if(!h[y].flg[i + j]) h[y].pos.push_back(i + j);
                h[y].flg[i + j] = 1;
                add(h[y].f[i + j], h[z].f[i] * 1ll * f[y].f[j]);
            }
        z = y;
    }
    for(int i = 0; i < (int)ver[x].size(); ++i){
        int y = ver[x][i], l = (i == 0 ? 0 : ver[x][i - 1]), r = (i + 1 == (int)ver[x].size() ? 0 : ver[x][i + 1]);
        for(int i : g[l].pos)
            for(int j : h[r].pos){
                if(!s[y].flg[i + j]) s[y].pos.push_back(i + j);
                s[y].flg[i + j] = 1;
                add(s[y].f[i + j], g[l].f[i] * 1ll * h[r].f[j]);
            }
        for(int i : f[y].pos){
            for(int j : s[y].pos){
                if(!f[x].flg[i + 1]) f[x].pos.push_back(i + 1);
                f[x].flg[i + 1] = 1;
                add(f[x].f[i + 1], f[y].f[i] * 1ll * s[y].f[j] % mod * i % mod * inv[i + j]);
                add(ans, f[y].f[i] * 1ll * s[y].f[j] % mod * j % mod * inv[i + j] % mod * siz[y]);
            }
        }
    }
    // for(int i : f[x].pos)
    //     printf("f[%d][%d] = %d\n", x, i, f[x].f[i]);
}
int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int caseidd = read(), casecnt = read();
    while(casecnt --){
        n = read();
        ciallo();
        for(int i = 1; i < n; ++i){
            int x = read(), y = read();
            ver[x].push_back(y);
            ver[y].push_back(x);
        }
        solve(1, 0);
        cout << ans << '\n';
    }
    return 0;
}
/*
g++ recollector.cpp -o recollector -O2 -std=c++14 -Wall -Wextra  &&  ./recollector
*/
