#include<bits/stdc++.h>
#define ll long long
#define INF 1e9
#define LLINF 1e18
#define inf 0x3f3f3f3f
#define ull unsigned ll
#define ld long double
#define FILE1(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout)
#define FILE2(x) freopen(x".in","r",stdin),froepen(x".ans","w",stdout)
#define FILE3(x) freopen(x".in","r",stdin)
#define Mod 998244353
#define N 5005
using namespace std;
int read(){
    int x=0,f=1,ch=getchar();
    for(;!isdigit(ch);ch=getchar()) f=(ch=='-')?-1:1;
    for(;isdigit(ch);ch=getchar()) x=(x<<3)+(x<<1)+(ch^48);
    return x*f;
}
int add(int x,int y){return x+y>=Mod?x+y-Mod:x+y;}
int del(int x,int y){return add(x,Mod-y);}
int mul(int x,int y){return ((ll)x*y)%Mod;}
void Add(int &x,int y){x=add(x,y);}
void Del(int &x,int y){x=del(x,y);}
void Mul(int &x,int y){x=mul(x,y);}
int cid,T,n,head[N],tot,f[N][N],g[N],Size[N],pre[N][N],suf[N][N],mxlen[N],mxp[N],mxs[N],fac[N],inv[N],ans;
struct Edge{int to,nxt;}e[N<<1];
int qpow(int a,int b){
    int res=1;
    while(b){
        if(b&1) Mul(res,a);
        Mul(a,a);
        b>>=1;
    }
    return res;
}
void add_edge(int x,int y){
    e[++tot].to=y;
    e[tot].nxt=head[x];
    head[x]=tot;
}
void dfs1(int x,int fa){
    Size[x]=1,mxlen[x]=1;
    for(int i=head[x];i;i=e[i].nxt){
        int y=e[i].to;
        if(y==fa) continue;
        dfs1(y,x);
        Size[x]+=Size[y];
        mxlen[x]=max(mxlen[x],mxlen[y]+1);
    }
}
void dfs2(int x,int fa){
    if(Size[x]==1){
        f[x][1]=1;
        return;
    }
    vector<int>son;son.push_back(0);
    for(int i=head[x];i;i=e[i].nxt){
        int y=e[i].to;
        if(y==fa) continue;
        dfs2(y,x);
        son.push_back(y);
    }
    int m=son.size()-1;
    pre[0][0]=1,suf[m+1][0]=1;
    mxp[0]=mxs[m+1]=0;
    for(int i=1,sz=0;i<=m;++i){
        int y=son[i];
        for(int j=0;j<=sz+mxlen[y];++j) pre[i][j]=0;
        for(int j=0;j<=sz;++j) for(int k=1;k<=mxlen[y];++k) Add(pre[i][j+k],mul(pre[i-1][j],f[y][k]));
        sz+=mxlen[y],mxp[i]=sz;
    }
    for(int i=m,sz=0;i>=1;--i){
        int y=son[i];
        for(int j=0;j<=sz+mxlen[y];++j) suf[i][j]=0;
        for(int j=0;j<=sz;++j) for(int k=1;k<=mxlen[y];++k) Add(suf[i][j+k],mul(suf[i+1][j],f[y][k]));
        sz+=mxlen[y],mxs[i]=sz;
    }
    for(int i=1;i<=m;++i){
        int y=son[i];
        for(int j=0;j<=mxp[i-1]+mxs[i+1];++j) g[j]=0;
        for(int j=0;j<=mxp[i-1];++j) for(int k=0;k<=mxs[i+1];++k){
            // if(y==2) cout<<j<<' '<<k<<' '<<pre[i-1][j]<<' '<<suf[i+1][k]<<'\n';
            Add(g[j+k],mul(pre[i-1][j],suf[i+1][k]));
        }
        for(int j=1;j<=mxlen[y];++j){
            for(int k=0;k<=mxp[i-1]+mxs[i+1];++k){
                int pr=mul(mul(j,inv[j+k]),mul(f[y][j],g[k]));
                // if(pr) cout<<y<<' '<<j<<' '<<j+k<<' '<<g[k]<<'\n';
                Add(f[x][j+1],pr),Add(ans,mul(Size[x]-1-Size[y],pr));
            }
        }
    }
}
void solve(){
    n=read(),tot=ans=0,fac[0]=1;
    for(int i=1;i<=n;++i) fac[i]=mul(fac[i-1],i);
    inv[n]=qpow(fac[n],Mod-2);
    for(int i=n;i>=1;--i) inv[i-1]=mul(inv[i],i);
    for(int i=1;i<=n;++i) inv[i]=mul(fac[i-1],inv[i]);
    for(int i=1;i<=n;++i) head[i]=0;
    for(int i=1;i<n;++i){
        int x=read(),y=read();
        add_edge(x,y);
        add_edge(y,x);
    }
    dfs1(1,0),dfs2(1,0);
    printf("%d\n",ans);
    for(int x=1;x<=n;++x) for(int j=1;j<=mxlen[x];++j) f[x][j]=0;
}
int main(){
    FILE1("recollector");
    cid=read(),T=read();
    // double st=clock();
    while(T--) solve();
    // double ed=clock();
    // cerr<<(&ed-&st)<<'\n';
    return 0;
}
/*
1
5
1 2
1 3
2 4
2 5
*/