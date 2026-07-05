#include<bits/stdc++.h>
using namespace std;
const long long mod=998244353;
inline long long mpow(long long base,long long mi){
    long long ret=1;
    while(mi){
        if(mi&1) ret=ret*base%mod;
        base=base*base%mod,mi>>=1;
    }
    return ret%mod;
}
const int N=5000;
int cid,tt,n,siz[N+5],st[N+5],cnt;
long long ans,f[N+5][N+5],h[N+5][N+5],tmp[N+5],inv[N+5],tmp2[N+5],tmp3[N+5];
vector<int> g[N+5];
inline void dfs(int pos,int from){
    siz[pos]=1; for(int i=0;i<=n+1;i++) f[pos][i]=h[pos][i]=0;
    if(g[pos].size()-(from>0)==0){f[pos][1]=1,st[pos]=1; return;} h[pos][0]=1;
    for(int v:g[pos]){
        if(v==from) continue;
        dfs(v,pos),siz[pos]+=siz[v];
        for(int i=0;i<=siz[pos]-siz[v];i++){
            for(int j=st[v];j<=siz[v];j++){
                tmp[i+j]+=h[pos][i]*f[v][j];
                if((j&3)==0) tmp[i+j]%=mod;
            }
        }
        for(int i=0;i<=siz[pos];i++) h[pos][i]=tmp[i]%mod,tmp[i]=0;
    }
    for(int i=0;i<=siz[pos];i++) tmp3[i]=h[pos][i];
    for(int v:g[pos]){
        if(v==from) continue;
        long long invp=mpow(f[v][st[v]],mod-2),sizp=siz[pos]-1-siz[v],p;
        for(int i=0;i<=siz[pos]-siz[v];i++){
            tmp[i]=(h[pos][i+st[v]]%mod+mod)*invp%mod;
            for(int j=st[v];j<=siz[v];j++){
                h[pos][i+j]-=tmp[i]*f[v][j];
                if((j&3)==0) h[pos][i+j]%=mod;
            }
        }
        for(int i=0;i<=siz[pos];i++) h[pos][i]=tmp[i],tmp[i]=0;
        for(int j=st[v];j<=siz[v];j++) tmp2[j]=f[v][j]*j%mod;
        for(int i=0;i<=siz[pos]-siz[v];i++){
            if(h[pos][i]==0) continue;
            for(int j=st[v];j<=siz[v];j++){
                p=tmp2[j]*(h[pos][i]*inv[i+j]%mod)%mod;
                f[pos][j+1]+=p,ans+=p*sizp,cnt++; if((cnt&3)==0) ans%=mod;
            }
        }
        for(int i=0;i<=siz[pos];i++) h[pos][i]=tmp3[i];
    }
    for(int i=0;i<=siz[pos];i++) f[pos][i]%=mod;
    st[pos]=1; while(f[pos][st[pos]]==0) st[pos]++;
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>cid>>tt;
    for(int o=1;o<=tt;o++){
        cin>>n; int u,v; ans=cnt=0;
        for(int i=1;i<=n;i++) inv[i]=mpow(i,mod-2);
        for(int i=1;i<n;i++) cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
        dfs(1,0),cout<<ans%mod<<"\n";
        for(int i=1;i<=n;i++) g[i].clear();
    }
    return 0;
}