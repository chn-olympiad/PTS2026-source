#include<bits/stdc++.h>
using namespace std;
const int N=5005;
const int mod=998244353;
typedef long long ll;
int c,T,n,inv[N];
int head[N],nxt[N<<1],ver[N<<1],tot;
void add(int u,int v){
    ver[++tot]=v,nxt[tot]=head[u],head[u]=tot;
    ver[++tot]=u,nxt[tot]=head[v],head[v]=tot;
}
int f[N],dep[N],g[N][N],h[N],siz[N];
int ans;
int qpow(int a,int b){
    int res=1;
    while(b){
        if(b&1) res=(ll)res*a%mod;
        a=(ll)a*a%mod;
        b>>=1;
    }
    return res;
}
void dfs(int u,int fa){
    dep[u]=1,siz[u]=1;
    int res=0;
    for(int i=head[u];i;i=nxt[i]){
        int v=ver[i];
        if(fa!=v){
            dfs(v,u),siz[u]+=siz[v];
            dep[u]=max(dep[u],dep[v]+1),res+=dep[v];
        }
    }
    //memset(f,0,sizeof(f)),memset(h,0,sizeof(h));
    for(int i=0;i<=res;i++) f[i]=0;f[0]=1;
    res=0;
    for(int i=head[u];i;i=nxt[i]){
        int v=ver[i];
        if(fa==v) continue;
        //for(int j=0;j<=res+dep[v];j++) h[j]=0;
        for(int j=res;j>=0;j--){
            for(int k=dep[v];k>=1;k--) f[j+k]=(f[j+k]+(ll)f[j]*g[v][k])%mod;
            f[j]=0;
        }
        //for(int j=0;j<=res+dep[v];j++) f[j]=h[j];
        res+=dep[v];
    }
    //cout<<"f : ";for(int i=0;i<=dep[u];i++) cout<<f[i]<<" ";cout<<endl;
    for(int i=0;i<=dep[u];i++) g[u][i]=0;
    if(dep[u]==1) g[u][1]=1;
    //cout<<"u : "<<u<<endl;
    for(int i=head[u];i;i=nxt[i]){
        int v=ver[i];
        if(fa==v) continue;
        int k=0;
        while(!g[v][k]) k++;
        int q=qpow(g[v][k],mod-2);
        h[0]=(ll)f[k]*q%mod;
        for(int j=1;j<=res-dep[v];j++){
            h[j]=f[j+k];
            for(int l=j+k-dep[v];l<j;l++) h[j]=(h[j]-(ll)h[l]*g[v][j-l+k]%mod+mod)%mod;
            h[j]=(ll)h[j]*q%mod;
        }
        //cout<<"now delete : "<<v<<endl;
        //cout<<"h : ";for(int i=0;i<=res-dep[v];i++) cout<<h[i]<<" ";cout<<endl;
        for(int j=1;j<=dep[v];j++) for(int k=0;k<=res-dep[v];k++){
            int res=(ll)h[k]*j%mod*inv[j+k]%mod*g[v][j]%mod;
            g[u][j+1]=(g[u][j+1]+res)%mod;
            ans=(ans+(ll)res*(siz[u]-1-siz[v]))%mod;
        }
    }
    //cout<<"g : ";for(int i=0;i<=dep[u];i++) cout<<g[u][i]<<" ";cout<<endl;
}
int read(){
    char ch=getchar();
    while(!isdigit(ch)) ch=getchar();
    int x=0;
    while(isdigit(ch)) x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
    return x;
}
void solve(){
    n=read();
    for(int i=1;i<=n;i++) head[i]=0;tot=0;
    for(int i=1,u,v;i<n;i++) u=read(),v=read(),add(u,v);
    ans=0,dfs(1,0);
    printf("%d\n",ans);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[1]=1;for(int i=2;i<N;i++) inv[i]=mod-(ll)inv[mod%i]*(mod/i)%mod;
    c=read(),T=read();
    while(T--) solve();
    //cout<<(double)clock()/CLOCKS_PER_SEC<<endl;
    return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/