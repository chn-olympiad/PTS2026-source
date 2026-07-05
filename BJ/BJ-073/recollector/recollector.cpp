#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,s[5010],l[5010],sum[5010],ans[5010],all,mod=998244353;
vector<int>e[5010];
int qpow(int x,int y){
    if(y==0)return 1;
    else if(y%2)return qpow(x*x%mod,y/2)*x%mod;
    else return qpow(x*x%mod,y/2);
}
void dfs(int x,int fa){
    int maxx=0;
    s[x]=1,l[x]=1;
    sum[x]=0;
    for(int to:e[x]){
        if(to==fa)continue;
        dfs(to,x);
        s[x]+=s[to];
        sum[x]+=l[to];
        if(maxx<s[to])maxx=s[to],l[x]=l[to]+1;
    }
}
void dfs2(int x,int fa){
    if(x!=1)ans[x]=(ans[fa]+(sum[fa]-l[x])*qpow(sum[fa],mod-2)%mod)%mod;
    all=(all+ans[x])%mod;
    for(int to:e[x]){
        if(to==fa)continue;
        dfs2(to,x);
    }
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)e[i].clear();
    for(int i=1,x,y;i<n;i++){
        cin>>x>>y;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    dfs(1,0);
    all=0;
    dfs2(1,0);
    cout<<all<<'\n';
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--)solve();
    return 0;
}
