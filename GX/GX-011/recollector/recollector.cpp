#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e3+7,P=998244353;

ll dp[N][N];

int n;

ll inv[N];

ll binpow(ll a,int b){
    ll res=1;
    while(b){
        if(b&1) res=res*a%P;
        a=a*a%P;
        b>>=1;
    }
    return res;
}

void init(){
    inv[0]=1;
    for(ll i=1;i<N;i++){
        inv[i]=binpow(i,P-2);
    }
}

int nxt[N<<1],to[N<<1],hd[N],cnt,dep[N],dis[N];

ll p[N],q[N],k[N],o[N];

void add(int u,int v){
    nxt[++cnt]=hd[u];to[cnt]=v;hd[u]=cnt;
    nxt[++cnt]=hd[v];to[cnt]=u;hd[v]=cnt;
}

void dfs(int u,int fa){
    int sum=0,MAX=0;

    for(int i=hd[u];i;i=nxt[i]){
        int v=to[i];
        if(v==fa) continue;
        dfs(v,u);
        sum+=dep[v];
        MAX=max(MAX,dep[v]);
    }

    for(int i=hd[u];i;i=nxt[i]){
        int v=to[i];
        if(v==fa) continue;
        q[v]=(dep[v])*inv[sum]%P;
        k[v]=dep[v];
        o[v]=sum;
        p[v]=(sum-dep[v])*inv[sum]%P;
    }
    dep[u]=MAX+1;
}

void DP(int u,int fa){
    // cout<<u<<' ';
    // for(int i=dis[u];i>=1;i--){
    //     dp[u][i]=dp[fa][i]*q[u]%P;
    //     dp[u][i]+=dp[fa][i-1]*p[u]%P;
    //     dp[u][i]%=P;
    // }
    // dp[u][0]=dp[fa][0]*q[u];
    for(int i=hd[u];i;i=nxt[i]){
        int v=to[i];
        if(v==fa) continue;
        dis[v]=dis[u]+1;
        for(int j=dis[v];j>=1;j--){
            dp[v][j]=dp[u][j]*q[v]%P;
            dp[v][j]+=dp[u][j-1]*p[v]%P;
            dp[v][j]%=P;
        }
        dp[v][0]=dp[u][0]*q[v]%P;
        DP(v,u);
    }
}
int T,u,v;
void solve(){
    cin>>n;

    for(int i=1;i<n;i++){
        cin>>u>>v;
        add(u,v);
    }

    dfs(1,0);
    dp[1][0]=1;
    dis[1]=0;
    DP(1,0);
}

ll ans;
int main(){

    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);cout.tie(nullptr);

    init();

    cin>>u>>T;

    while(T--){
        ans=0;
        solve();

        for(int i=1;i<=n;i++){
            for(ll j=1;j<=dis[i];j++){
                ans+=dp[i][j]*j%P;
                ans%=P;
                // cout<<dp[i][j];
                // dp[i][j]=0;
            }
            hd[i]=0;
            p[i]=q[i]=0;
            // cout<<i<<' '<<dep[i]<<' '<<dis[i]<<'\n';
            // cout<<i<<'\n';
            // cout<<k[i]<<'\\'<<o[i]<<'\n';
        }
        cnt=0;
        cout<<ans<<'\n';
    }
    return 0;
}
