#include<bits/stdc++.h>
// #define int long long
#define pii pair<int,int>
#define L(i,l,r) for(int i(l);i<=(r);++i)
#define R(i,r,l) for(int i(r);i>=(l);--i)
using namespace std;
const int N=5e3+10,inf=0x7fffffff,mod=998244353;
int tid,genshin,n;
int f[N][N],g[N],h[N],siz[N],fe[N],coef[N],ans[N];
int iv[N];
vector<int>e[N];
void init(){
    L(i,0,n)g[i]=h[i]=siz[i]=fe[i]=coef[i]=ans[i]=0;
    L(i,1,n){
        e[i].clear();
        L(j,0,n)f[i][j]=0;
    }
}
void add(int &x,int y){
    x+=y;
    if(x>=mod)x-=mod;
}
void dec(int &x,int y){
    x-=y;
    if(x<0)x+=mod;
}
int fpow(int x,int y){
    int res=1;
    while(y){
        if(y&1)res=1ll*res*x%mod;
        x=1ll*x*x%mod,y>>=1;
    }
    return res;
}
void dfs(int u,int fa){
    int s=0;
    for(auto v:e[u])if(v!=fa)
        dfs(v,u),++s;
    if(!s){
        siz[u]=1;
        f[u][1]=1;
        return;
    }
    g[0]=1;
    for(auto v:e[u])if(v!=fa){
        L(i,0,siz[u])h[i]=g[i],g[i]=0;
        L(i,0,siz[u])if(h[i])L(j,0,siz[v])if(f[v][j])
            add(g[i+j],1ll*f[v][j]*h[i]%mod);
        siz[u]+=siz[v];
    }
    for(auto v:e[u])if(v!=fa){
        L(i,0,siz[u])h[i]=g[i];
        L(i,0,siz[u]-siz[v])coef[i]=0;
        int tp=0;
        L(j,0,siz[v])if(f[v][j])tp=j;
        int inv=fpow(f[v][tp],mod-2);
        R(i,siz[u],tp){
            int c=1ll*g[i]*inv%mod;
            if(!c)continue;
            R(j,tp,0)
                dec(g[i-(tp-j)],1ll*f[v][j]*c%mod);
            add(coef[i-tp],c);
        }
        L(i,0,siz[u]-siz[v])g[i]=coef[i];
        L(i,0,siz[v])if(f[v][i]){
            L(j,0,siz[u]-siz[v])if(g[j]){
                int p=1ll*i*iv[j+i]%mod;
                p=1ll*f[v][i]*g[j]%mod*p%mod;
                add(fe[v],p);
                add(f[u][i+1],p);
            }
        }
        L(i,0,siz[u])g[i]=h[i];
    }
    ++siz[u];
    L(i,0,siz[u])g[i]=0,coef[i]=0,h[i]=0;
}
void dfs2(int u,int fa){
    add(ans[u],fe[u]);
    for(auto v:e[u])if(v!=fa){
        add(ans[v],ans[u]);
        dfs2(v,u);
    }
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    iv[0]=1;
    L(i,1,N-1)iv[i]=fpow(i,mod-2);
    cin>>tid>>genshin;
    while(genshin--){
        cin>>n;
        L(i,1,n-1){
            int u,v;
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1,0);
        L(i,2,n)fe[i]=(1-fe[i]+mod)%mod;
        // L(i,2,n)cerr<<fe[i]<<" ";
        // cerr<<'\n';
        dfs2(1,0);
        int Ans=0;
        L(i,1,n)add(Ans,ans[i]);
        cout<<Ans<<'\n';
        init();
    }
    cerr<<fixed<<setprecision(4)<<(double)clock()/CLOCKS_PER_SEC<<'\n';
    return 0;
}
