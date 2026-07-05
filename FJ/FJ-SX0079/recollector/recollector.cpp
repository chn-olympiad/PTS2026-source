#include <bits/stdc++.h>
using namespace std;
const int N = 5e3 + 5;
const long long mod = 998244353;
int T,c;

int n,u,v;
int fa[N];
vector <int> mp[N],sons[N];
bool vis[N];
long long qpow(long long a,long long x){
    long long res = 1;
    while(x){
        if(x & 1) res = (res * a) % mod;
        a = (a * a) % mod,x >>= 1;
    }
    return res;
}
long long dfs(int x){
    vis[x] = true;
    long long len = 0,exp = 0;
    for(auto i : mp[x]){
        if(vis[i]) continue;
        long long now = dfs(i);
        sons[x].push_back(i),fa[i] = x;
    }
    
    exp %= mod;
    return exp;
}
void init(){
    for(int i = 1; i <= n; i++) mp[i].clear(),sons[i].clear();
    scanf("%d",&n);
    for(int i = 1; i < n; i++){
        scanf("%d%d",&u,&v);
        mp[u].push_back(v),mp[v].push_back(u);
    }
}
void work(){
    init();
    memset(vis,false,sizeof(vis));
    dfs(1);
    
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--) work();
    return 0;
}

// g++ /home/noilinux/FJ-SX0079/recollector/recollector.cpp -o /home/noilinux/FJ-SX0079/recollector/recollector -std=gnu++14 -O2 -static
// /home/noilinux/FJ-SX0079/recollector/recollector