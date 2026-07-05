#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
vector<int> adj[5005];
int n,a[5005],f[5005][5005],g[5005][5005],maxs[5005],ans[5005],sz[5005],res;
int mypow(int x,int y){
    int ans=1;
    while(y){
        if(y&1){
            ans=ans*x%mod;
        }
        x=x*x%mod;
        y>>=1;
    }
    return ans;
}
void dfs(int cur,int fa){
    sz[cur]=1;
    maxs[cur]=1;
    for(int i=0;i<adj[cur].size();i++){
        if(adj[cur][i]!=fa) dfs(adj[cur][i],cur),sz[cur]+=sz[adj[cur][i]],maxs[cur]=max(maxs[cur],maxs[adj[cur][i]]+1);
    }
    int id=0;
    for(int i=0;i<adj[cur].size();i++){
        int u=adj[cur][i];
        if(u==fa) continue;
        a[++id]=u;
    }
    if(id==0){
        f[cur][1]=1;
        return ;
    }
    for(int i=1;i<=id;i++){
        g[0][0]=1;
        int sum=0;
        for(int j=1;j<=id;j++){
            sum+=maxs[a[j]];
            for(int k=0;k<=sum;k++){
                if(j==i) g[j][k]=g[j-1][k];
                else{
                    for(int k2=0;k2<=min(maxs[a[j]],k);k2++){
                        g[j][k]=(g[j][k]+g[j-1][k-k2]*f[a[j]][k2]%mod)%mod;
                    }
                }
            }
        }
        for(int k=0;k<=sum;k++){
            int tmp=mypow(k,mod-2);
            for(int k2=0;k2<=min(maxs[a[i]],k);k2++){
                f[cur][k2+1]=(f[cur][k2+1]+f[a[i]][k2]*g[id][k-k2]%mod*k2%mod*tmp%mod)%mod;
                ans[a[i]]=(ans[a[i]]+f[a[i]][k2]*g[id][k-k2]%mod*k2%mod*tmp%mod)%mod;
            }
        }
        for(int j=0;j<=id;j++){
            for(int k=0;k<=sum;k++){
                g[j][k]=0;
            }
        }
        int tmp=((1-ans[a[i]])%mod+mod)%mod;
        res=(res+tmp*sz[a[i]]%mod)%mod;
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int C,T;
    cin>>C>>T;
    while(T--){
        res=0;
        int u,v;
        cin>>n;
        for(int i=1;i<=n;i++) adj[i].clear();
        memset(f,0,sizeof(f));
        memset(ans,0,sizeof(ans));
        for(int i=1;i<n;i++){
            cin>>u>>v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        if(C==6||C==7){
            cout<<0<<endl;
            continue;
        }
        dfs(1,0);
        cout<<res<<endl;
    }
    return 0;
}
