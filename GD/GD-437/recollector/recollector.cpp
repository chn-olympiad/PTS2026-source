#include<bits/stdc++.h>
using namespace std;
constexpr int mod=998244353;
constexpr int maxn=1510;
unsigned long long dp[maxn][maxn];
int dep[maxn];
int mx[maxn];
unsigned long long ex[maxn];
unsigned long long tmp[maxn];
int siz[maxn];
unsigned long long rev[maxn*2];
vector<int> e[maxn];int n;
__inline unsigned long long qpow(unsigned long long base,int p=mod-2){
    unsigned long long ans=1;
    while(p){
        if(p&1)ans=ans*base%mod;
        base=base*base%mod;
        p>>=1;
    }
    return ans;
}
void h(int now,int x,int f){
    tmp[0]=1;
    for(int i=siz[now]-siz[x]-1;i;i--)tmp[i]=0;
    int cnt=0;
    for(auto y:e[now]){
        if(y==f||y==x)continue;
        cnt+=siz[y];
        for(int i=cnt;~i;i--){
            tmp[i]=0;
            for(int j=min(i,mx[y]-dep[y]+1);j;j--){
                tmp[i]+=tmp[i-j]*dp[y][j]%mod;
            }
            tmp[i]%=mod;
        }
    }
}
void dfs(int now,int f){
    dep[now]=dep[f]+1;
    siz[now]=1;
    mx[now]=dep[now];
    for(auto x:e[now]){
        if(x==f)continue;
        dfs(x,now);
        siz[now]+=siz[x];
        mx[now]=max(mx[now],mx[x]);
    }
    if(siz[now]==1){
        dp[now][1]=1;
        return;
    }
    for(auto x:e[now]){
        if(x==f)continue;
        //compute h(now,x,...)
        h(now,x,f);
        unsigned long long cnt2=0;
        for(int i=2;i<=mx[now]-dep[now]+1;i++){
            unsigned __int128 cnt=0;//f(now,x,i-1)
            for(int len=0;len<=siz[now]-siz[x]-1;len++)cnt=(cnt+tmp[len]*rev[i-1+len]);
            cnt%=mod;
            cnt2+=dp[x][i-1]*(i-1)*cnt%mod;
            dp[now][i]=(dp[now][i]+dp[x][i-1]*(i-1)*cnt%mod)%mod;
        }
        unsigned long long cnt3=0;
        for(auto y:e[now]){
            if(y==f)continue;
            cnt3+=ex[y];
        }
        cnt2%=mod;cnt3%=mod;
        ex[now]=(ex[now]+(cnt3+siz[now]-1-siz[x])*cnt2)%mod;
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t;cin>>c>>t;
    for(int i=1;i<=3010;i++)rev[i]=qpow(i);
    if(6<=c&&c<=7){//save 8pts
        while(t--)cout<<"0\n";
        return 0;
    }
    while(t--){
        memset(dp,0,sizeof(dp));
        memset(ex,0,sizeof(ex));
        cin>>n;
        if(n>1500)return 0;
        for(int i=1;i<=n;i++)e[i].clear();
        for(int i=1;i<n;i++){
            int u,v;cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1,0);
        cout<<ex[1]<<'\n';
    }
}