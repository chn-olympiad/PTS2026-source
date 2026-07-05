#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5e3+5,mod=998244353;
int c,t,n,num,siz[N],id[N];
ll re,f[N],g[N],dp[N][N],h[N][N],cnt[N],inv[N];
vector<int> ve[N];
ll ks_mi(ll a,int b)
{
    ll s=1;
    while(b){
        if(b&1) s=s*a%mod;
        b>>=1;
        a=a*a%mod;
    }
    return s;
}
void dfs(int cur,int fa)
{
    siz[cur]=1;
    for(int i=0;i<ve[cur].size();i++){
        int nxt=ve[cur][i];
        if(nxt!=fa) dfs(nxt,cur);
    }
    int len=ve[cur].size();
    if(len==1&&cur!=1||len==0&&cur==1){
        if(cur!=1) re=(re+siz[cur])%mod;
        dp[cur][1]=1;
        return ;
    }
    num=0;
    h[0][0]=1;
    for(int i=len-1;i>=0;i--){
        int nxt=ve[cur][i];
        if(nxt!=fa){
            id[nxt]=++num;
            for(int j=0;j<=siz[cur]+siz[nxt];j++) h[num][j]=0;
            for(int k=1;k<=siz[nxt];k++){
                if(dp[nxt][k]==0) continue;
                for(int j=0;j<=siz[cur];j++){
                    h[num][j+k]=(h[num][j+k]+h[num-1][j]*dp[nxt][k])%mod;
                }
            }
            siz[cur]+=siz[nxt];
        }
    }
    f[0]=1;
    int s=0;
    for(int i=0;i<len;i++){
        int nxt=ve[cur][i];
        if(nxt!=fa){
            for(int j=0;j<=siz[cur]-siz[nxt]-1;j++){
                cnt[j]=0;
            }
            for(int j=0;j<=s;j++){
                if(f[j]==0) continue;
                for(int k=0;k<=siz[cur]-siz[nxt]-1-s;k++){
                    cnt[j+k]=(cnt[j+k]+f[j]*h[id[nxt]-1][k])%mod;
                }
            }
            for(int j=1;j<=siz[nxt];j++){
                if(dp[nxt][j]==0) continue;
                for(int k=0;k<=siz[cur]-siz[nxt]-1;k++){
                    ll tmp=j*inv[j+k]%mod*cnt[k]%mod*dp[nxt][j]%mod;
                    re=(re-tmp*siz[nxt]%mod+mod)%mod;
                    dp[cur][j+1]=(dp[cur][j+1]+tmp)%mod;
                }
            }
            for(int j=0;j<=s+siz[nxt];j++){
                g[j]=0;
            }
            for(int j=0;j<=s;j++){
                if(f[j]==0) continue;
                for(int k=1;k<=siz[nxt];k++){
                    g[j+k]=(g[j+k]+f[j]*dp[nxt][k])%mod;
                }
            }
            s+=siz[nxt];
            for(int j=0;j<=s;j++){
                f[j]=g[j];
                g[j]=0;
            }
        }
    }
    if(cur!=1) re=(re+siz[cur])%mod;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<=n;i++){
            inv[i]=ks_mi(i,mod-2)%mod;
            ve[i].clear();
            for(int j=0;j<=n;j++){
                dp[i][j]=0;
            }
        }
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            ve[x].push_back(y);
            ve[y].push_back(x);
        }
        re=0;
        dfs(1,0);
        cout<<re<<'\n';
    }
    return 0;
}
