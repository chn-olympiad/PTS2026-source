#include<bits/stdc++.h>
#define int long long
using namespace std;
constexpr int X=1e5+5,mod=998244353;

int C,T,N;
int len[X],p[X],E[X];
vector<int> G[X];

inline int fpow(int x,int p)
{
    int res=1;
    while(p){
        if(p&1) res=res*x%mod;
        p>>=1, x=x*x%mod;
    }
    return res;
}
inline int rev(int x)
{
    return fpow(x,mod-2);
}

inline void DFS1(int fa,int u)
{
    int sum=0;
    for(int v:G[u]){
        if(v==fa) continue;
        DFS1(u,v);
        sum=(sum+len[v])%mod;
    }
    int res=1,rsum=rev(sum);
    for(int v:G[u]){
        if(v==fa) continue;
        res=(res+len[v]*len[v]%mod*rsum%mod)%mod;
        p[v]=len[v]*rsum%mod;
    }
    len[u]=res;
}
inline void DFS2(int fa,int u)
{
    E[u]=((E[fa]+1-p[u])%mod+mod)%mod;
    for(int v:G[u]){
        if(v==fa) continue;
        DFS2(u,v);
    }
}

void solve()
{
    for(int i=1;i<=N;i++){
        G[i].clear();
        p[i]=len[i]=E[i]=0;
    }
    cin>>N;
    for(int i=1;i<N;i++){
        int u,v; cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    DFS1(0,1);
    for(int u:G[1]){
        DFS2(1,u);
    }
    int res=0;
    for(int i=1;i<=N;i++) res=(res+E[i])%mod;
    cout<<res<<'\n';
}

void DFS2()
{

}

void solve1()
{
    
}

signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin>>C>>T;
    while(T--) solve();


}
// g++ -std=gnu++14 -O2 -static recollector.cpp -o recollector