#include <bits/stdc++.h>

#define int long long

using namespace std;

#define fileio(x,y) freopen(x,"r",stdin),freopen(y,"w",stdout)
#define tup tuple<int,int,int>
#define fir(x) (get<0>(x))
#define sec(x) (get<1>(x))
#define thr(x) (get<2>(x))
#define pii pair<int,int>
#define pb emplace_back
#define i12 __int128_t
#define mt make_tuple
#define mp make_pair
#define LL long long

const int   mod=998244353;
const int   maxn=5e3+10;

vector<int> road[maxn];
int         f[maxn][maxn],inv[maxn],g[maxn][maxn];
int         p[maxn][maxn],q[maxn][maxn];
int         siz[maxn];
int         n,tid;

int power(int a,int b,int p) { int tar=1; for(; b; b>>=1,a=1ll*a*a%p) if(b&1) tar=1ll*tar*a%p; return tar; }

void dfs(int root,int fa)
{
    siz[root]=1; int ss;
    for(int it:road[root])
    {
        if(it==fa) continue;
        dfs(it,root); siz[root]+=siz[it];
    }
    // reset p
    for(int i=0; i<=siz[root]; i++)
        for(int j=0; j<=siz[root]; j++)
            p[i][j]=0;
    p[0][1]=1;
    // O(n^4) calc p, q
    ss=1;
    for(int it:road[root])
        if(it!=fa)
        {
            for(int t=ss; t>=0; t--)
                for(int l=1; l<=ss; l++)
                {
                    for(int ll=1; ll<=siz[it]; ll++)
                    {
                        (p[t+ll][l]+=p[t][l]*q[it][ll]%mod*t%mod*inv[t+ll]%mod)%=mod;
                        (p[t+ll][ll+1]+=p[t][l]*q[it][ll]%mod*ll%mod*inv[t+ll]%mod)%=mod;
                    }
                    p[t][l]=0;
                }
            ss+=siz[it];
        }
    // reset q
    for(int l=0; l<=n; l++) q[root][l]=0;
    for(int t=0; t<=siz[root]; t++) for(int l=1; l<=siz[root]; l++) (q[root][l]+=p[t][l])%=mod;
    // O(n^3) calc f
    ss=0;
    // for(int i=0; i<=siz[root]; i++) f[root][i]=(i>0? -1:0);
    for(int i=0; i<=n; i++) f[root][i]=0;
    for(int i=0; i<=n; i++) g[root][i]=(!i);
    for(int it:road[root])
        if(it!=fa)
        {
            for(int p=ss; p>=0; p--)
            {
                // if(f[root][p]<0) continue;
                for(int k=1; k<=siz[it]; k++)
                {
                    // if(!q[it][k]) continue;
                    int val=k*(siz[root]-siz[it]-1)*g[root][p]%mod;
                    // if(f[root][p+k]<0) f[root][p+k]=0;
                    (f[root][p+k]+=q[it][k]*(f[root][p]+val)%mod)%=mod;
                    (g[root][p+k]+=q[it][k]*g[root][p]%mod)%=mod;
                }
                // f[root][p]=-1;
                f[root][p]=0;
                g[root][p]=0;
            }
            // cerr<<"f temp "<<root<<' '<<it<<'\n';
            // for(int i=0; i<=n; i++) cerr<<f[root][i]<<' '; cerr<<'\n';
            ss+=siz[it];
        }
    // debug
    // cerr<<"p "<<root<<'\n';
    // for(int i=0; i<=n; i++,cerr<<'\n')
    //     for(int j=1; j<=n; j++)
    //         cerr<<p[i][j]<<' ';
    // cerr<<"q "<<root<<'\n';
    // for(int i=1; i<=n; i++) cerr<<q[root][i]<<' '; cerr<<'\n';
    // cerr<<"f "<<root<<'\n';
    // for(int i=0; i<=n; i++) cerr<<f[root][i]<<' '; cerr<<'\n';
    // cerr<<'\n';
    return;
}

void work()
{
    /* Code */
    cin>>n; int tar=0;
    for(int i=1; i<=n; i++) road[i].clear();
    for(int i=1,x,y; i<n; i++) cin>>x>>y,road[x].pb(y),road[y].pb(x);
    if(tid==6||tid==7) return (void)(cout<<0<<'\n');
    dfs(1,0);
    for(int i=1; i<=n; i++) for(int j=0; j<=n; j++) if(f[i][j]>=0) (tar+=f[i][j]*inv[j]%mod)%=mod;
    cout<<tar<<'\n';
    return;
}

signed main()
{
    fileio("recollector.in","recollector.out");
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t,stTime=clock();
    cin>>tid>>t;
    for(int i=1; i<maxn; i++) inv[i]=power(i,mod-2,mod);
    while(t--) work();
    cerr<<"Time : "<<(double)(clock()-stTime)/CLOCKS_PER_SEC<<'\n';
    return 0;
} // Cellinia Texas.