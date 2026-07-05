#include<cstdio>
#include<vector>
#include<cstring>
#include<iostream>
#include<algorithm>
using namespace std;
typedef long long LL;
const int N=5009,P=998244353;
int qmi(int a,int b){
    int res=1;
    while(b){
        if(b&1) res=(LL)res*a%P;
        a=(LL)a*a%P;
        b>>=1;
    }
    return res;
}
int n,sz[N],l[N]; vector<int> g[N];
int f[N][N],h[N],tmp[N],inv[N];
int res;
void dfs(int u,int p){
    sz[u]=1;
    l[u]=0;
    for(int &v:g[u]) if(v^p) dfs(v,u),sz[u]+=sz[v],l[u]=max(l[u],l[v]+1);
    for(int i=0;i<=sz[u];i++) f[u][i]=h[i]=0;
    if(sz[u]==1){
        l[u]=1;
        f[u][1]=1;
        return;
    }
    h[0]=1;
    int tot=0;
    for(int &v:g[u]) if(v^p){
        for(int i=0;i<=tot;i++) tmp[i]=h[i],h[i]=0;
        for(int i=0;i<=tot;i++) for(int j=1;j<=l[v];j++) h[i+j]=(h[i+j]+(LL)tmp[i]*f[v][j])%P;
        tot+=l[v];
    }
    // printf("h %d: ",u); for(int i=0;i<=sz[u];i++) printf("%d ",h[i]); puts("");
    for(int &v:g[u]) if(v^p){
        tot-=l[v];
        int INV=qmi(f[v][l[v]],P-2);
        for(int k=tot;~k;k--){
            tmp[k]=h[k+l[v]];
            for(int j=max(1,k+l[v]-tot);j<l[v];j++) tmp[k]=(tmp[k]+(LL)(P-f[v][j])*tmp[k+l[v]-j])%P;
            tmp[k]=(LL)tmp[k]*INV%P;
        }
        // printf("tmp %d: ",v); for(int i=0;i<=tot;i++) printf("%d ",tmp[i]); puts("");
        for(int i=0;i<=tot;i++) for(int j=1;j<=l[v];j++){
            int p=(LL)j*inv[i+j]%P;
            res=(res+(P+1LL-p)*tmp[i]%P*f[v][j]%P*sz[v])%P;
            f[u][j]=(f[u][j]+(LL)p*tmp[i]%P*f[v][j])%P;
        }
        // printf("res %d\n",res);
        tot+=l[v];
    }
    while(!f[u][l[u]]) l[u]--;
    for(int i=l[u];i;i--) f[u][i+1]=f[u][i],f[u][i]=0;
    l[u]++;
    // printf("f %d: ",u); for(int i=1;i<=l[u];i++) printf("%d ",f[u][i]); puts("");
}
void solve(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++) g[i].clear();
    for(int i=1,a,b;i<n;i++) scanf("%d%d",&a,&b),g[a].push_back(b),g[b].push_back(a);
    res=0;
    dfs(1,0);
    printf("%d\n",res);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[1]=1;
    for(int i=2;i<N;i++) inv[i]=(LL)(P-P/i)*inv[P%i]%P;
    int SJQ,T;
    scanf("%d%d",&SJQ,&T);
    while(T--) solve();
    return 0;
}