#include<bits/stdc++.h>
// #define int long long
#define mod 998244353
#define pb push_back
using namespace std;
inline int read(){
    int x=0,fl=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')fl=-1;ch=getchar();}
    while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
    return x*fl;
}
const int maxn=5010;
const int inf=1e9;
bool mbe;

inline int ksm(int a,int b=mod-2){
    int ans=1;
    while(b){
        if(b&1)ans=1ll*ans*a%mod;
        a=1ll*a*a%mod;
        b>>=1;
    }
    return ans;
}
inline void inc(int &u,int v){((u+=v)>=mod)&&(u-=mod);}
int n,ans[maxn],res;
vector<int> e[maxn];
int f[maxn][maxn],siz[maxn],son[maxn];
int g[maxn],tmp[maxn],ni[maxn];
int num[maxn];
void dfs(int u,int fa){
    if(fa){
        for(int i=0;i<e[u].size();i++)if(e[u][i]==fa)e[u][i]=e[u].back(),e[u].pop_back();
    }
    if(fa&&!e[u].size()){
        f[u][1]=1;siz[u]=1;
        return ;
    }
    siz[u]=1;son[u]=0;
    for(int v:e[u]){
        dfs(v,u),siz[u]+=siz[v];
        if(siz[v]>siz[son[u]])son[u]=v;
    }
    for(int v:e[u]){
        for(int i=1;i<=siz[v];i++)if(f[v][i]){num[v]=i;break;}
    }
    for(int i=1;i<=siz[u];i++)f[u][i]=0;
    int cnt=0;for(int v:e[u])cnt+=num[v];
    sort(e[u].begin(),e[u].end(),[&](int x,int y){return siz[x]<siz[y];});
    for(int v:e[u]){
        int sz=0;g[0]=1;
        for(int w:e[u])if(v!=w){
            for(int i=0;i<=sz;i++){
                for(int j=num[w];j<=siz[w];j++){
                    inc(tmp[i+j-num[w]],1ll*g[i]*f[w][j]%mod);
                }
            }
            sz+=siz[w]-num[w];
            for(int i=0;i<=sz;i++)g[i]=tmp[i],tmp[i]=0;
        }
        for(int i=1;i<=siz[v];i++){
            int val=0;
            for(int j=0;j<=sz;j++)inc(val,1ll*g[j]*ni[i+j+cnt-num[v]]%mod);
            val=1ll*val*f[v][i]%mod*i%mod;
            // cout<<u<<" "<<v<<" "<<i+1<<" "<<val<<" f\n";
            inc(f[u][i+1],val);
            inc(ans[v],val);
        }

    }

    // cout<<u<<" d\n";
    // for(int i=1;i<=siz[u];i++)cout<<f[u][i]<<" ";cout<<"\n";
}
void work(){
    n=read();
    for(int i=1;i<=n;i++)ans[i]=0,e[i].clear();
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        e[u].pb(v),e[v].pb(u);
    }
    ni[0]=ni[1]=1;for(int i=2;i<=n;i++)ni[i]=1ll*(mod-mod/i)*ni[mod%i]%mod;
    dfs(1,0);
    res=0;
    for(int u=1;u<=n;u++){
        int sum=0;for(int v:e[u])inc(sum,ans[v]);
        for(int v:e[u]){
            int val=(sum+mod-ans[v])%mod;
            inc(res,1ll*val*siz[v]%mod);
        }
    }
    printf("%d\n",res);
}

bool med;
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    // cerr<<(&med-&mbe)/1024.0/1024.0<<" mb\n";
    // time_t st=clock();

    read();int T=read();
    while(T--)work();

    // time_t ed=clock();
    // cerr<<(ed-st)<<" ms\n";
}