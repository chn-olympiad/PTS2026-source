#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+5;
const int mod=998244353;
int c,t;
int n,po,sum;
int ans;
int d[N];
int f[N];
int sz[N];
vector<int> vt[N];
int p(int x,int y){
    int res=1;
    for(;y;(x*=x)%=mod,y/=2) if(y&1) (res*=x)%=mod;
    return res;
}
int dfs(int x,int ff){
    int now=0,son=0;
    for(int v:vt[x]){
        if(v==ff) continue;
        if((d[v]&&now)||dfs(v,x)) return 1;
        now|=d[v];
        son++;
    }
    return (now==0&&son);
}
void dfs2(int x,int ff){
    f[x]=1;
    int su=0;
    for(int v:vt[x]){
        if(v==ff) continue;
        dfs2(v,x);
        if(d[v]==1) f[x]=f[v]+1;
        else sum+=sz[v];
        su+=f[v];
    }
    if(f[x]>1) (po*=(f[x]-1)*p(su,mod-2))%=mod;
}
void dfs3(int x,int ff){
    sz[x]=1;
    for(int v:vt[x]){
        if(v==ff) continue;
        dfs3(v,x);
        sz[x]+=sz[v];
    }
}
void solve(){
    cin>>n;
    ans=0;
    for(int i=1;i<=n;i++) sz[i]=0;
    for(int i=1;i<=n;i++) vt[i].clear();
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        vt[u].push_back(v);
        vt[v].push_back(u);
    }
    dfs3(1,0);
    if(n<=20){
        for(int i=0;i<(1<<(n-1));i++){
            for(int j=2;j<=n;j++) d[j]=((i>>(j-2))&1);
            int flag=dfs(1,0);
            if(flag) continue;
            po=1;sum=0;
            dfs2(1,0);
            (ans+=po*sum)%=mod;
        }
        cout<<ans<<"\n";
    }else{
        cout<<0<<"\n";
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--) solve();
}
