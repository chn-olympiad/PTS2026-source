#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int c,T,n;
vector<int>v[5010],t[5010];
int dp[5010][5010];
int g[5010][5010],h[5010][5010],f[5010],ans[5010],inv[100010],d[100010],sz[5010],l[100010],r[100010];
int qp(int a,int b){
    int ans=1;
    while(b){
        if(b&1)ans=ans*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return ans;
}
void gt(int sx,int f){
    for(auto y:t[sx]){
        if(y==f)continue;
        v[sx].push_back(y);
        gt(y,sx);
    }
}
void dfs(int sx){
    sz[sx]=1;
    if(v[sx].size()==0){
        dp[sx][1]=1;return ;
    }
    for(int x=0;x<v[sx].size();x++){
        int y=v[sx][x];
        dfs(y);
        sz[sx]=max(sz[sx],sz[y]+1);
    }
    for(int x=0;x<=v[sx].size();x++){
        for(int y=0;y<=n;y++){
            g[x][y]=h[x][y]=0;
        }
    }
    l[0]=r[v[sx].size()]=1;
    for(int x=0;x<v[sx].size();x++){
        int y=v[sx][x];
        int sum;
        if(x==0)sum=1;
        else sum=l[x-1];
        for(int z=0;z<=sum;z++){
            for(int k=1;k<=sz[y];k++){
                if(x>0){
                    (g[x][z+k]+=g[x-1][z]*dp[y][k]%mod)%=mod;
                }
                else if(z==0){
                    g[x][z+k]=dp[y][k];
                }
            }
        }
        if(x==0)l[x]=sz[y]+1;
        else l[x]=l[x-1]+sz[y];
    }
    h[v[sx].size()][0]=1;
    for(int x=v[sx].size()-1;x>=0;x--){
        int y=v[sx][x];
        for(int z=0;z<=r[x+1];z++){
            for(int k=1;k<=sz[y];k++){
                h[x][z+k]+=h[x+1][z]*dp[y][k]%mod;
                if(h[x][z+k]>=mod)h[x][z+k]-=mod;
            }
        }
        r[x]=r[x+1]+sz[y];
    }
    for(int x=0;x<v[sx].size();x++){
        int sy=v[sx][x];
        if(x==0){
            for(int z=1;z<=sz[sy];z++){
                int tot=0;
                for(int y=0;y<=r[x+1];y++){
                    tot+=inv[y+z]%mod*h[x+1][y]%mod;
                    if(tot>=mod)tot-=mod;
                }
                dp[sx][z+1]+=tot*z%mod*dp[sy][z]%mod;
                f[sy]+=tot*z%mod*dp[sy][z]%mod;
                if(dp[sx][z+1]>=mod)dp[sx][z+1]-=mod;
                if(f[sy]>=mod)f[sy]-=mod;
            }
        }
        else{
            for(int y=0;y<=n;y++)d[y]=0;
            for(int y=0;y<=r[x+1];y++){
                for(int z=0;z<=l[x-1];z++){
                    d[y+z]+=h[x+1][y]*g[x-1][z]%mod;
                    if(d[y+z]>=mod)d[y+z]-=mod;
                }
            }
            for(int k=1;k<=sz[sy];k++){
                int tot=0;
                for(int s=0;s<=l[x-1]+r[x+1];s++){
                    tot+=inv[s+k]*d[s]%mod;
                }
                tot%=mod;
                dp[sx][k+1]+=tot*k%mod*dp[sy][k]%mod;
                f[sy]+=tot*k%mod*dp[sy][k]%mod;
                if(dp[sx][k+1]>=mod)dp[sx][k+1]-=mod;
                if(f[sy]>=mod)f[sy]-=mod;
            }
        }
    }
}
int ot;
void gtans(int sx,int fa){
    if(sx!=1){
        ans[sx]=ans[fa]*f[sx]+(ans[fa]+1)*(1-f[sx]);
        ans[sx]=(ans[sx]%mod+mod)%mod;
        ot=(ot+ans[sx])%mod;
    }
    for(auto y:v[sx]){
        gtans(y,sx);
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[0]=1;
    for(int x=1;x<=100000;x++)inv[x]=qp(x,mod-2);
    cin>>c>>T;
    while(T--){
        cin>>n;
        for(int x=1;x<=n;x++)v[x].clear(),t[x].clear();
        for(int x=1;x<n;x++){
            int u,w;
            cin>>u>>w;
            t[w].push_back(u);
            t[u].push_back(w);
        }
        ot=0;
        for(int x=0;x<=n;x++){
            f[x]=ans[x]=0;
            for(int y=0;y<=n;y++){
                dp[x][y]=0;
            }
        }
        gt(1,0);
        dfs(1);
        gtans(1,0);
        cout<<ot<<'\n';
    }
}
/*
11:12 tongguodayangli

0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4
*/