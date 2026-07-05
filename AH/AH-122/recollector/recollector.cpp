#include<bits/stdc++.h>
#include<bits/extc++.h>
#define int long long 
using namespace std;
using namespace __gnu_cxx;
const int mod= 998244353;
int exgcd(int a,int b,int &x,int &y){
    if(b==0){
        x=1;
        y=0;
        return a;
    }
    int gcd,xx,yy;
    gcd=exgcd(b,a%b,xx,yy);
    x=yy;
    y=(xx-(a/b)*yy);
    return gcd;
}
const int N=5e3+5;
int cnt;
int to[N];
int dfsn[N];
int siz[N];
int hs[N];
int hlen[N];
int dep[N];
int allen[N];
int ff[N];
vector<int>g[N];
void dfs1(int u,int fa){
    siz[u]=1;
    for(int v:g[u]){
        if(v==fa)continue;
        dep[v]=dep[u]+1;
        ff[v]=u;
        dfs1(v,u);
        siz[u]+=siz[v];
        if(siz[hs[u]]<siz[v])hs[u]=v;
    }    
}
void dfs2(int u,int top,int fa){
    dfsn[u]=++cnt;
    to[u]=top;
    hlen[u]=1;
  //  allen[u]=1;
    if(!hs[u])return;
    dfs2(hs[u],top,u);
    allen[u]+=hlen[hs[u]];
    for(int v:g[u]){
        if(v==fa||v==hs[u])continue;
        dfs2(v,v,u);
        allen[u]+=hlen[v];
    }
}
int n;
int ny(int a){
    int x,y;
    exgcd(a,mod,x,y);
    return (x%mod+mod)%mod;
}
int dfs3(int u,int fa){
    if(siz[u]==1){
        return 0;
    }
    int ans=0;
    hlen[u]=1;
    allen[u]=0;
    for(int v:g[u]){
        if(v==fa)continue;
        int k=dfs3(v,u);
        allen[u]+=hlen[v];
        allen[u]%=mod;
    }
    for(int v:g[u]){
        if(v==fa)continue;
        int k=dfs3(v,u);
        ans+=((hlen[v]*ny(allen[u])%mod)*k%mod+((allen[u]-hlen[v])*ny(allen[u])%mod)*((k+siz[v])%mod)%mod)%mod;
        ans%=mod;
        hlen[u]+=(hlen[v]*ny(allen[u])%mod)*hlen[v]%mod;
        hlen[u]%=mod;
    }
    return ans;
}

void read(int &x){
    x=0;
    char c=getchar();
    bool f=0;
    while(c<'0'||c>'9'){
        if(c=='-')f=1;
        c=getchar();
    }
    while('0'<=c&&c<='9'){
        x=x*10+c-'0';
        c=getchar();
    }
    if(f)x=-x;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t;
    cin>>c>>t;
    
    while(t--){
        cin>>n;
        for(int i=1;i<=n;i++)g[i].clear();
        for(int i=1;i<=n-1;i++){
            int x,y;
            read(x);
            read(y);
            g[x].push_back(y);
            g[y].push_back(x);
        }
        cnt=0;
        memset(to,0,sizeof to);
        memset(hs,0,sizeof hs);
        memset(hlen,0,sizeof hlen);
        memset(dfsn,0,sizeof dfsn);
        memset(dep,0,sizeof dep);
        memset(allen,0,sizeof allen);
        dfs1(1,1);
        dfs2(1,1,1);
        printf("%lld\n",(long long)0);
    }





    return 0;
}