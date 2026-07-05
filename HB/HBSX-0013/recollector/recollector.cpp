#include<bits/stdc++.h>
using namespace std;
int read(){
    int p=0;char ch=getchar();
    while(ch<'0'||ch>'9') ch=getchar();
    while(ch>='0'&&ch<='9') p=(p<<1)+(p<<3)+ch-'0',ch=getchar();
    return p;
}
const int N=5005;
const int mod=998244353;
int qpow(int x,int y){
    int ans=1;
    while(y){
        if(y&1) ans=1ll*ans*x%mod;
        y>>=1;
        x=1ll*x*x%mod;
    }
    return ans;
}
inline int add(int x,int y){
    x+=y;
    if(x>=mod) x-=mod;
    return x;
}
int inv[N];
vector<int> e[N];
int T,cid;
int n;
int pre[N][N],suf[N][N];
int pd[N],sd[N];
int tmp[N];
int f[N][N]; 
int g[N][2];
int pz[N],fz[N];
int sz[N];
int dep[N];//bigger line size
int a[N][N],len[N];
int fat[N];
void dfs(int u,int fa){
    fat[u]=fa;
    bool flag=0;
    dep[u]=0;
    len[u]=0;
    sz[u]=1;
    for(int v:e[u]){
        if(v==fa) continue;
        dfs(v,u);
        sz[u]+=sz[v];
        a[u][++len[u]]=v;
        flag=1; 
        dep[u]=max(dep[u],dep[v]+1);
    }
    if(!flag){
        f[u][1]=1;
        dep[u]=1;
        return;
    }
    pd[0]=0;
    sd[len[u]+1]=0;
    pre[0][0]=1;
    suf[len[u]+1][0]=1;
    pz[0]=0;fz[len[u]+1]=0;
    for(int i=1;i<=len[u];i++){
        pd[i]=max(pd[i-1],dep[a[u][i]]);
        pz[i]=pz[i-1]+sz[a[u][i]];
        for(int j=0;j<=pz[i];j++) pre[i][j]=0; 
        for(int j=0;j<=pz[i-1];j++){
            for(int k=1;k<=dep[a[u][i]];k++){
                if(j+k<=pz[i]) pre[i][j+k]=add(pre[i][j+k],1ll*pre[i-1][j]*f[a[u][i]][k]%mod);
            }
        } 
    }
    for(int i=len[u];i;i--){
        sd[i]=max(sd[i+1],dep[a[u][i]]);
        fz[i]=fz[i+1]+sz[a[u][i]];
        for(int j=0;j<=fz[i];j++) suf[i][j]=0;
        for(int j=0;j<=fz[i+1];j++){
            for(int k=1;k<=dep[a[u][i]];k++){
                if(j+k<=fz[i]) suf[i][j+k]=add(suf[i][j+k],1ll*suf[i+1][j]*f[a[u][i]][k]%mod);
            }
        }
    }
    for(int i=1;i<=len[u];i++){
        memset(tmp,0,sizeof tmp);
        for(int j=0;j<=pz[i-1];j++){
            for(int k=0;k<=fz[i+1];k++){
                tmp[j+k]=add(tmp[j+k],1ll*pre[i-1][j]*suf[i+1][k]%mod);
            }
        }
        for(int j=1;j<=dep[a[u][i]];j++){
            for(int k=0;k<=pz[i-1]+fz[i+1];k++){
                int num=1ll*f[a[u][i]][j]*tmp[k]%mod*j%mod*inv[j+k]%mod;
                g[a[u][i]][1]=add(g[a[u][i]][1],num);
                f[u][j+1]=add(f[u][j+1],num);
            }
        }
        g[a[u][i]][0]=((1-g[a[u][i]][1])%mod+mod)%mod;
    }
}
int main(){ 
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[0]=1;
    for(int i=1;i<=5000;i++) inv[i]=qpow(i,mod-2);
    cid=read();
    T=read();
    while(T--){
        n=read();
        for(int i=1;i<=n;i++) e[i].clear(),g[i][0]=g[i][1]=0;
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) f[i][j]=0;
        for(int i=1;i<n;i++){
            int x=read(),y=read();
            e[x].push_back(y);
            e[y].push_back(x);
        } 
        dfs(1,0);
        int ans=0;
        g[1][0]=1;g[1][1]=0;  
        for(int i=1;i<=n;i++){
            int p=i;
            while(p!=1){  
                ans=add(ans,g[p][0]);
                p=fat[p];
            }
        }
        printf("%d\n",ans);
    }
    return 0;
}