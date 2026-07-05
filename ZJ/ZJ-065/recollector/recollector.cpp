#include<bits/stdc++.h>
#define ll long long
#define getchar getchar_unlocked
#define putchar putchar_unlocked
using namespace std;
namespace IO{
    inline int read(){
        int res=0;
        char c=getchar();
        while(c<'0'||'9'<c) c=getchar();
        while('0'<=c&&c<='9'){
            res=(res<<3)+(res<<1)+(c&15);
            c=getchar();
        }return res;
    }
    inline void print(int num){
        if(num>9) print(num/10);
        putchar('0'+num%10);
        return;
    }
    inline void write(int num){
        print(num);
        putchar('\n');
        return;
    }
}
using namespace IO;
const int M=998244353;
const int kMaxN=5e3+5;
int n;
ll ans;
ll inv[kMaxN];
namespace Tree{
    int Root=1;
    struct E{
        int to,qx;
    }e[kMaxN<<1];
    int hd[kMaxN],elen=0;
    vector<int> d[kMaxN];
    inline void addeg(int x,int y){
        ++elen;
        e[elen]=(E){y,hd[x]};
        hd[x]=elen;
        return;
    }
    int sns[kMaxN],sz[kMaxN];
    int snstmp[kMaxN],sztmp[kMaxN];
    ll f[kMaxN][kMaxN];
    ll g[kMaxN][kMaxN];
    ll gg[kMaxN][kMaxN];
    ll h[kMaxN][kMaxN];
    ll w[kMaxN];
    ll ww[kMaxN][kMaxN];
    inline void dfs1(int u,int p){
        int i,v,x,y;
        g[u][0]=1;
        sns[u]=0,sz[u]=0;
        for(i=hd[u];i;i=e[i].qx){
            v=e[i].to;
            if(v==p) continue;
            d[u].push_back(v);
            dfs1(v,u);
            ++sns[u],sz[u]+=sz[v];
            for(x=sz[u];x>=0;--x){
                h[v][x]=g[u][x];
                g[u][x]=0;
                for(y=1;y<=sz[v]&&y<=x;++y){
                    g[u][x]=(g[u][x]+g[u][x-y]*f[v][y])%M;
                }
            }
        }
        reverse(d[u].begin(),d[u].end());
        int vv;
        gg[u][0]=1;
        snstmp[u]=0,sztmp[u]=0;
        for(i=0;i<(int)d[u].size()-1;++i){
            v=d[u][i];
            vv=d[u][i+1];
            ++snstmp[u],sztmp[u]+=sz[v];
            for(x=sztmp[u];x>=0;--x){
                gg[u][x]=0;
                for(y=1;y<=sz[v]&&y<=x;++y){
                    gg[u][x]=(gg[u][x]+gg[u][x-y]*f[v][y])%M;
                }
            }
            for(x=sz[u]-sz[vv];x>=0;--x){
                h[vv][x]=0;
                for(y=snstmp[u];y<=sztmp[u]&&y<=x;++y){
                    h[vv][x]=(h[vv][x]+h[vv][x-y]*gg[u][y])%M;
                }
            }
        }
        if((int)d[u].size()==1) h[d[u][0]][0]=1;
        ll czs;
        for(i=hd[u];i;i=e[i].qx){
            v=e[i].to;
            if(v==p) continue;
            for(x=sns[u]-1;x<=sz[u]-sz[v];++x){
                for(y=1;y<=sz[v];++y){
                    czs=h[v][x]*f[v][y]%M*(y*inv[x+y]%M)%M;
                    f[u][y+1]=(f[u][y+1]+czs)%M;
                    w[v]=(w[v]+czs)%M;
                }
            }
        }
        if(sz[u]==0){
            f[u][1]=1;
        }
        ++sz[u];
        return;
    }
    inline void dfs2(int u,int p,int dep){
        int i,v,x;
        ll czs;
        for(x=1;x<=dep;++x) ans=(ans+x*ww[u][x])%M;
        for(i=hd[u];i;i=e[i].qx){
            v=e[i].to;
            if(v==p) continue;
            for(x=0;x<=dep;++x){
                ww[v][x]=(ww[v][x]+ww[u][x]*w[v])%M;
                ww[v][x+1]=(ww[v][x+1]+ww[u][x]*(1-w[v]+M))%M;
            }
            dfs2(v,u,dep+1);
        }
    }
    inline void clr(){
        int i,j;
        for(i=1;i<=n;++i) hd[i]=0,w[i]=0,sz[i]=0,sns[i]=0,sztmp[i]=0,snstmp[i]=0,d[i].clear();
        for(i=1;i<=n;++i)
            for(j=0;j<=n;++j)
                f[i][j]=0,g[i][j]=0,gg[i][j]=0,h[i][j]=0,ww[i][j]=0;
        elen=0;
        return;
    }
}
using namespace Tree;
inline void Solve(){
    h[Root][0]=1;
    dfs1(Root,0);
    ww[Root][0]=1;
    ans=0;
    dfs2(Root,0,0);
    write(ans);
    return;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,T,i,x,y;
    n=5e3;
    inv[1]=1;
    for(i=2;i<=n;++i) inv[i]=(M-M/i)*inv[M%i]%M;
    c=read(),T=read();
    for(;T;--T){
        n=read();
        clr();
        for(i=1;i<n;++i){
            x=read(),y=read();
            addeg(x,y);
            addeg(y,x);
        }
        Solve();
        if(T>1) clr();
    }
    return 0;
}
