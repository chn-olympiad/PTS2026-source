#include<bits/stdc++.h>
#define debug(...) fprintf(stderr,__VA_ARGS__)
#define ll long long
#define rep(k,l,r) for(int k=l;k<=r;++k)
#define per(k,r,l) for(int k=r;k>=l;--k)
#define cl(f,x) memset(f,x,sizeof(f))
#define chkmax(a,b) a=max(a,b)
#define chkmin(a,b) a=min(a,b)
using namespace std;
void file_IO() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
}
bool M1;
const int MOD=998244353;
void add(int &a,int b) {
    a+=b;
    if(a>=MOD)
        a-=MOD;
}
void sub(int &a,int b) {
    a-=b;
    if(a<0)
        a+=MOD;
}
int qpow(int a,int b) {
    int res=1,base=a;
    while(b) {
        if(b&1)
            res=1ll*res*base%MOD;
        base=1ll*base*base%MOD; b>>=1;
    }
    return res;
}
const int N=5e3+5;
int head[N],inv[N],len;
struct node {
    int to,nxt;
}; node edge[N<<1];
void add_edge(int u,int v) {
    edge[++len]={v,head[u]}; head[u]=len;
}
int f[N][N],g[N],tg[N],h[N],t[N],maxd[N],siz[N],res;
void dfs(int u,int fa) {
    maxd[u]=0; siz[u]=1;
    int maxson=0;
    for(int i=head[u];i;i=edge[i].nxt) {
        int v=edge[i].to;
        if(v!=fa) {
            dfs(v,u);
            if(maxd[v]>maxd[u]) {
                maxd[u]=maxd[v];
                maxson=v;
            }
            siz[u]+=siz[v];
        }
    }
    ++maxd[u];
    rep(i,0,maxd[u])
        f[u][i]=0;
    if(maxd[u]==1) {
        f[u][1]=1;
        return;
    }
    int cnt=0;
    tg[0]=g[0]=1;
    for(int i=head[u];i;i=edge[i].nxt) {
        int v=edge[i].to;
        if(v!=fa) {
            rep(i,0,cnt)
                h[i]=g[i],g[i]=0;
            rep(i,0,cnt) {
                rep(j,0,maxd[v])
                    add(g[i+j],1ll*h[i]*f[v][j]%MOD);
            }
            if(v!=maxson) {
                rep(i,0,cnt)
                    h[i]=tg[i],tg[i]=0;
                rep(i,0,cnt) {
                    rep(j,0,maxd[v])
                        add(tg[i+j],1ll*h[i]*f[v][j]%MOD);
                }
            }
            cnt+=maxd[v];
        }
    }
    for(int i=head[u];i;i=edge[i].nxt) {
        int v=edge[i].to;
        if(v!=fa) {
            if(v==maxson) {
                rep(i,0,cnt-maxd[v])
                    t[i]=tg[i];
            } else {
                rep(i,0,cnt)
                    h[i]=g[i];
                per(i,cnt,maxd[v]) {
                    int val=1ll*h[i]*qpow(f[v][maxd[v]],MOD-2)%MOD;
                    t[i-maxd[v]]=val;
                    per(j,maxd[v],0)
                        sub(h[i-(maxd[v]-j)],1ll*val*f[v][j]%MOD);
                }                
            }
            rep(i,0,cnt-maxd[v]) {
                rep(j,0,maxd[v]) {
                    int val=1ll*j*inv[i+j]%MOD*t[i]%MOD*f[v][j]%MOD;
                    add(f[u][j+1],val);
                    sub(res,1ll*val*siz[v]%MOD);
                }
            }
        }
    }
    rep(i,0,cnt)
        g[i]=tg[i]=0;
}
void solve() {
    int n;
    scanf("%d",&n);
    rep(i,1,n)
        inv[i]=qpow(i,MOD-2);
    rep(i,1,n)
        head[i]=0;
    len=res=0;
    rep(i,2,n) {
        int u,v;
        scanf("%d%d",&u,&v);
        add_edge(u,v);
        add_edge(v,u);
    }
    dfs(1,0);
    rep(i,2,n)
        add(res,siz[i]);
    printf("%d\n",res);
}
bool M2;
signed main() {
    file_IO();
    int _,testcase=1;
    scanf("%d%d",&_,&testcase);
    while(testcase--)
        solve();
    debug("used time = %dms\n",(signed)(1000*clock()/CLOCKS_PER_SEC));
    debug("used memory = %dMB\n",(signed)((&M1-&M2)/1024/1024));
    return 0;
}