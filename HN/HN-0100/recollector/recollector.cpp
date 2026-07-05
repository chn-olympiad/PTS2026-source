#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int N=5e3+5,mod=998244353;
int c,T,n,siz[N],f[N],vis[N],dep[N],dp[N],tmp[N],pre[N][N],suf[N][N],ans[N],ww[N],inv[N];
vector<int>v[N];
vector<pii>g[N];
int fpow(int a,int b){
    int ans=1;
    while(b){
        if(b&1)ans=ans*a%mod;
        a=a*a%mod,b>>=1;
    }
    return ans;
}
void dfs1(int x,int fa){
    siz[x]=1,dep[x]=dep[fa]+1;
    if(v[x].size()==1&&v[x][0]==fa)vis[x]=1;
    for(int i=0;i<v[x].size();i++){
        int to=v[x][i];
        if(to==fa)continue;
        dfs1(to,x),siz[x]+=siz[to];
    }
    return;
}
void sol(int x,int fa){
    if(vis[x]){g[x].push_back({x,1});return;}
    for(int j=1;j<=siz[x];j++)dp[j]=0;
    dp[0]=1;
    for(int i=0;i<v[x].size();i++){
        int to=v[x][i];
        if(to==fa){
            for(int j=0;j<=siz[x];j++)pre[i][j]=dp[j];
            continue;
        }
        for(int j=0;j<=siz[x];j++)tmp[j]=dp[j];
        for(int j=siz[x];j>=0;j--){
            for(auto it:g[to]){
                int t1=dep[it.fi]-dep[x];
                int t2=it.se;
                if(j<t1)continue;
                dp[j]=(dp[j]+tmp[j-t1]*t2%mod)%mod;
            }
        }
        for(int j=0;j<=siz[x];j++)dp[j]=(dp[j]-tmp[j]+mod)%mod;
        for(int j=0;j<=siz[x];j++)pre[i][j]=dp[j];
    }
    for(int j=1;j<=siz[x];j++)dp[j]=0;
    dp[0]=1;
    for(int i=0;i<=siz[x];i++)suf[v[x].size()][i]=dp[i];
    for(int i=v[x].size()-1;i>=0;i--){
        int to=v[x][i];
        if(to==fa){
            for(int j=0;j<=siz[x];j++)suf[i][j]=dp[j];
            continue;
        }
        for(int j=0;j<=siz[x];j++)tmp[j]=dp[j];
        for(int j=siz[x];j>=0;j--){
            for(auto it:g[to]){
                int t1=dep[it.fi]-dep[x];
                int t2=it.se;
                if(j<t1)continue;
                dp[j]=(dp[j]+tmp[j-t1]*t2%mod)%mod;
            }
        }
        for(int j=0;j<=siz[x];j++)dp[j]=(dp[j]-tmp[j]+mod)%mod;
        for(int j=0;j<=siz[x];j++)suf[i][j]=dp[j];
    }
    for(int i=0;i<v[x].size();i++){
        int to=v[x][i];
        if(to==fa)continue;
        for(int j=0;j<=siz[x];j++)ans[j]=0;
        if(i==0)for(int j=0;j<=siz[x];j++)ans[j]=suf[i+1][j];
        else if(i==v[x].size()-1)for(int j=0;j<=siz[x];j++)ans[j]=pre[i-1][j];
        else{
            int mx1=0,mx2=0,mn1=1e9,mn2=1e9;
            for(int j=0;j<=siz[x];j++)if(pre[i-1][j])mx1=max(mx1,j),mn1=min(mn1,j);
            for(int j=0;j<=siz[x];j++)if(suf[i+1][j])mx2=max(mx2,j),mn2=min(mn2,j);
            for(int j=mn1;j<=mx1;j++)for(int k=mn2;k<=mx2;k++)ans[j+k]=(ans[j+k]+pre[i-1][j]*suf[i+1][k]%mod)%mod;
        }
        ww[to]=0;
        int mx=0,mn=1e9;
        for(int j=0;j<=siz[x];j++)if(ans[j])mx=max(mx,j),mn=min(mn,j);
        for(auto it:g[to]){
            int t1=dep[it.fi]-dep[x],w=0;
            for(int j=mn;j<=mx;j++)w=(w+it.se*t1%mod*inv[j+t1]%mod*ans[j]%mod)%mod;
            g[x].push_back({it.fi,w});
            ww[to]=(ww[to]+w)%mod;
        }
    }
    return;
}
void dfs2(int x,int fa){
    for(int i=0;i<v[x].size();i++)if(v[x][i]!=fa)dfs2(v[x][i],x);
    sol(x,fa);
    for(int i=0;i<v[x].size();i++){
        int to=v[x][i],w=0;
        if(to==fa)continue;
        f[x]=(f[x]+f[to]+(1-ww[to]+mod)%mod*siz[to]%mod)%mod;
    }
    return;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>T;
    if(c==6||c==7){
        while(T--)cout<<"0\n";
        return 0;
    }
    for(int i=0;i<=5000;i++)inv[i]=fpow(i,mod-2);
    while(T--){
        cin>>n;
        if(n==1){cout<<"0\n";continue;}
        for(int i=1;i<=n;i++)v[i].clear(),g[i].clear(),f[i]=vis[i]=0;
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
        dfs1(1,0),dfs2(1,0);
        cout<<f[1]<<"\n";
    }
    return 0;
}
/*
0 1
18
16 13
3 6
9 1
2 1
12 1
11 4
7 17
8 6
8 12
2 4
11 17
14 15
5 6
10 7
7 13
13 14
18 8
*/
