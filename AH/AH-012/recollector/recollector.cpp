#include <bits/stdc++.h>
#define ll long long
#define up(i,a,b) for (int i=(a);i<=(b);i++)
#define down(i,a,b) for (int i=(a);i>=(b);i--)
using namespace std;
const int N=5e3+5,mod=998244353;
ll ksm(ll k,int x){
    ll rt=1;
    while (x){
        if (x&1) rt=rt*k%mod;
        k=k*k%mod,x>>=1;
    }
    return rt;
}
void add(ll &a,ll b){if ((a+=b)>=mod) a-=mod;}
int n;
vector<int> g[N];

int dep[N],maxd[N],siz[N];
ll inv[N];
ll f[N][N];
ll dp1[N][N],dp2[N][N],dp[N],tmp[N],ans;

void dfs(int u,int fa){
    if (fa){
        auto it=g[u].begin();
        while (*it!=fa) it++;
        g[u].erase(it);
    }
    dep[u]=dep[fa]+1,maxd[u]=dep[u],siz[u]=1;
    if (g[u].empty()){
        f[u][1]=1;
        return;
    }
    for (int v:g[u]){
        dfs(v,u);
        siz[u]+=siz[v];
        maxd[u]=max(maxd[u],maxd[v]);
    }
    up(i,0,maxd[u]-dep[u]+1) f[u][i]=0;
    int sum=0,mx=maxd[u]-dep[u]+1;
    int sz=g[u].size();
    up(i,0,mx) dp1[0][i]=dp2[sz][i]=0;
    dp2[sz][0]=1;

    int v1=g[u][0];
    up(i,1,maxd[v1]-dep[v1]+1) dp1[0][i]=f[v1][i];
    sum+=maxd[v1]-dep[v1]+1;

    up(i,1,sz-1){
        int v=g[u][i];
        int x=maxd[v]-dep[v]+1;
        up(j,0,sum+x) dp1[i][j]=0;
        up(pre,0,sum) up(j,1,x){
            add(dp1[i][pre+j],dp1[i-1][pre]*f[v][j]%mod);
        }
        sum+=x;
    }
    sum=0;
    down(i,sz-1,0){
        int v=g[u][i];
        int x=maxd[v]-dep[v]+1;
        up(j,0,sum+x) dp2[i][j]=0;
        up(pre,0,sum) up(j,1,x){
            add(dp2[i][pre+j],dp2[i+1][pre]*f[v][j]%mod);
        }
        sum+=x;
    }
    int tot=sum;

    sum=0;
    up(i,0,sz-1){
        int v=g[u][i];
        int x=maxd[v]-dep[v]+1;
        up(j,0,tot) dp[j]=0;
        dp[0]=1;
        int now=0;
        if (i>0){
            int lim=sum;
            up(j,0,now+lim) tmp[j]=0;
            up(pre,0,now) up(j,0,lim){
                add(tmp[pre+j],dp[pre]*dp1[i-1][j]%mod);
            }
            now+=lim;
            up(j,0,now) dp[j]=tmp[j];
        }
        if (i<sz-1){
            int lim=tot-x-sum;
            up(j,0,now+lim) tmp[j]=0;
            up(pre,0,now) up(j,0,lim){
                add(tmp[pre+j],dp[pre]*dp2[i+1][j]%mod);
            }
            now+=lim;
            up(j,0,now) dp[j]=tmp[j];
        }
        up(s,0,now){
            up(i,1,x){
                ll res=f[v][i]*dp[s]%mod*i%mod*inv[i+s]%mod;
                add(f[u][i+1],res);
                add(ans,res*(siz[u]-1-siz[v])%mod);
            }
        }
        sum+=x;
    }
}

void solve(){
    cin>>n;
    up(i,1,n){
        inv[i]=ksm(i,mod-2);
        g[i].clear();
    }
    up(i,1,n-1){
        int u,v;cin>>u>>v;
        g[u].emplace_back(v),g[v].emplace_back(u);
    }
    ans=0;
    dfs(1,0);
    cout<<ans<<'\n';
}

int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t;cin>>c>>t;
    while (t--) solve();
    return 0;
}
