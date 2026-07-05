#include <bits/stdc++.h>
using namespace std;
#define int long long
#define F(i,a,b) for(int i=(a);i<=(b);i++)
#define DF(i,a,b) for(int i=(a);i>=(b);i--)
inline void chkmin(int& a,int b){if(a>b)a=b;}
inline void chkmax(int& a,int b){if(a<b)a=b;}
const int N=5010,M=2*N,mod=998244353;
int c,T;
int n,h[N],e[M],ne[M],idx;
int sz[N];
int g[N][N], res[N][N], suf[N][N], mx[N];
int dp[N],ndp[N],inv[1000010],fac[1000010],invfac[1000010];
inline void add(int a,int b){
    e[idx]=b,ne[idx]=h[a],h[a]=idx++;
}
inline int qmi(int a,int b){
    int res=1;
    while(b){
        if(b&1)res=res*a%mod;
        a=a*a%mod,b>>=1;
    }
    return res;
}
inline bool cmp(int x,int y){
    return mx[x]<mx[y];
}
void dfs(int u,int father){
    vector<int> sons;
    sz[u]=1;
    for(int i=h[u];~i;i=ne[i]){
        int j=e[i];
        if(j==father)continue;
        sons.push_back(j);
        dfs(j,u);
        sz[u]+=sz[j];
    }
    if(sons.empty()) {
        g[u][1]=1;
        mx[u]=1;
        return;
    }
    sort(sons.begin(),sons.end(),cmp);
    int lim=0;
    for(auto i:sons)chkmax(lim,mx[i]+1);
    for(auto i:sons){
        dp[0]=1;
        int cur=0;
        for(auto ii:sons){
            if(i==ii)continue;
            int curr=mx[ii];
            F(j,0,cur+curr)ndp[j]=0;
            F(j,0,cur)F(k,0,curr){
                ndp[j+k]+=dp[j]*g[ii][k]%mod;
                if(ndp[j+k]>=mod)ndp[j+k]-=mod;
            }
            cur+=curr;
            F(j,0,cur)dp[j]=ndp[j];
        }
        F(j,0,cur)F(l,1,mx[i]){res[i][l]+=dp[j]*l%mod*inv[l+j]%mod*g[i][l]%mod;if(res[i][l]>=mod)res[i][l]-=mod;}
        F(j,1,min(mx[i]+1,lim)){g[u][j]+=1ll*res[i][j-1]%mod;if(g[u][j]>=mod)g[u][j]-=mod;}
    }
    mx[u]=lim;
}
inline void solve(){
    cin>>n;
    F(i,0,n)F(j,0,n)g[i][j]=res[i][j]=0;
    F(i,0,n)mx[i]=0;
    F(i,0,n)h[i]=-1;idx=0;
    F(i,1,n-1){int a,b;cin>>a>>b;add(a,b),add(b,a);}
    dfs(1,-1);
    int rres=0;
    F(i,1,n)F(j,1,n)(res[i][0]+=res[i][j])%=mod;
    F(i,2,n)(rres+=(mod+1-res[i][0])%mod*sz[i]%mod)%=mod;
    cout<<(rres%mod+mod)%mod<<"\n";
}
signed main(){
    //freopen("try.cpp","r",stdin);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    fac[0]=invfac[0]=1;
    F(i,1,1000000)fac[i]=fac[i-1]*i%mod;
    invfac[1000000]=qmi(fac[1000000],mod-2);
    DF(i,999999,1)invfac[i]=invfac[i+1]*(i+1)%mod;
    F(i,1,1000000)inv[i]=fac[i-1]*invfac[i]%mod;
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>c>>T;//T=1;
    while(T--)solve();
    return 0;
}
// DanielDingDang, 479448
// AFO at 2026.3.7 13:25
// Best Wishes to everyone!
