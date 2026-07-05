#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5005,mod = 998244353;
int c,t,n,ans,cnt,idx,h[N],siz[N];
pair<int,int> d[N]; // 表示选择第 i 个点概率
struct node{
    int to,next;
}e[N*2];
inline int read(){
    int x = 0;
    char c = getchar();
    while(c < '0' || c > '9') c = getchar();
    while(c >= '0' && c <= '9') x = (x << 1) + (x << 3) + (c ^ 48),c = getchar();
    return x;
}
inline void add(int u,int v){
    e[++cnt] = {v,h[u]};
    h[u] = cnt;
}
inline void sum(int &x1,int &x2,int y1,int y2){
    x1 = x1 * y2 + y1 * x2,x2 *= y2;
    int gcd = __gcd(x1,x2);
    x1 /= gcd,x2 /= gcd;
}
inline void mul(int &x1,int &x2,int y1,int y2){
    x1 *= y1,x2 *= y2;
    int gcd = __gcd(x1,x2);
    x1 /= gcd,x2 /= gcd;
}
int power(int a,int b){
    int r = 1;
    while(b){
        if(b & 1) r = r * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return r;
}
pair<int,int> dfs1(int u,int fa){ // 返回值为期望贡献
    d[u] = make_pair(1,1),siz[u] = 1; // 初始化
    pair<int,int> x = {0,1},sm = {0,1};
    vector<pair<int,int>> cd;
    vector<int> jd;
    for(int i = h[u];i;i = e[i].next){
        int v = e[i].to;
        if(v == fa) continue;
        auto f = dfs1(v,u);
        siz[u] += siz[v];
        sum(sm.first,sm.second,f.first,f.second);
        cd.push_back(f),jd.push_back(v);
    }
    for(int i = 0;i < cd.size();i++){
        int v = jd[i];
        d[v] = cd[i];
        mul(d[v].first,d[v].second,sm.second,sm.first);
        pair<int,int> cntx = cd[i];
        mul(cntx.first,cntx.second,d[v].first,d[v].second);
        sum(x.first,x.second,cntx.first,cntx.second);
    }
    sum(x.first,x.second,1,1);
    return x;
}
void dfs2(int u,int fa){
    for(int i = h[u];i;i = e[i].next){
        int v = e[i].to;
        if(v == fa) continue;
        ans = (ans + siz[v] * (d[v].second - d[v].first) % mod * power(d[v].second,mod - 2) % mod) % mod;
        dfs2(v,u);
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    c = read(),t = read();
    while(t--){
        n = read(),cnt = 0,ans = 0;
        memset(h,0,sizeof(h));
        memset(e,0,sizeof(e));
        for(int i = 1;i < n;i++){
            int u = read(),v = read();
            add(u,v),add(v,u);
        }
        dfs1(1,0),dfs2(1,0);
        cout << ans << "\n";
    }
}
