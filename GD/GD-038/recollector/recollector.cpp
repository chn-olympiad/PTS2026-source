#include <bits/stdc++.h>
using namespace std;
#define fo(i,l,r) for(int i=(l);i<=(r);++i)
#define fd(i,r,l) for(int i=(r);i>=(l);--i)
#define fu(i,l,r) for(int i=(l);i<(r);++i)
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define pi pair<int,int>
#define fi first
#define se second
#define vi vector<int>
#define pb push_back
#define eb emplace_back
#define Size(x) ((int)x.size())

int cid;

const int N=5005;
const int mod=998244353;
int mul(int x,int y) {return (ull)x*y%mod;}
int mul(int x,int y,int z) {return mul(x,mul(y,z));}
int mul(int x,int y,int z,int w) {return mul(mul(x,y),mul(z,w));}
int mul(int x,int y,int z,int w,int u) {return mul(mul(x,y),mul(z,w),u);}
void ADD(int &x,int y) {x+=y; if(x>=mod) x-=mod;}
void SUB(int &x,int y) {x-=y; if(x<0) x+=mod;}
int add(int x,int y) {return x+y>=mod ? x+y-mod : x+y;}
int sub(int x,int y) {return x<y ? x-y+mod : x-y;}

int pow1(int x,ll y) {
    int res=1;
    for(;y;y>>=1,x=mul(x,x)) if(y&1) res=mul(res,x);
    return res;
}

int n,inv[N];
vi G[N];
int sz[N],mx[N],ans;
int f[N][N],pre[N][N],s1[N],suf[N][N],s2[N];
int p[N],tot;
int res[N];
void dfs(int x,int y) {
    sz[x]=1,mx[x]=1;
    for(int v:G[x]) if(v!=y) {
        dfs(v,x);
        sz[x]+=sz[v];
        mx[x]=max(mx[x],mx[v]+1);
    }
    tot=0;
    for(int v:G[x]) if(v!=y) p[++tot]=v;
    if(tot==0) {
        memset(f[x],0,sizeof f[x]);
        f[x][1]=1;
        return;
    }
    memset(pre[0],0,sizeof pre[0]);
    pre[0][0]=1,s1[0]=0;
    fo(i,1,tot) {
        memset(pre[i],0,sizeof pre[i]);
        int v=p[i];
        fo(j,0,s1[i-1]) fo(k,1,mx[v]) ADD(pre[i][j+k],mul(pre[i-1][j],f[v][k]));
        s1[i]=s1[i-1]+mx[v];
    }
    memset(suf[tot+1],0,sizeof suf[tot+1]);
    suf[tot+1][0]=1,s2[tot+1]=0;
    fd(i,tot,1) {
        memset(suf[i],0,sizeof suf[i]);
        int v=p[i];
        fo(j,0,s2[i+1]) fo(k,1,mx[v]) ADD(suf[i][j+k],mul(suf[i+1][j],f[v][k]));
        s2[i]=s2[i+1]+mx[v];
    }
    memset(f[x],0,sizeof f[x]);
    fo(i,1,tot) {
        memset(res,0,sizeof res);
        int v=p[i];
        fo(j,0,s1[i-1]) fo(k,0,s2[i+1]) ADD(res[j+k],mul(pre[i-1][j],suf[i+1][k]));
        fo(j,0,s1[i-1]+s2[i+1]) fo(k,1,mx[v]) {
            ADD(ans,mul(sz[v],f[v][k],res[j],j,inv[j+k]));
            ADD(f[x][k+1],mul(f[v][k],res[j],k,inv[j+k]));
        }
    }
}

void Main() {
    cin>>n;
    fo(i,1,n) G[i].clear();
    fo(i,1,n-1) {
        int u,v;
        cin>>u>>v;
        G[u].eb(v),G[v].pb(u);
    }
    inv[0]=1;
    fo(i,1,n) inv[i]=mul(inv[i-1],i);
    inv[n]=pow1(inv[n],mod-2);
    fd(i,n,1) {
        int t=inv[i-1];
        inv[i-1]=mul(inv[i],i);
        inv[i]=mul(t,inv[i]);
    }
    ans=0;
    dfs(1,0);
    cout<<ans<<'\n';
}

signed main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    ios::sync_with_stdio(0); cin.tie(0);

    int t=1;

    cin>>cid>>t;

    while(t--) Main();
}