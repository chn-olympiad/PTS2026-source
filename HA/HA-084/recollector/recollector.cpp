#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005,mods=998244353;
int pows(int a,int b){
    if(b==0)return 1;
    int res=pows(a,b>>1);
    res=res*res%mods;
    if(b&1)res=res*a%mods;
    return res;
}
int id,t,n,zd[N],sz[N],f[N][N],dy[N],dp[N][N],tmp[N],h[N],mk[N],res,ny[N];
vector<int>p[N];
void dfs(int x){
    mk[x]=1;sz[x]=zd[x]=1;
    int sm=0;
    dp[x][0]=1;
    for(auto c:p[x]){
        if(mk[c])continue;
        dfs(c);
        sz[x]+=sz[c];
        zd[x]=max(zd[x],zd[c]+1);
        memset(tmp,0,sizeof(tmp));
        for(int i=0;i<=sm;i++){
            for(int j=0;j<=zd[c];j++){
                tmp[i+j]+=dp[x][i]*f[c][j]%mods;
            }
        }
        sm+=zd[c];
        for(int i=0;i<=sm;i++)dp[x][i]=tmp[i]%mods;
    }
    if(sz[x]==1){
        f[x][1]=1;
        mk[x]=0;
        return;
    }
    for(auto c:p[x]){
        if(mk[c])continue;
        memcpy(tmp,dp[x],sizeof(tmp));
        memset(h,0,sizeof(h));
        int inv=pows(f[c][zd[c]],mods-2);
        for(int i=sm;i>=zd[c];i--){
            int ml=tmp[i]*inv%mods;
            h[i-zd[c]]=ml;
            for(int j=zd[c];j>=0;j--){
                (tmp[i-zd[c]+j]-=ml*f[c][j]%mods)%=mods;
            }
        }
        // cout<<x<<"-"<<c<<endl;
        // for(int i=0;i<=sm-zd[c];i++)cout<<h[i]<<" ";
        // cout<<endl;
        for(int i=0;i<=sm-zd[c];i++){
            for(int j=0;j<=zd[c];j++){
                f[x][j+1]+=h[i]*f[c][j]%mods*ny[i+j]%mods*j%mods;
                res+=sz[c]*h[i]%mods*f[c][j]%mods*ny[i+j]%mods*i%mods;
            }
        }
    }
    for(int i=0;i<=zd[x];i++)f[x][i]%=mods;
    mk[x]=0;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>id>>t;
    while(t--){
        res=0;
        memset(dp,0,sizeof(dp));
        memset(f,0,sizeof(f));
        cin>>n;
        for(int i=1;i<=n;i++)ny[i]=pows(i,mods-2);
        for(int i=1;i<=n;i++)p[i].clear();
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            p[x].push_back(y);
            p[y].push_back(x);
        }
        dfs(1);
        cout<<(res%mods+mods)%mods<<"\n";
    }
    cerr<<clock()*1.0/CLOCKS_PER_SEC<<endl;
}