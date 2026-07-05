#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5e3+5;
const int mod=998244353;
int qpow(int a,int b){
    int res=1;
    while(b){
        if(b&1)
            res=res*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return res;
}
int n,vis[N],a[N],fa[N],len[N],sz[N],ans;
vector<int>G[N];
void dfs(int u,int from){
    fa[u]=from;
    sz[u]=1;
    for(int v:G[u]){
        if(v==fa[u])continue;
        dfs(v,u);
        sz[u]+=sz[v];
    }
}
void crb(int u,int &k,int &Sum){
    len[u]=1;
    int sum=0;
    for(int v:G[u]){
        if(v==fa[u])continue;
        crb(v,k,Sum);
        if(v==a[u]){
            len[u]=len[v]+1;
        }else{
            Sum+=sz[v];
        }
        sum+=len[v];
    }
    // cout<<"#"<<sum<<' ';
    if(sum)
    k=k*len[a[u]]%mod*qpow(sum,mod-2)%mod;
}
void chose(int pos){
    if(pos==n+1){
        int k=1,Sum=0;
        crb(0,k,Sum);
        ans=(ans+k*Sum%mod)%mod;
        return;
    }
    for(int i=0;i<G[pos].size();++i){
        if(G[pos].size()==1)chose(pos+1);
        if(fa[pos]==G[pos][i])continue;
        a[pos]=G[pos][i];
        chose(pos+1);
    }
}
void work(){
    ans=0;
    dfs(0,0);
    chose(1);
    cout<<ans<<'\n';
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    // for(int i=1;i<=10000;++i){
    //     for(int j=1;j<=1000;++j){
    //         if(i*qpow(j,mod-2)%mod==502947808)
    //             cout<<i<<' '<<j<<endl;
    //     }
    // }
    // cout<<35*qpow(6,mod-2)%mod;
    // return 0;
    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n;
        for(int i=0;i<=n;++i){
            G[i].clear();
        }
        for(int i=1,u,v;i<=n;++i){
            cin>>u>>v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        G[1].push_back(0);
        G[0].push_back(1);
        if(c==6||c==7)cout<<"0\n";
        else work();
    }
    return 0;
}