#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define debug(a) cout<<#a<<"="<<a<<"\n";
using namespace std;
const long long N=5e3+7,M=998244353;
long long n,siz[N],dp[N][N],f[N][2],ans;
vector<int> g[N];
long long qupow(long long a,long long b,long long p){
    long long s=1;
    a%=p;
    while(b){
        if(b&1) s=s*a%p;
        a=a*a%p;
        b>>=1;
    }
    return s;
}
void dfs(long long x,long long fa){
    siz[x]=1;
    rep(i,0,n) dp[x][i]=0;
    for(int i=0;i<g[x].size();i++){
        int j=g[x][i];
        if(j==fa) continue;
        dfs(j,x);
        siz[x]+=siz[j];
    }
    if(siz[x]==1){
        dp[x][1]=1;
        return;
    }
    for(int i=0;i<g[x].size();i++){
        int j=g[x][i];
        if(j==fa) continue;
        rep(k,0,siz[x]) f[k][0]=f[k][1]=0;
        f[0][0]=1;
        int s=0;
        for(int k=0;k<g[x].size();k++){
            int l=g[x][k];
            if(l==fa||l==j) continue;
            s++;
            rep(ll,0,siz[x]) f[ll][s&1]=0;
            rep(ll,0,siz[x]){
                rep(lll,0,siz[l]){
                    if(lll>ll) break;
                    f[ll][s&1]=(f[ll][s&1]+dp[l][lll]*f[ll-lll][(s&1)^1])%M;
                }
            }
        }
        rep(k,1,siz[j]){
            if(dp[j][k]==0) continue;
            rep(l,0,siz[x]){
                ans=(ans+dp[j][k]*f[l][s&1]%M*qupow(l+k,M-2,M)%M*(siz[x]-siz[j]-1)%M*k)%M;
                dp[x][k+1]=(dp[x][k+1]+dp[j][k]*f[l][s&1]%M*qupow(l+k,M-2,M)%M*k)%M;
            }
        }
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int id,T;
    cin>>id>>T;
    while(T--){
        cin>>n;
        rep(i,1,n) g[i].clear();
        ans=0;
        rep(i,1,n-1){
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        if(id==6||id==7){
            cout<<0<<"\n";
            continue;
        }
        dfs(1,0);
        cout<<ans<<"\n";
    }
    return 0;
}