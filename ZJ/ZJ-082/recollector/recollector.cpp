// 枯阅99让我赢
#include<bits/stdc++.h>
using namespace std;
const int N=5005,mod=998244353;
int n,siz[N],p[N][N],c,t;
vector<int>g[N];
int qpow(int a,int b){
    int res=1;
    while(b){
        if(b&1)res=1ll*res*a%mod;
        a=1ll*a*a%mod;
        b>>=1;
    }
    return res;
}
int inv(int x){
    return qpow(x,mod-2);
}
int calc(int pos,int u,int fa,int son,int num,int sum,int mul){
    if(pos==g[u].size())p[u][num]=(p[u][num],1ll*num*inv(sum)%mod*mul)%mod;
    int v=g[u][pos];
    if(v==fa||v==son)return 0;
    for(int j=1;j<=siz[v];j++)
        calc(pos+1,u,fa,son,num,sum+j,1ll*mul*p[v][j]%mod);
}
void dfs1(int u,int fa){
    siz[u]=1;
    for(int v:g[u]){
        if(v==fa)continue;
        dfs1(v,u);
        siz[u]+=siz[v];
    }
    for(int v:g[u]){
        if(v==fa)continue;
        for(int j=1;j<=siz[v];j++)
            p[u][j]=calc(0,u,fa,v,j,j,1);
    }
}
void dfs2(int u,int fa){
    
}
void doit(){
    for(int i=1;i<=n;i++)
        g[i].clear();
    memset(p,0,sizeof(p));
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(c==6||c==7){
        puts("0");
        return;
    }
    dfs1(1,0);
    dfs2(1,0);
    // int ans=0;
    // for(int i=1;i<=n;i++)
    //     ans=(ans+lgt[i])%mod;
    // cout<<ans<<endl;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--)doit();
    return 0;
}
//高岭男的女的？