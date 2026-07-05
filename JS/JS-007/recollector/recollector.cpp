#include<bits/stdc++.h>
#define int long long
#define MOD 998244353
#define REP(i,a,n) for(int i=(a);i<(int)(n);++i)
#define pii pair<int,int>
#define pb push_back
#define all(v) v.begin(),v.end()
using namespace std;
int qpow(int x,int y){
    int res=1;if(x>=MOD)x%=MOD;
    while(y)res=y&1? res*x%MOD:res,y>>=1,x=x*x%MOD;
    return res;
}
int n;
vector<int>v[5005];
int f[5005][5005];
int iv[5005];
int sz[5005],mx[5005];
int dp[5005];
int dp2[5005];
int ans;
void dfs(int x,int pre){
    vector<int>t;sz[x]=1;mx[x]=1;
    for(auto i:v[x])if(i!=pre){
        dfs(i,x);
        t.pb(i);
        sz[x]+=sz[i];mx[x]=max(mx[x],mx[i]+1);
    }
    REP(i,0,mx[x]+1)f[x][i]=0;
    REP(i,0,sz[x]+1)dp[i]=dp2[i]=0;
    if(!t.size()){
        f[x][1]=1;
        return;
    }
    sort(all(t),[&](int x,int y){return mx[x]>mx[y];});
    dp[0]=1;int s=0;
    for(auto i:t)if(i!=t[0]){
        for(int j=s;j>=0;--j)if(dp[j]){
            int val=dp[j];dp[j]=0;
            REP(l,1,mx[i]+1){
                (dp[j+l]+=val*f[i][l])%=MOD;
            }
        }
        s+=mx[i];
    }
    int g=t[0];
    REP(i,0,mx[g]+1)if(f[g][i]){
        REP(l,0,s+1)if(dp[l]){
            int pr=i*iv[i+l]%MOD*f[g][i]%MOD*dp[l]%MOD;
            (ans+=pr*sz[g])%=MOD;
            (f[x][i+1]+=pr)%=MOD;
        }
    }
    for(int i=s;i>=0;--i)if(dp[i]){
        int val=dp[i];dp[i]=0;
        REP(j,1,mx[g]+1){
            (dp[i+j]+=val*f[g][j])%=MOD;
        }
    }
    s+=mx[g];
    for(auto i:t)if(i!=g){
        int inv=qpow(f[i][mx[i]],MOD-2);
        REP(j,0,s+1)dp2[j]=0;
        for(int j=s;j>mx[i];--j){
            int S=dp[j];
            REP(l,1,mx[i])(S-=dp2[j-l]*f[i][l])%=MOD;
            dp2[j-mx[i]]=(S+MOD)*inv%MOD;
        }
        REP(j,1,mx[i]+1)if(f[i][j]){
            REP(l,1,s-mx[i]+1)if(dp2[l]){
                int pr=f[i][j]*dp2[l]%MOD*j%MOD*iv[j+l]%MOD;
                (f[x][j+1]+=pr)%=MOD;
                (ans+=pr*sz[i])%=MOD;
            }
        }
    }
}
void Main(){
    cin>>n;
    REP(i,0,n)v[i].clear();
    REP(i,1,n){
        int x,y;
        cin>>x>>y;
        --x,--y;
        v[x].pb(y);v[y].pb(x);
    }
    REP(i,1,n+1)iv[i]=qpow(i,MOD-2);
    ans=0;dfs(0,-1);
    ans=MOD-ans;
    REP(i,1,n)(ans+=sz[i])%=MOD;
    cout<<ans<<endl;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int tc=1;cin>>tc>>tc;
    while(tc--)Main();
    return 0;
}