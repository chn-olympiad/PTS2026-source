#include<cstdio>
#include<iostream>
#include<cstring>
#include<algorithm>
#include<cmath>
#include<vector>
#include<ctime>
using namespace std;
bool MED;
template<typename T>inline void read(T &x){
  x=0;int f=0;char c=getchar();
  while(c<'0'||c>'9'){if(c=='-')f=1;c=getchar();}
  while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();
  if(f)x=~x+1;
}
#define ll long long
const ll mod=998244353;
inline ll ksm(ll a,ll b){
  ll res=1;for(;b;a=a*a%mod,b>>=1)
    if(b&1)res=res*a%mod;
  return res;
}
inline ll getinv(ll a){return ksm(a,mod-2);}
inline void add(ll &x,ll y){x+=y;if(x>=mod)x-=mod;}
const int N=5005;
int cnt,head[N],to[N<<1],nxt[N<<1];
inline void add(int u,int v){
  nxt[++cnt]=head[u];
  to[cnt]=v,head[u]=cnt;
}
ll f[N][N],pre[N][N],suf[N][N],g[N],inv[N],h[N],res;
int n,son[N],len,siz[N],ns;

void dfs1(int u,int fa){
  
  siz[u]=1;
  for(int i=head[u];i;i=nxt[i]){
    int v=to[i];if(v==fa)continue;
    dfs1(v,u);siz[u]+=siz[v];
  }
  for(int j=0;j<=siz[u];++j)
    f[u][j]=0;
  len=0;
  for(int i=head[u];i;i=nxt[i]){
    int v=to[i];if(v==fa)continue;
    son[++len]=v;
  }
  
  if(!len){
    f[u][1]=1;
    return;
  }
  pre[0][0]=1,ns=0;
  for(int i=1;i<=siz[u];++i)pre[0][i]=0;
  for(int i=1;i<=len;++i){
    int v=son[i];ns+=siz[v];
    for(int j=0;j<=siz[u];++j)pre[i][j]=0;
    for(int k=1;k<=siz[v];++k)
      for(int j=0;j<=ns-siz[v];++j)
        add(pre[i][j+k],pre[i-1][j]*f[v][k]%mod);
  }
  
  suf[len+1][0]=1,ns=0;
  for(int i=1;i<=siz[u];++i)suf[len+1][i]=0;
  for(int i=len;i>=1;--i){
    int v=son[i];ns+=siz[v];
    for(int j=0;j<=siz[u];++j)suf[i][j]=0;
    for(int k=1;k<=siz[v];++k)
      for(int j=0;j<=ns-siz[v];++j)
        add(suf[i][j+k],suf[i+1][j]*f[v][k]%mod);
  }
  
//  for(int i=1;i<=len;++i)
//    for(int j=0;j<=siz[u];++j)
//      printf("pre[%d][%d]=%lld\n",i,j,pre[i][j]);
      
//  for(int i=1;i<=len;++i)
//    for(int j=0;j<=siz[u];++j)
//      printf("suf[%d][%d]=%lld\n",i,j,suf[i][j]);
  
  ns=0;
  for(int i=1;i<=len;++i){
    int v=son[i];ns+=siz[v];
    for(int j=0;j<=siz[u];++j)g[j]=0;
    for(int k=0;k<=ns-siz[v];++k)
      for(int j=0;j+k<=siz[u]-siz[v];++j)
        add(g[j+k],pre[i-1][k]*suf[i+1][j]%mod);
    
    for(int j=1;j<=siz[v];++j)
      for(int L=0;L<=siz[u]-siz[v];++L){
        ll t=f[v][j]*g[L]%mod*j%mod*inv[j+L]%mod;
        add(h[v],t);
        add(f[u][j+1],t);
      }
      
//    printf("(%d,%d)\n",u,v);
//    for(int j=0;j<=siz[u]-siz[v];++j)
//      printf("g[%d]=%lld\n",j,g[j]);
  }
  
//  for(int j=1;j<=siz[u];++j)
//    printf("f[%d][%d]=%lld\n",u,j,f[u][j]);
}
void dfs2(int u,int fa){
  if(u!=1)h[u]=(1-h[u]+mod)%mod;
  add(h[u],h[fa]);
  add(res,h[u]);
  for(int i=head[u];i;i=nxt[i]){
    int v=to[i];if(v==fa)continue;
    dfs2(v,u);
  }
}
void solve(){
  read(n);
  for(int i=1;i<n;++i){
    int u,v;read(u);read(v);
    add(u,v),add(v,u);
  }
  
  for(int i=1;i<=n;++i)h[i]=0;
  
  dfs1(1,0);
  res=0;
  
//  for(int i=1;i<=n;++i)
//    printf("h[%d]=%lld\n",i,h[i]);
  
  dfs2(1,0);
  
  printf("%lld\n",res);
  
  cnt=0;
  for(int i=1;i<=n;++i)head[i]=0;
}
bool MST;
int main(){
//  fprintf(stderr,"%.3lf MB\n",(&MED-&MST)/1048576.0);
  
//  freopen("recollector7.in","r",stdin);
  
  freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);
  
  for(int i=1;i<N;++i)
    inv[i]=ksm(i,mod-2);
  
  
  int C,T;read(C);read(T);
  
  while(T--)solve();
  
//  cerr<<SUM<<"ms"<<'\n';
  
  return 0;
}
