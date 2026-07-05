#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ul unsigned 
#define ull unsigned ll
#define db double
#define ldb long db
#define mp make_pair
#define fi first
#define se second
#define pii pair<int,int>
#define pbI push_back
#define lowbit(x) ((x)&(-(x)))
#define ppc __builtin_popcount
#define mdI int mid=(l+r)>>1
#define inf 1000000000
#define rep(a,b,c) for(signed a=b;a<=c;a++)
#define vep(a,b,c) for(signed a=b;a>=c;a--)
#define MOD 998244353
#define gint __int128
#define gc getchar
#define MAXN 5010
int FL;
void zini(){FL=clock();}
void zeit(){cerr<<(clock()-FL)*1.0/CLOCKS_PER_SEC<<endl;}
bool FLA;
ll qp(gint a,ll b,ll p=MOD){gint rs=1;while(b){if(b&1)rs=rs*a%p;a=a*a%p;b>>=1;}return rs;}
int qread(){
    char o=gc();int f=1,x=0;
    for(;!isdigit(o);o=gc())if(o=='-')f=-1;
    for(;isdigit(o);o=gc())x=x*10+o-'0';
    return f*x;
}
void chmx(int&x,int y){x=max(x,y);}
void chmi(int&x,int y){x=min(x,y);}
void chmd(int&x,int y){x+=y;if(x>=MOD)x-=MOD;}
void chmd(ll&x,ll y){x+=y;if(x>=MOD)x-=MOD;}
int n;vector<int>vec[MAXN];
int he[MAXN],sz[MAXN],nxt[MAXN];
ll dp[MAXN][MAXN],suf[MAXN][MAXN],pre[MAXN][MAXN],tmp[MAXN],iv[MAXN];
ll ans;
void dfs(int u,int fa){
    //cerr<<u<<endl;
    memset(dp[u],0,sizeof(dp[u]));
    he[u]=1;sz[u]=1;
    for(auto v:vec[u]){
        if(v==fa)continue;
        dfs(v,u);
        if((he[v]+1)>he[u]){he[u]=he[v]+1;}
        sz[u]+=sz[v];
    }
    if(sz[u]==1){
        dp[u][1]=1;return;
    }
    reverse(vec[u].begin(),vec[u].end());
    int N=sz[u];sz[u]=0;
    memset(suf[0],0,sizeof(suf[0]));suf[0][0]=1;
    int lst=0;
    for(auto v:vec[u]){
        if(v==fa)continue;
        nxt[v]=lst;
        rep(i,0,sz[u]){
            rep(j,1,he[v]){
                //assert(i+j<=n);
                chmd(suf[v][i+j],suf[lst][i]*dp[v][j]%MOD);
            }
        }lst=v;
        sz[u]+=he[v];
    }
    reverse(vec[u].begin(),vec[u].end());
    sz[u]=0;pre[u][0]=1;
    for(auto v:vec[u]){
        if(v==fa)continue;
        memset(tmp,0,sizeof(tmp));
        rep(i,0,sz[u]){
            rep(j,0,N-sz[u]){
                //assert(i+j<=n);
                chmd(tmp[i+j],pre[u][i]*suf[nxt[v]][j]%MOD);
            }
        }
        rep(k,1,he[v]){
            rep(i,0,N-he[v]){
                chmd(dp[u][k+1],tmp[i]*dp[v][k]%MOD*k%MOD*iv[i+k]%MOD);
                chmd(ans,tmp[i]*dp[v][k]%MOD*k%MOD*iv[i+k]%MOD*(N-1-sz[v])%MOD);
            }
        }
        memset(tmp,0,sizeof(tmp));
        rep(i,0,sz[u]){
            rep(j,1,he[v]){
                chmd(tmp[i+j],pre[u][i]*dp[v][j]%MOD);
            }
        }
        memcpy(pre[u],tmp,sizeof(tmp));
        sz[u]+=he[v];
    }
    sz[u]=N;
    //rep(i,1,he[u])cerr<<dp[u][i]<<" ";cerr<<endl;
}
void solve(){
    cin>>n;rep(i,1,n)iv[i]=qp(i,MOD-2);
    rep(i,1,n-1){
        int u=qread(),v=qread();
        vec[u].pbI(v);vec[v].pbI(u);
    }
    ans=0;
    memset(pre,0,sizeof(pre));
    memset(suf,0,sizeof(suf));
    dfs(1,0);
    cout<<ans<<endl;
    rep(i,1,n)vec[i].clear();
    zeit();
}
bool FLB;
signed main(){
    cerr<<((&FLB)-(&FLA))/1024.0/1024<<endl;
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t;cin>>c>>t;
    while(t--)solve();
}