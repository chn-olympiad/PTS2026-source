#include<bits/stdc++.h>
#define int long long
#define pb push_back
using namespace std;
const int Siz=1<<18;char buf[Siz],*p1=buf,*p2=buf;
#define getchar() p1==p2&&(p2=(p1=buf)+fread(buf,1,Siz,stdin),p1==p2)?EOF:*p1++
int read(){
    int a=0;char ch=getchar();
    while(ch<'0'||ch>'9') ch=getchar();
    while(ch>='0'&&ch<='9') a=a*10+ch-'0',ch=getchar();
    return a;
}
const int N=5010,P=998244353;
struct edge{int to,ne;}e[N<<1];
int cnt,fi[N],n,siz[N],lfn,lf[N],dep[N],mxd;int inv[N];bool isl[N];
void add(int u,int v){e[++cnt]={v,fi[u]},fi[u]=cnt;}
void dfs1(int u,int fa){
    siz[u]=1;bool flag=0;dep[u]=dep[fa]+1,mxd=max(mxd,dep[u]);
    for(int i=fi[u],v;i;i=e[i].ne)
        if((v=e[i].to)!=fa) dfs1(v,u),siz[u]+=siz[v],flag=1;
    if(!flag) lf[++lfn]=u,isl[u]=1;
}
vector<int>f[N],pre[N],suf[N],g;int z[N];int ans;
int zl(vector<int>&a){
    int l1=0,n=a.size();while(l1<n&&!a[l1]) l1++;return l1;
}
void mul(vector<int>&a,vector<int>&b,vector<int>&c){
    a.clear();int n=b.size(),m=c.size();a.resize(n+m-1);
    int l1=zl(b),l2=zl(c);
    for(int i=l1;i<n;i++) for(int j=l2;j<m;j++) 
        a[i+j]=(a[i+j]+b[i]*c[j])%P; 
}
void dfs(int u,int fa){
    if(isl[u]) return /*f[u].clear(),*/f[u].pb(0),f[u].pb(1),void();
    int m=0;for(int i=fi[u],v;i;i=e[i].ne) if((v=e[i].to)!=fa) dfs(v,u);
    for(int i=fi[u],v;i;i=e[i].ne) if((v=e[i].to)!=fa) z[++m]=v;
    // printf("u%lld:",u);for(int i=1;i<=m;i++) printf("%lld ",z[i]);printf("\n");
    pre[0].clear(),pre[0].pb(1),suf[m+1].clear(),suf[m+1].pb(1);
    for(int i=1;i<m;i++) mul(pre[i],pre[i-1],f[z[i]]);
    for(int i=m;i>=2;i--) mul(suf[i],suf[i+1],f[z[i]]);
    int mx=0;for(int i=1;i<=m;i++) mx=max(mx,(long long)f[z[i]].size());f[u].resize(mx+1);
    for(int i=1,v,p;i<=m;i++){
        mul(g,pre[i-1],suf[i+1]);v=z[i],p=0;
        for(int j=zl(g);j<g.size();j++) for(int k=zl(f[v]),w;k<f[v].size();k++)
            w=g[j]*f[v][k]%P*k%P*inv[j+k]%P,p=(p+w)%P,
            f[u][k+1]=(f[u][k+1]+w)%P;
        ans=(ans+siz[v]*(P+1-p))%P;//printf("%lld::%lld\n",v,p);
    }
    // for(int i=1;i<=m;i++){
    //     printf("%lld:",z[i]);for(int j:f[z[i]]) printf("%lld ",j);
    //     printf("\n");
    // }
    for(int i=1;i<=m;i++) f[z[i]].clear();
}
int solve(){
    cnt=lfn=mxd=0;memset(fi,0,sizeof(fi));memset(isl,0,sizeof(isl));n=read();
    for(int i=1,u,v;i<n;i++) u=read(),v=read(),add(u,v),add(v,u);dfs1(1,0);
    f[1].clear();ans=0;dfs(1,0);return ans;
}
signed main(){
    freopen("recollector.in","r",stdin);freopen("recollector.out","w",stdout);
    inv[1]=1;for(int i=2;i<=N-5;i++) inv[i]=inv[P%i]*(P-P/i)%P;
    int c=read(),T=read();while(T--) printf("%lld\n",solve());return 0;
}