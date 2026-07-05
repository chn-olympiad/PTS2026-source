#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5005;
const int mod = 998244353;
int to[N << 1],nxt[N << 1],h[N],cnt = 0;
int n,ans,si[N],f[N],p[N][N],d[N][N],l[N],dep[N];
int M(int x){return x % mod;}
void add(int u , int v){
    to[++ cnt] = v;
    nxt[cnt] = h[u];
    h[u] = cnt;
}
int qpow(int x){
    int a = 1,b = x;
    for(int i = mod - 2;i;i = i >> 1){
        if(i & 1)a = M(a * b);
        b = M(b * b);
    }
    return a;
}
void dfs2(int x , int fa , int s , int w){
    if(!h[x]){
        p[x][dep[x] - dep[w]] = M(p[x][dep[x] - dep[w] + 1] + s);
    }
    for(int i = h[x];i;i = nxt[i]){
        if(to[i] == fa)continue;
        dfs2(to[i] , x , M(s * l[to[i]]) , w);
    }
}
void dfs(int x , int fa){
    for(int i = h[x];i;i = nxt[i]){
        int t = to[i];
        if(t == fa)continue;
        dep[t] = dep[x] + 1;
        dfs(t , x);
    }
    dfs2(x , 0 , 1 , x);
    for(int i = h[x];i;i = nxt[i]){
        int t = to[i];
        if(t == fa)continue;
        
    }
    vector<int> v;
    stack<int> in;
    for(int i = 1;i <= n;i ++)f[i] = 0;
    for(int i = h[x];i;i = nxt[i]){
        int t = to[i],sum = 0;
        if(t == fa)continue;
        in.push(t);
        for(int j = 0;j <= n;j ++)d[t][j] = f[j];
        for(int j = 0;j <= n;j ++){
            if(p[t][j])v.push_back(j);
        }
        for(int j = 0;j <= n;j ++){
            f[j] = 0;
            for(int s = 0;s < v.size();s ++){
                int k = v[s];
                if(k <= j)f[j] = M(f[j] + M(f[j - k] * p[t][k]));
            }
        }
        v.clear();
    }
    for(int i = 1;i <= n;i ++)f[i] = 0;
    while(!in.empty()){
        int u = in.top();
        in.pop();
        for(int j = 0;j <= n;j ++){
            if(p[u][j])v.push_back(j);
        }
        for(int j = 0;j <= n;j ++){
            f[j] = 0;
            for(int s = 0;s < v.size();s ++){
                int k = v[s];
                if(k <= j)f[j] = M(f[j] + M(f[j - k] * p[u][k]));
            }
        }
        for(int j = 0;j <= n;j ++){
            l[u] = M(l[u] + M(j * ))
        }
    }
}
void dfs3(int x , int fa){
    si[x] = 1;
    for(int i = h[x];i;i = nxt[i]){
        int t = to[i];
        if(t == fa)continue;
        dfs3(t , x);
        si[x] += si[t];
    }
    for(int i = h[x];i;i = nxt[i]){
        int t = to[i];
        if(t == fa)continue;
        ans = M(ans + M(si[t] * M(1 - l[t])));
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int c,t;
    cin >> c >> t;
    while(t --){
        cin >> n;
        for(int i = 1;i < n;i ++){
            int u,v;
            cin >> u >> v;
            add(u , v);
            add(v , u);
        }
        dfs(1 , 0);
        dfs3(1 , 0);
        cout << ans << "\n";
        ans = 0;cnt = 0;
        for(int i = 1;i <= n;i ++){
            h[i] = si[i] = 0;
            for(int j = 1;j <= n;j ++)p[i][j] = 0;
        }
    }
    return 0;
}