#include<bits/stdc++.h>
#define fr(i,l,r) for(int i=l;i<=r;i++)
#define gr(i,r,l) for(int i=r;i>=l;i--)
using namespace std;
inline int read(){
    int x=0;char ch=getchar();bool fg=0;
    while(!isdigit(ch)) fg|=(ch=='-'),ch=getchar();
    while(isdigit(ch)) x=(x<<3)+(x<<1)+ch-'0',ch=getchar();
    return fg?(~(x-1)):x;
}
const int N=5010,mod=998244353;
int n,c,T,mx[N],ans,inv[N];
int f[N][N],p[N][N],A[N],sze[N],B[N];
vector<int>g[N],id;
inline void add(int &x,int y){x=x+y>=mod?x+y-mod:x+y;}
inline int pw(int x,int y){
    int as=1;
    for(;y;y>>=1,x=1ll*x*x%mod)
        if(y&1) as=1ll*as*x%mod;
    return as;
}
//真服了，怎么是多项式乘除
inline void pls(int x,int v){
    gr(i,mx[v],1) if(f[v][i])
        id.push_back(i);
    gr(i,mx[x],0){
        if(!p[x][i]) continue;
        for(int j:id)
            p[x][i+j]=(1ull*p[x][i]*f[v][j]+p[x][i+j])%mod;
        p[x][i]=0;
    }
    mx[x]+=mx[v],id.clear();
}
inline void del(int x,int v){
    mx[x]-=mx[v];
    gr(i,mx[v],1) if(f[v][i])
        id.push_back(i);
    int vp=pw(f[v][mx[v]],mod-2);
    gr(i,mx[x],0){
        if(!p[x][i+mx[v]]) continue;
        int val=1ll*p[x][i+mx[v]]*vp%mod;
        add(A[i],val);
        for(int j:id){
            int vb=1ll*val*f[v][j]%mod;
            add(p[x][i+j],mod-vb);
        }
    }
    fr(i,0,mx[x]) p[x][i]=A[i],A[i]=0;
    id.clear();
}
void dfs(int x,int fa){
    p[x][0]=1,sze[x]=1;
    if(g[x].size()==1&&g[x][0]==fa)
        {f[x][1]=mx[x]=1;return;}
    for(int v:g[x]) if(v!=fa)
        dfs(v,x),pls(x,v),sze[x]+=sze[v];
    fr(i,0,mx[x]) B[i]=p[x][i];
    for(int v:g[x]) if(v!=fa){
        del(x,v);
        fr(i,0,mx[x]) fr(j,1,mx[v]){
            int pa=1ull*p[x][i]*f[v][j]%mod*j%mod*inv[i+j]%mod;
            add(f[x][j+1],pa),ans=(1ull*pa*(sze[x]-sze[v]-1)+ans)%mod;
        }
        mx[x]+=mx[v];
        fr(i,0,mx[x]) p[x][i]=B[i];
    }
    mx[x]=0;
    for(int v:g[x]) if(v!=fa) mx[x]=max(mx[x],mx[v]+1);
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    c=read(),T=read();
    fr(i,1,N-10) inv[i]=pw(i,mod-2)%mod;
    while(T--){
        n=read();
        fr(i,1,n-1){
            int x=read(),y=read();
            g[x].push_back(y),g[y].push_back(x);
        }
        dfs(1,0),printf("%d\n",ans),ans=0;
        fr(i,1,n) g[i].clear(),mx[i]=sze[i]=0;
        fr(i,1,n) fr(j,1,n) f[i][j]=p[i][j]=0;
    }
    return 0;
}
//g++ recollector.cpp -o recollector &&./recollector