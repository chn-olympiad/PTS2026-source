/*

    \Zenith/ \Zenith/ \Zenith/

    \Zenith/ \Zenith/ \Zenith/

    \Zenith/ \Zenith/ \Zenith/

*/
#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#define pb push_back
#define fi first
#define se second
#define int long long
using namespace std;
typedef pair<int,int>P;
const int MAXN=5005,mod=998244353;
int n,f[MAXN][MAXN],mx[MAXN],inv[MAXN*2];
int ans,si[MAXN];
int tf[2][MAXN];
vector<int>g[MAXN];
int pw(int base,int t){int ans=1;while(t)ans=((t&1)?ans*base%mod:ans),t>>=1,base=base*base%mod;return ans;}
inline void add(int &x,int y){x=(x+y)%mod;}
void dp(int x,int fa){
    mx[x]=1;si[x]=1;
    if(g[x].size()==1&&g[x][0]==fa){
        f[x][1]=1;
        return ;
    }
    for(int i:g[x])if(i!=fa)dp(i,x),mx[x]=max(mx[x],mx[i]+1),si[x]+=si[i];
    for(int i:g[x]){
        if(i==fa)continue;
        int ts=0,now=0,lst;
        memset(tf,0,sizeof(tf));tf[0][0]=1;
        for(int j:g[x]){
            if(j==i||j==fa)continue;
            lst=now;now=1-now;
            for(int k=0;k<=ts;k++)tf[now][k]=0;
            for(int k=0;k<=ts;k++){
                if(tf[lst][k])for(int kk=1;kk<=mx[j];kk++)add(tf[now][k+kk],tf[lst][k]*f[j][kk]);
            }
            ts+=mx[j];
        }
        int tmp=0;
        for(int j=1;j<=mx[i];j++){
            if(!f[i][j])continue;
            for(int k=0;k<=ts;k++){
                add(f[x][j+1],f[i][j]*tf[now][k]%mod*j%mod*inv[j+k]);
                add(tmp,f[i][j]*tf[now][k]%mod*j%mod*inv[j+k]);
            }
        }
        add(ans,tmp*(si[x]-si[i]-1));
    }
}
void solve(){
    cin>>n;ans=0;memset(f,0,sizeof(f));
    for(int i=1;i<=n;i++)g[i].clear();
    for(int i=1,x,y;i<n;i++)cin>>x>>y,g[x].pb(y),g[y].pb(x);
    dp(1,0);
    cout<<ans<<"\n";
}
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<2*MAXN;i++)inv[i]=pw(i,mod-2);
    int K,T;cin>>K>>T;
    while(T--)solve();
    return 0;
}
