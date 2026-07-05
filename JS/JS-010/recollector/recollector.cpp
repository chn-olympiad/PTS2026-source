#include <bits/stdc++.h>
#define F(i,l,r) for(int i=(l);i<=(r);i++)
#define DF(i,l,r) for(int i=(l);i>=(r);i--)
#define SZ(x) (int)x.size()-1
#define all(x) x.begin(),x.end()
#define ms(x,y) memset(x,y,sizeof(x))
#define pb push_back
using namespace std;
typedef long long LL;
typedef unsigned long long ull;
typedef pair<int,int> pii;
template<typename T> void chkmin(T &x,T y){ x=min(x,y);}
template<typename T> void chkmax(T &x,T y){ x=max(x,y);}
template<typename T> void read(T &x){
    x=0;int r=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar()) if(ch=='-') r=-1;
    for(;isdigit(ch);ch=getchar()) x=(x<<1)+(x<<3)+ch-48;
    x*=r;
}
const int N=5010,P=998244353;
int n,ans,tsiz[N],siz[N],dep[N],f[N][N],g[N],h[N],inv[N];
vector<int> G[N];
inline void inc(int &x,LL y){ x=(x+y)%P;}
int qmi(int x,int y){
    int res=1;for(;y;y>>=1){ if(y&1) res=1ll*res*x%P;x=1ll*x*x%P;}
    return res;
}
void dfs(int u,int fa){
    bool hav=0;tsiz[u]=dep[u]=1;
    for(int v:G[u]) if(v!=fa) dfs(v,u),hav=1,tsiz[u]+=tsiz[v],chkmax(dep[u],dep[v]+1);
    if(!hav){ f[u][1]=1;return;}
    siz[u]=0,h[0]=1;
    for(int v:G[u]) if(v!=fa){
        F(i,0,siz[u]+dep[v]) g[i]=0;
        F(i,0,siz[u]) F(j,1,dep[v]) inc(g[i+j],1ll*h[i]*f[v][j]);
        siz[u]+=dep[v];
        F(i,0,siz[u]) h[i]=g[i];
    }
    for(int v:G[u]) if(v!=fa){
        int pos;F(i,1,dep[v]) if(f[v][i]){ pos=i;break;}
        int iv=qmi(f[v][pos],P-2);
        F(i,0,siz[u]-dep[v]){
            g[i]=h[i+pos];
            F(j,pos+1,min(i+pos,dep[v])) inc(g[i],-1ll*g[i+pos-j]*f[v][j]);
            g[i]=1ll*g[i]*iv%P;
        }
        int res=0;
        F(i,0,siz[u]-dep[v]) F(j,1,dep[v]){
            LL t=1ll*g[i]*f[v][j]%P*j%P*inv[i+j];
            inc(f[u][j+1],t),inc(res,t);
        }
        inc(ans,1ll*(P+1-res)*tsiz[v]);
    }
}
void work(){
    read(n);
    F(i,1,n) G[i].clear();
    F(i,1,n-1){
        int x,y;read(x),read(y);
        G[x].pb(y),G[y].pb(x);
    }
    F(i,1,n) F(j,0,n) f[i][j]=0;
    ans=0,dfs(1,0);
    printf("%d\n",(ans+P)%P);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    F(i,1,N-1) inv[i]=qmi(i,P-2);
    int tid,T;read(tid),read(T);
    while(T--) work();
    return 0;
}
