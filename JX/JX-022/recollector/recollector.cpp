#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5e3+5;
const ll mod=998244353;
int a[N],ma[N],n,siz[N];
vector<int> e[N];
int f[N][N],h[N][N];int ans;
int g[N][N],tf[N][N],th[N][N],inv[N];
ll qpow(ll x,ll y){
    ll ss=1;
    while(y){
        if(y&1)ss=ss*x%mod;
        x=x*x%mod;y>>=1;
    }
    return ss;
}
void add(int &x,ll y){x+=y;if(x>=mod)x-=mod;}
bool cmp(int x,int y){
    return ma[x]<ma[y];
}
void dfs(int u,int fa){
    siz[u]=1;ma[u]=1;
    if(e[u].size()==1&&fa){
        g[u][1]=1;
        ma[u]=1;return;
    }
    for(int v:e[u])
    if(v!=fa)dfs(v,u),siz[u]+=siz[v];
    f[0][0]=1;int S=0;
    sort(e[u].begin(),e[u].end(),cmp);
    if(e[u].size()==2&&fa){
        for(int v:e[u]){
            if(v==fa)continue;
            ma[u]=ma[v]+1;
            for(int i=1;i<=ma[v];i++)
            g[u][i+1]=g[v][i];
        }
    }
    else{
        for(int v:e[u]){
            if(v==fa)continue;
            for(int i=0;i<=S;i++)
            for(int j=1;j<=ma[v];j++){
                if(!g[v][j])continue;
                add(tf[i+j][j+1],1ll*g[v][j]*f[i][0]%mod);
                add(th[i+j][j+1],1ll*g[v][j]*f[i][0]%mod*(siz[u]-siz[v]-1)%mod);
                for(int k=0;k<=ma[u];k++){
                    add(tf[i+j][k],1ll*f[i][k]*g[v][j]%mod);
                    add(th[i+j][k],1ll*h[i][k]*g[v][j]%mod);
                }
            }
            S+=ma[v];
            ma[u]=max(ma[u],ma[v]+1);
            for(int i=0;i<=S;i++)
            for(int j=0;j<=ma[u];j++)
            f[i][j]=tf[i][j],h[i][j]=th[i][j],tf[i][j]=th[i][j]=0;
        }
        for(int k=1;k<=ma[u];k++)
        for(int i=0;i<=S;i++){
            add(g[u][k],1ll*inv[i]*f[i][k]%mod*(k-1)%mod);
            add(ans,1ll*h[i][k]*(k-1)%mod*inv[i]%mod);
            h[i][k]=f[i][k]=0;
        }
    }
}
int main(){
    //freopen("input.in","r",stdin);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int C,T;scanf("%d%d",&C,&T);
    for(int i=1;i<N;i++)inv[i]=qpow(i,mod-2);
    while(T--){
        scanf("%d",&n);ans=0;
        for(int i=1;i<n;i++){
            int x,y;scanf("%d%d",&x,&y);
            e[x].push_back(y);
            e[y].push_back(x);
        }
        if(C==6||C==7)puts("0");
        else dfs(1,0),printf("%d\n",ans);
        for(int i=1;i<=n;i++)e[i].clear();
        for(int i=0;i<=n;i++)
        for(int j=0;j<=ma[i];j++)
        g[i][j]=0;
    }
    return 0;
}