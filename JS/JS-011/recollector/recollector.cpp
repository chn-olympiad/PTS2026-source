#include<bits/stdc++.h>
#define rept(i,a,b) for(int i=(a);i<(b);i++)
#define rep(i,n) rept(i,0,n)
#define vi vector<int>
#define pii pair<int,int>
#define pb push_back
#define sz(a) ((int)a.size())
#define all(a) a.begin(),a.end()
#define F first
#define S second
#define il inline
#define re return
#define db double
#define ld long db
#define de(x) cout<<#x<<"="<<x<<"\n"
#define int long long
using namespace std;
const int MOD=998244353,INF=1000000000000000000;
template<typename T>void Mx(T&x,T y){if(x<y)x=y;}
template<typename T>void Mi(T&x,T y){if(x>y)x=y;}
void FIO(string s=""){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}
int qp(int x,int y){
    int z=1;
    for(;y;(x*=x)%=MOD,y>>=1)if(y&1)(z*=x)%=MOD;
    re z;
}
const int N=5005;
int n,s[N],fa[N],iv[N];
vi v[N];
void dfs(int u,int p){
    fa[u]=p;
    s[u]=1;
    for(int i:v[u])if(i!=p){
        dfs(i,u);
        s[u]+=s[i];
    }
}
int dp[N][N],md[N];
int tmp[N],tl,ans;
void add(int x){
    for(int i=tl-1;~i;i--){
        rept(j,1,md[x]){
            (tmp[i+j]+=tmp[i]*dp[x][j])%=MOD;
        }
        (tmp[i]*=dp[x][0])%=MOD;
    }
    tl+=md[x]-1;
}
void era(int x){
    tl-=md[x]-1;
    int px=0;
    while(!dp[x][px])px++;
    int ix=qp(dp[x][px],MOD-2);
    rep(i,tl){
        tmp[i]=tmp[i+px]*ix%MOD;
        rept(j,1,md[x]){
            (tmp[i+j]+=MOD*MOD-tmp[i]*dp[x][j])%=MOD;
        }
    }
}
void dfs2(int u,int p){
    md[u]=1;
    int sc=0;
    for(int i:v[u])if(i!=p){
        dfs2(i,u);
        Mx(md[u],md[i]+1);
        sc++;
    }
    rep(i,n+1)dp[u][i]=0;
    if(!sc){
        dp[u][0]=1;
        re;
    }
    rep(i,n+1)tmp[i]=0;
    tmp[0]=1;tl=1;
    for(int i:v[u])if(i!=p){
        add(i);
    }
    for(int i:v[u])if(i!=p){
        era(i);
        rep(x,md[i]){
            int pr=0;
            rep(y,tl){
                (pr+=tmp[y]*iv[x+y+sc])%=MOD;
            }
            (pr*=x+1)%=MOD;
            (dp[u][x+1]+=pr*dp[i][x])%=MOD;
            (ans+=(MOD+1-pr)*s[i]%MOD*dp[i][x])%=MOD;
            // cout<<i<<"->"<<u<<" "<<x+1<<" "<<pr<<"\n";
        }
        add(i);
    }
    // de(u);de(md[u]);
    // rep(i,md[u])cout<<dp[u][i]<<" ";cout<<"\n";
}
void run(){
    cin>>n;
    rep(i,n)v[i].clear();
    rep(i,n-1){
        int x,y;cin>>x>>y;
        x--;y--;
        v[x].pb(y);
        v[y].pb(x);
    }
    dfs(0,0);
    rept(i,1,n+1)iv[i]=qp(i,MOD-2);
    ans=0;
    dfs2(0,0);
    cout<<ans<<"\n";
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    FIO("recollector");
    int c,T=1;
    cin>>c>>T;
    while(T--)run();
    re 0;
}